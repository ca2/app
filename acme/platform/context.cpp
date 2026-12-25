//Created by camilo on 2021-03-26 00:44 BRT <3ThomasBS_
#include "platform.h"
#include "context.h"
#include "acme/exception/interface_only.h"
#include "acme/filesystem/file/memory_file.h"
#include "acme/filesystem/filesystem/file_system.h"
#include "acme/filesystem/filesystem/path_system.h"
#include "acme/filesystem/filesystem/file_context.h"
#include "acme/filesystem/filesystem/directory_context.h"
#include "acme/filesystem/filesystem/directory_system.h"
#include "acme/filesystem/filesystem/link.h"
#include "acme/parallelization/counter.h"
#include "acme/parallelization/fork.h"
#include "acme/parallelization/retry.h"
#include "acme/parallelization/synchronous_lock.h"
#include "acme/parallelization/task_flag.h"
#include "acme/platform/application.h"
#include "acme/platform/http.h"
#include "acme/nano/nano.h"
#include "acme/nano/http/http.h"
#include "acme/nano/http/get.h"
//#include "acme/platform/http.h"
#include "acme/platform/node.h"
#include "acme/platform/session.h"
#include "acme/platform/system.h"
#include "acme/prototype/text/data.h"
#include "acme/prototype/text/text.h"
#include "acme/prototype/text/translator.h"
#include "acme/user/micro/user.h"


namespace platform
{


   context::context()
   {


      m_pcontext = this;
      m_pplatformsystem = ::system();
      m_pplatformsession = nullptr;
      //m_pplatform = nullptr;

      //m_papplication = this;

      //m_papexcontext = nullptr;
      //m_pauracontext = nullptr;


      m_pplatformapplication = nullptr;
      //m_psession = nullptr;
      //m_psystem = nullptr;
      //m_pnode = nullptr;
      m_bRunMainLoop = true;

   }


   context::~context()
   {

      //::release(m_ptexttranslator);

      //m_pplatform = nullptr;

      //m_papplication = this;

      //m_papexcontext = nullptr;
      //m_pauracontext = nullptr;


      m_pplatformapplication = nullptr;
      //m_psession = nullptr;
      m_pplatformsystem = nullptr;
      //m_pnode = nullptr;


   }


   void context::destroy()
   {

      m_ptexttranslator.defer_destroy_and_release();
      m_pimagecontext.defer_destroy_and_release();
      m_pdirectorycontext.defer_destroy_and_release();
      m_pfilecontext.defer_destroy_and_release();
      m_phttp.defer_destroy_and_release();

      ::task::destroy();

   }


   void context::on_set_platform()
   {


   }


   void context::set_platform()
   {

      //m_pplatform = ::platform::get();

      on_set_platform();

   }


   void context::initialize(::particle* pparticle)
   {

      __check_refdbg

      ::task::initialize(pparticle);

      __check_refdbg


      // if(!m_psystem)
      // {
      //
      //    m_psystem = pparticle->m_papplication->m_psystem;
      //
      // }

      if (!m_pplatformsession)
      {

         m_pplatformsession = m_pplatformsystem->session();

      }

      if (!m_pplatformapplication)
      {

         m_pplatformapplication = m_pplatformsystem->platform_application();

      }

      __check_refdbg

      //m_papplication = this;

      __check_refdbg

      construct_newø(m_ptexttranslator);

      __check_refdbg

      //m_ptexttranslator->m_papplication = this;

   }


   //bool context::is_system() const
   //{

   //   return false;

   //}


   //bool context::is_session() const
   //{

   //   return false;

   //}


   bool context::os_is_alias(const ::file::path& path)
   {

      return node()->is_alias(path);

      //return case_insensitive_string_ends(scopedstr, ".lnk");

   }


   ::pointer<::file::link> context::os_resolve_alias(const ::file::path& path, bool bNoUI, bool bNoMount)
   {

      auto plink = _os_resolve_alias(path, bNoUI, bNoMount);

      if (plink)
      {

         return plink;

      }

      if (_os_has_alias_in_path(path))
      {

         ::pointer<::file::link> plink;

         ::file::path_array_base patha;

         ::file::path_array_base pathaRelative;

         ascendants_path(path, patha, &pathaRelative);

         for (::collection::index i = 0; i < patha.get_count(); i++)
         {

            ::file::path pathAlias = patha[i];

            auto plinkHere = _os_resolve_alias(pathAlias, bNoUI, bNoMount);

            if (plinkHere)
            {

               plink = plinkHere;

               plink->m_pathTarget /= pathaRelative[i];

            }

         }

         return plink;

      }

      return nullptr;

   }


   bool context::_os_has_alias_in_path(const ::file::path& path, bool bNoUI, bool bNoMount)
   {

      return node()->has_alias_in_path(path);

   }


   ::pointer<::file::link> context::_os_resolve_alias(const ::file::path& path, bool bNoUI, bool bNoMount)
   {

      if (os_is_alias(path))
      {

         return path_system()->resolve_link(path);

      }

      return nullptr;

   }


   void context::initialize_context()
   {

      critical_section_lock lock(&m_criticalsectionFileContexts);

      if (!m_ptexttranslator)
      {

         construct_newø(m_ptexttranslator);

      }

      ensure_file_contexts();

   }


   void context::ensure_file_contexts()
   {

      critical_section_lock lock(&m_criticalsectionFileContexts);

      if (m_bFileContextsInitialized || m_bFileContextsInitializing)
      {

         return;

      }

      m_bFileContextsInitializing = true;

      try
      {

         // Create both before initialization so recursive access sees the pair.
         øraw_construct(m_pfilecontext);
         øraw_construct(m_pdirectorycontext);
         m_pfilecontext->initialize(this);
         m_pdirectorycontext->initialize(this);
         m_pfilecontext->init_context();
         m_pdirectorycontext->init_context();
         m_bFileContextsInitialized = true;
         m_bFileContextsInitializing = false;

      }
      catch (...)
      {

         m_pdirectorycontext.release();
         m_pfilecontext.release();
         m_bFileContextsInitializing = false;
         throw;

      }

   }


   void context::initialize_context_1()
   {


   }


   void context::finalize_context()
   {

      critical_section_lock lock(&m_criticalsectionFileContexts);

      try
      {
         if (m_pdirectorycontext)
         {
            m_pdirectorycontext->term_context();
         }
      }
      catch (...)
      {

      }
      try
      {
         if (m_pfilecontext)
         {
            m_pfilecontext->term_context();

         }
      }
      catch (...)
      {

      }
      try
      {
         if (m_pdirectorycontext)
         {
            m_pdirectorycontext->on_system_termination();

         }
      }
      catch (...)
      {

      }
      try
      {
         if (m_pfilecontext)
         {
            m_pfilecontext->on_system_termination();
         }
      }
      catch (...)
      {

      }

      try
      {

         if (m_pdirectorycontext)
         {
            
            m_pdirectorycontext->destroy();

         }

      }
      catch (...)
      {

      }

      try
      {

         if (m_pfilecontext)
         {

            m_pfilecontext->destroy();

         }

      }
      catch (...)
      {

      }

      m_pdirectorycontext.release();

      m_pfilecontext.release();

      m_ptexttranslator.release();
      m_bFileContextsInitialized = false;
      m_bFileContextsInitializing = false;

   }


   //::pointer<::reified<::message_box>> context::realize(::realizable<::message_box>* p)
   //{

   //   return system()->micro_user()->realize(p);

   //}


   ::image::image_context * context::image()
   {

      if (!m_pimagecontext)
      {

         defer_initialize_context_image();

      }

      return m_pimagecontext;

   }


   ::directory_context* context::directory()
   {

      critical_section_lock lock(&m_criticalsectionFileContexts);

      if (!m_bFileContextsInitialized && !m_bFileContextsInitializing)
      {

         initialize_context();

      }

      return m_pdirectorycontext;

   }


   ::file_context* context::file()
   {

      critical_section_lock lock(&m_criticalsectionFileContexts);

      if (!m_bFileContextsInitialized && !m_bFileContextsInitializing)
      {

         initialize_context();

      }

      return m_pfilecontext;

   }


   ::directory_system* context::directory_system()
   {

      return ::system()->directory_system();

   }


   ::file_system* context::file_system()
   {

      return ::system()->file_system();

   }


   //::file::watcher* context::file_watcher()
   //{

   //   return application()->file_watcher();

   //}


   ::platform::http * context::http()
   {

      if(!m_phttp)
      {

         initialize_http();

      }

      return m_phttp;

   }


   void context::initialize_http()
   {

      m_phttp = system()->nano()->http();

   }


   void context::translate_text_data(::text::data* ptextdata)
   {

      bool bSet = false;

      if (ptextdata->m_atom.is_text())
      {

         if (ptextdata->m_atom.m_str.begins("text://"))
         {

            auto psz = ansi_rchr(ptextdata->m_atom.m_str.c_str() + 7, '/');

            if (psz)
            {

               ptextdata->m_str = psz + 1;

               return;

            }

         }

      }

      ptextdata->m_str = ptextdata->m_atom;

   }


   ::text::text context::__text(const ::atom& atom)
   {

      return m_ptexttranslator->create_text_data(atom);

   }


   //::platform::platform * context::platform() const
   //{

   //   return ((context*)this);

   //}


   // ::file_system* context::file_system()
   // {
   //
   //    return ::system()->file_system();
   //
   // }


   ::path_system* context::path_system()
   {

      return ::system()->path_system();

   }

   //::directory_system* context::directory_system() { return ::system()->directory_system(); }


   ::platform::node* context::node()
   {

      return ::system()->node();

   }


   ::payload context::file_payload(const ::payload& payloadFile)
   {

      return payloadFile;

   }


   //   file_pointer context::get_file(const ::payload& payloadFile, ::file::e_open eopen)
   //   {
   //
   //      auto pfile = createø < ::file::file >();
   //
   //      auto path = payloadFile.file_path();
   //
   //      pfile->open(path, eopen);
   //
   //      return pfile;
   //
   //   }


   bool context::is_finally_processed_path(const ::file::path & path)
   {

      if (path.is_empty() || (path.flags() & ::file::e_flag_final_path))
      {

         return true;

      }

      if (path.case_insensitive_begins("http:")
         || path.case_insensitive_begins("https:")
         || path.case_insensitive_begins("zip:")
         || path.case_insensitive_begins("matter:")
         || path.case_insensitive_begins("appmatter:"))
      {

         return true;

      }

      return path_system()->is_absolute_path(path);

   }


   ::file::path context::defer_process_path(::file::path path)
   {

      if (path.flags() & ::file::e_flag_final_path)
      {

         return path;

      }

      path = path_system()->expand_environment_variables(path);

      auto deferUntilFinallyProcessed = [this](::file::path pathToProcess)
      {

         constexpr int maximumProcessingPasses = 16;

         for (int pass = 0; pass < maximumProcessingPasses; pass++)
         {

            auto pathPrevious = pathToProcess;

            pathToProcess = _defer_process_path(pathToProcess);

            if (is_finally_processed_path(pathToProcess) || pathToProcess == pathPrevious)
            {

               return pathToProcess;

            }

         }

         warning() << "defer_process_path reached its processing-pass limit for path=" << pathToProcess;

         return pathToProcess;

      };

      path = deferUntilFinallyProcessed(path);

      if (path.flags() & ::file::e_flag_resolve_alias)
      {

         while (true)
         {

            try
            {

               __keep_task_flag(e_task_flag_resolve_alias);

               //if (!os_resolve_alias(path, path,::is_set(get_app())? get_app()->m_puiCurrent.get(): nullptr))
               auto plink = os_resolve_alias(path);

               if (!plink || plink->m_pathTarget.is_empty() || plink->m_pathTarget == path)
               {

                  break;

               }

               path = plink->m_pathTarget;

            }
            catch (...)
            {

            }

            path = deferUntilFinallyProcessed(path);

         }

      }

      path.flags().set(::file::e_flag_final_path);

      return path;

   }


   ::file::path context::_defer_process_path(::file::path path)
   {

      ::file::path pathProcess = __defer_process_path(path);

      if (path.flags().is(::file::e_flag_required)
          && pathProcess.is_empty()
          && path.flags().is_clear(::file::e_flag_bypass_cache))
      {

         path.flags() += ::file::e_flag_bypass_cache;

         pathProcess = __defer_process_path(path);

      }

      return pathProcess;

   }


   bool context::defer_process_media_library_path(::file::path& path)
   {

      return false;

   }


   bool context::defer_process_known_folder_path(::file::path& path)
   {

      return false;

   }


   bool context::defer_process_protocol_path(::file::path& path)
   {

      return false;

   }


   bool context::defer_process_picker_protocol_path(::file::path& path)
   {

      return false;

   }


   bool context::defer_process_fs_raw_folder_protocol_path(::file::path & path)
   {

      return false;

   }


   bool context::is_fs_raw_folder_protocol_installed(const ::scoped_string & scopedstrProtocol)
   {

      return false;

   }


   ::file::path context::__defer_process_path(::file::path path)
   {


      // app-data: addresses this application's local data folder (e.g. appdata/roaming/MyAppName).
      if (path.case_insensitive_begins("app-data://")
         || path.case_insensitive_begins("app-data:/"))
      {

         auto pathAppDataOriginal = path;

         if (!path.case_insensitive_begins_eat("app-data://"))
         {

            path.case_insensitive_begins_eat("app-data   :/");

         }

         auto flags = path.flags();

         while (path.begins("/") || path.begins("\\"))
         {

            path = path.substr(1);

         }

         auto papplication = application();

         if (!papplication || papplication->m_strAppId.is_empty())
         {

            return pathAppDataOriginal;

         }

         ::file::path pathAppData = papplication->appdata();

         pathAppData /= path;
         pathAppData.flags() = flags;
         path = pathAppData;


      }

      if (path.case_insensitive_begins("cloud-app_host:/"))
      {
         auto pathOriginal = path;
         auto pnode = node();
         if (!pnode)
         {
            return pathOriginal;
         }

         auto strHostname = pnode->get_computer_name();
#ifndef WINDOWS
         if (strHostname.is_empty())
         {
            strHostname = pnode->get_host_name();
         }
#endif
         if (strHostname.is_empty())
         {
            return pathOriginal;
         }

         if (!path.case_insensitive_begins_eat("cloud-app_host://"))
         {
            path.case_insensitive_begins_eat("cloud-app_host:/");
         }
         while (path.begins("/") || path.begins("\\"))
         {
            path = path.substr(1);
         }

         ::file::path pathHost = ::file::path("cloud-app://") / "_host" / strHostname.lowered();
         if (path.has_character())
         {
            pathHost /= path;
         }
         pathHost.flags() = pathOriginal.flags();
         path = pathHost;
      }

      // cloud-app:// addresses this application's directory under the selected
      // cloud root. Keep provider selection centralized in directory_system.
      if (path.case_insensitive_begins("cloud-app://")
         || path.case_insensitive_begins("cloud-app:/"))
      {
         
         auto pathCloudAppOriginal = path;

         if (!path.case_insensitive_begins_eat("cloud-app://"))
         {
            
            path.case_insensitive_begins_eat("cloud-app:/");

         }
         
         auto flags = path.flags();

         while (path.begins("/") || path.begins("\\"))
         {

            path = path.substr(1);

         }

         auto papplication = application();

         if (!papplication || papplication->m_strAppId.is_empty())
         {
            
            return pathCloudAppOriginal;

         }

         ::file::path pathCloudApp("cloud://application");

         pathCloudApp /= papplication->m_strAppId;
         pathCloudApp /= path;
         pathCloudApp.flags() = flags;
         path = pathCloudApp;


      }

      // cloud-image:// addresses the cloud photos/images folder (e.g. dropbox://Photos).
      if (path.case_insensitive_begins("cloud-image://")
         || path.case_insensitive_begins("cloud-image:/"))
      {
         auto pathCloudImageOriginal = path;
         if (!path.case_insensitive_begins_eat("cloud-image://"))
         {
            path.case_insensitive_begins_eat("cloud-image:/");
         }
         auto flags = path.flags();

         while (path.begins("/") || path.begins("\\"))
         {
            path = path.substr(1);
         }

         auto pathCloudImage = directory()->cloud_image();

         if (pathCloudImage.is_empty())
         {
            return pathCloudImageOriginal;
         }

         pathCloudImage /= path;
         pathCloudImage.flags() = flags;
         path = pathCloudImage;

      }

      // cloud-userconfig:// addresses cloud://application/_user/.
      if (path.case_insensitive_begins("cloud-userconfig://")
         || path.case_insensitive_begins("cloud-userconfig:/"))
      {
         auto pathCloudUserConfigOriginal = path;
         if (!path.case_insensitive_begins_eat("cloud-userconfig://"))
         {
            path.case_insensitive_begins_eat("cloud-userconfig:/");
         }
         auto flags = path.flags();

         while (path.begins("/") || path.begins("\\"))
         {
            path = path.substr(1);
         }

         auto pathCloudUserConfig = directory()->cloud_userconfig();

         if (pathCloudUserConfig.is_empty())
         {
            return pathCloudUserConfigOriginal;
         }

         pathCloudUserConfig /= path;
         pathCloudUserConfig.flags() = flags;
         path = pathCloudUserConfig;

      }

      // cloud:// is the portable cloud-storage root. The configured provider
      // comes from directory_system and may be overridden in roaming/user/cloud.txt.
      if (path.case_insensitive_begins("cloud://")
         || path.case_insensitive_begins("cloud:/"))
      {
         auto pathCloudOriginal = path;
         if (!path.case_insensitive_begins_eat("cloud://"))
         {
            path.case_insensitive_begins_eat("cloud:/");
         }
         auto flags = path.flags();

         while (path.begins("/") || path.begins("\\"))
         {
            path = path.substr(1);
         }

         auto pathCloudRoot = directory_system()->cloud_protocol();

         if (pathCloudRoot.is_empty())
         {
            return pathCloudOriginal;
         }

         auto pathCloud = pathCloudRoot / path;

         pathCloud.flags() = flags;

         return pathCloud;
      }

      // appdata is local per-application storage, independent of cloud providers.
      // Resolve before relative-path handling and optional protocol adapters.
      if (path.case_insensitive_begins_eat("appdata:/"))
      {
         auto flags = path.flags();
         while (path.begins("/") || path.begins("\\"))
         {
            path = path.substr(1);
         }
         auto ppapplication = application();
         auto pathAppData = ppapplication->appdata() / path;
         pathAppData.flags() = flags;
         return pathAppData;
      }

      __check_refdbg

      path = defer_process_matter_path(path);

      __check_refdbg

      if (path.is_empty())
      {

         return {};

      }

      path = path_system()->defer_process_relative_path(path);

      if (defer_process_picker_protocol_path(path))
      {

         return path;

      }
      else if (defer_process_media_library_path(path))
      {

         return path;

      }
      else if (defer_process_known_folder_path(path))
      {

         return path;

      }
      else if (defer_process_protocol_path(path))
      {

         return path;

      }
      else if (defer_process_fs_raw_folder_protocol_path(path))
      {

         return path;

      }

      return path;

   }


   void context::fork_count(::collection::count iCount,
                            const ::function<void(::collection::index, ::collection::index, ::collection::index,
                                                  ::collection::index)>& function,
                            const ::procedure& procedureCompletion, ::collection::index iStart)
   {

      ::i32 iAffinityOrder = node()->get_current_process_affinity_order();

      if (::get_task() != nullptr && ::get_task()->m_bAvoidProcedureFork)
      {

         iAffinityOrder = 1;

      }

      ::collection::count cScan = maximum(1, minimum(iCount - iStart, iAffinityOrder));

      auto pcounter = allocateø ::parallelization::counter(cScan, procedureCompletion);

      auto ptask = ::get_task();

      for (::collection::index iOrder = 0; iOrder < cScan; iOrder++)
      {

         auto ppredtask = allocateø forking_count_task(this, iOrder, iOrder + iStart, cScan, iCount, function);

         //if (::is_set(ptask))
         //{

         //   ptask->add_reference(ppredtask);

         //}

         ppredtask->m_pcounter = pcounter;

         ppredtask->branch_asynchronously();

      }

      //return pcounter;

   }


   ::string context::get_locale()
   {

      return m_strLocale;

   }


   ::string context::get_schema()
   {

      return m_strSchema;

   }


   void context::locale_schema_matter(string_array_base& stra, const string_array_base& straMatterLocator,
                                      const ::scoped_string& scopedstrLocale, const ::scoped_string& scopedstrSchema)
   {

      if (application())
      {

         application()->locale_schema_matter(stra, straMatterLocator, scopedstrLocale, scopedstrSchema);

      }

   }


   string context::get_locale_schema_dir()
   {

      if (application())
      {

         return application()->get_locale_schema_dir();

      }

      return {};

   }


   ::file::path context::defer_process_matter_path(::file::path path)
   {

      if (case_insensitive_string_begins(path, "matter:/"))
      {

         if (!system()->m_bAttemptedToInitializeMatter)
         {

            system()->defer_initialize_matter();

         }

         return directory()->matter(path);

      }

      if (path.case_insensitive_begins("appmatter:/"))
      {

         if (!system()->m_bAttemptedToInitializeMatter)
         {

            system()->defer_initialize_matter();

         }

         //path = directory()->appmatter(path, false);
         return directory()->appmatter(path);

      }

      if (path.case_insensitive_begins_eat("icon:/"))
      {

         if (!system()->m_bAttemptedToInitializeMatter)
         {

            system()->defer_initialize_matter();

         }

         path += ".ico";

         return directory()->matter(path);

      }

      return path;

   }


//   ::file::path context::get_matter_path(const ::scoped_string & scopedstrMatter)
//   {
//
//      ::string strMatter(scopedstrMatter);
//
//      if (strMatter.case_insensitive_begins_eat("appmatter:/"))
//      {
//
//         return directory()->local() / strMatter;
//
//      }
//
//      return scopedstrMatter;
//
//   }
//
//
//   ::file::path context::side_get_matter_path(const ::scoped_string & scopedstrMatter)
//   {
//
//      auto psystem = system();
//
//      auto pdirsystem = psystem->directory_system();
//
//      ::file::path pathResource = pdirsystem->installed_path();
//
//#ifdef __APPLE__
//
//      pathResource = pathResource / "Contents/Resources/appmatter";
//
//#endif
//
//      return pathResource / scopedstrMatter;
//
//   }
//
//
//   ::file::path context::get_matter_cache_path(::file::path path)
//   {
//
//      if (path.case_insensitive_begins_eat("appmatter:/"))
//      {
//
//         auto psystem = system();
//
//         ::file::path pathCache = psystem->directory_system()->local_app_matter_folder() / path;
//
//         if (path.flags().has(::file::e_flag_get_local_path)
//             || (path.flags().is_clear(::file::e_flag_bypass_cache)
//                 && ::is_existing_file_or_folder(path_system()->get_type(pathCache))))
//         {
//
//            return pathCache;
//
//         }
//
//         ::file::path pathMeta = pathCache + ".meta_information";
//
//         retry retry(500_ms, 1_minute);
//
//         if (path.flags().is_clear(::file::e_flag_bypass_cache))
//         {
//
//            string strFirstLine = file_system()->line(pathMeta, 0);
//
//            if (strFirstLine == "itdoesntexist" && path.flags().is_clear(::file::e_flag_required))
//            {
//
//               return "";
//
//            }
//            else if (strFirstLine == "processing")
//            {
//
//               if (!retry([this, pathMeta]()
//               {
//
//                  return file_system()->line(pathMeta, 0) != "processing";
//
//               }))
//               {
//
//                  return "";
//
//               }
//
//            }
//
//         }
//
//         ::file::path pathSide = side_get_matter_path(path);
//
//         auto etype = path_system()->get_type(pathSide);
//
//         if (::is_existing_file_or_folder(etype))
//         {
//
//            if (etype & ::file::e_type_file2)
//            {
//
//               file()->copy(pathCache, pathSide, true);
//
//            }
//            else if (etype & ::file::e_type_folder2)
//            {
//
//               directory()->create(pathCache);
//
//            }
//
//            return pathCache;
//
//         }
//
//         //auto psystem = system();
//
//         if (!psystem->directory_system()->m_bMatterFromHttpCache)
//         {
//
//            return "";
//
//         }
//
//         path.case_insensitive_begins_eat("appmatter:/");
//
//         path = "https://ca2.site/matter" / path;
//
//         //if (file()->exists(path, this))
//         {
//
//
//            ::property_set set;
//
//            set["raw_http"] = true;
//
//            set["disable_common_name_cert_check"] = true;
//
//            memory_file_pointer pfile(e_create_new, this);
//
//            if (!retry([&]()
//            {
//
//               ::particle* pparticle = this;
//
//               return pparticle->http()->download(pfile, path, set);
//
//            }))
//            {
//
//               return "";
//
//            }
//
//            string strFsType;
//
//            strFsType = set["get_headers"]["x-fstype"];
//
//            if (strFsType.has_character())
//            {
//               if (strFsType == "directory")
//               {
//
//                  if (!retry([&]()
//                  {
//
//                     return directory()->create(pathCache);
//
//                  }))
//                  {
//
//                     return "";
//
//                  }
//
//
//               }
//               else
//               {
//                  pfile->seek_to_begin();
//
//                  if (!retry([&]()
//                  {
//
//                     return file()->copy(pathCache, pfile, false);
//
//                  }))
//                  {
//
//                     return "";
//
//                  }
//
//               }
//
//               if (!retry([&]()
//               {
//
//                  return file_system()->set_line(pathMeta, 0, strFsType);
//
//               }))
//               {
//
//                  return "";
//
//               }
//
//            }
//            else
//            {
//               retry([&]()
//               {
//
//                  return file_system()->set_line(pathMeta, 0, "itdoesntexist");
//
//               });
//               return "";
//            }
//
//
//         }
//         //         else if (directory()->is(path, this))
//         //         {
//         //
//         //            if (!retry([&]()
//         //         {
//         //
//         //            return file_set_line_dup(pathMeta, 0, "directory");
//         //
//         //            }))
//         //            {
//         //
//         //               return "";
//         //
//         //            }
//
//
//         //         else
//         //         {
//         //
//         //
//         //
//         //            return "";
//         //
//         //         }
//
//         return pathCache;
//
//      }
//
//      return path;
//   }


   string context::matter_locator(const ::scoped_string & scopedstrApp)
   {

      string strMatterLocator = scopedstrApp;

      if (!strMatterLocator.case_insensitive_contains("/_matter/"))
      {

         string_array_base stra;

         stra.explode("/", strMatterLocator);

         if (stra.get_count() >= 2)
         {

            strMatterLocator = stra[0] + "/_matter/" + stra.slice(1).implode("/");

         }

      }

      return strMatterLocator;

   }


   string context::matter_locator(::platform::application* papp)
   {

      return ::file::path(papp->m_strRoot) / "_matter" / papp->m_strDomain;

   }


   void context::add_matter_locator(const ::scoped_string & scopedstrApp)
   {

      _synchronous_lock synchronouslock(this->synchronization(), DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);

      string strMatterLocator = matter_locator(scopedstrApp);

      m_straMatterLocatorPriority.add(strMatterLocator);

   }


   void context::add_matter_locator(::platform::application* papp)
   {

      _synchronous_lock synchronouslock(this->synchronization(), DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);

      string strMatterLocator = matter_locator(papp);

      add_matter_locator(strMatterLocator);

      //on_update_matter_locator();

   }


   //void context::http_sync(::nano::http::get * defer_get)
   //{
   //
   //   nano()->http()->sync(defer_get);
   //
   //}


   //void context::http_async(::nano::http::get * defer_get, const ::function < void(::nano::http::get *) > & callback)
   //{
   //
   //   nano()->http()->async(defer_get);
   //
   //}


   //   ::pointer < ::nano::http::response > context::http_get(const ::scoped_string & scopedstrUrl)
   //   {
   //
   //      ::property_set set;
   //
   //      set["raw_http"] = true;
   //
   //      set["disable_common_name_cert_check"] = true;
   //
   //      return http_get(scopedstrUrl, set);
   //
   //   }
   //
   //
   //   ::pointer < ::nano::http::response > context::http_get(const ::scoped_string & scopedstrUrl, ::property_set & set)
   //   {
   //
   //      //__UNREFERENCED_PARAMETER(pcontext);
   //
   //      try
   //      {
   //
   //         auto phttpresponse = system()->nano()->http()->get(scopedstrUrl, phttpresponse);
   //
   //         return phttprespons;
   //
   //      }
   //      catch (...)
   //      {
   //
   //         set["timeout"] = true;
   //
   //         return {};
   //
   //      }
   //
   //      //return pasynchronousehttpresponse->m_data.m_memory;
   //
   //   }


} // namespace platfrom
