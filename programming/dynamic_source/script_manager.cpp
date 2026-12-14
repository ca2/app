#include "platform.h"
#include "script_manager.h"
#include "browser_build_error.h"
#include "script_cache.h"
#include "script_compiler.h"
#include "script_instance.h"
#include "script_main.h"
#include "ds_script.h"
#include "session.h"
#include "httpd_socket.h"
#include "acme/exception/exit.h"
#include "acme/exception/parsing.h"
#include "acme/filesystem/file/memory_file.h"
#include "acme/filesystem/filesystem/directory_system.h"
#include "acme/filesystem/filesystem/file_system.h"
#include "acme/filesystem/filesystem/path_system.h"
#include "acme/filesystem/filesystem/listing.h"
#include "acme/parallelization/synchronous_lock.h"
#include "acme/platform/node.h"

#include "acme/prototype/string/str.h"
#include "acme/crypto/crypto.h"
#include "acme/crypto/rsa.h"
#include "acme/filesystem/filesystem/directory_context.h"
#include "acme/filesystem/filesystem/file_context.h"
#include "acme/filesystem/watcher/action.h"
#include "acme/filesystem/watcher/watcher.h"
#include "apex/networking/sockets/link_in_socket.h"
#include "apex/networking/sockets/link_out_socket.h"
#include "acme/constant/id.h"
#include "axis/platform/system.h"
#include "acme/_information_n.h"

#include "acme/_operating_system.h"
#include "programming/dynamic_source/httpd_socket.h"
#include "acme/filesystem/filesystem/file_system_cache.h"
#include "programming/heating_up_exception.h"


::i32 get_processor_count();


namespace dynamic_source
{
   static string escape_diagnostics(string text);




   script_manager::plugin_map_item::plugin_map_item()
   {

   }


   script_manager::plugin_map_item::plugin_map_item(const plugin_map_item& item)
   {

      operator = (item);

   }


   script_manager::plugin_map_item& script_manager::plugin_map_item::operator = (const plugin_map_item& item)
   {

      m_strHost = item.m_strHost;
      m_strScript = item.m_strScript;
      m_strPlugin = item.m_strPlugin;

      return *this;

   }


   script_manager::script_manager() :
      m_semCompiler(get_processor_count(), get_processor_count())
   {

      m_pnetnodescriptmanager = nullptr;


      m_bCompiler = true;

      m_timeBuildInterval = 30_s;
      m_timeTimeRandomInterval = 30_s;
      m_timeDatabaseWaitTimeOut = 15_minutes;

      m_mapSession.InitHashTable(256 * 1024-1);

      m_strRepos = "app-core";
      m_strNamespace = "netnode"; // default namespace is linked to outer project netnode



      m_iTunnelPluginCount = 0;


      m_strSeed1 = "system/seed";

      m_timeSessionExpiration = 10_min;

   }


   script_manager::~script_manager()
   {

   }


   void script_manager::initialize(::particle* pparticle)
   {

      //auto estatus = ::user::message_window_listener::initialize(pparticle);
      //auto estatus = 

      ::channel::initialize(pparticle);

      defer_create_synchronization();

      m_iFileSystemScriptSlotIndex = file_system()->file_system_item_slot_index("dynamic_source::script");

      m_prealpathinterfacecache = create_newø < ::file_system_real_path_interface_cache >();

      //construct_newø(m_pfilesystemcache);


      //if (!estatus)
      //{

      //   return estatus;

      //}

      //estatus = construct_newø(m_pmessagequeue);
      //
      //if(!estatus)
      //{
      //   
      //   return estatus;
      //   
      //}


//#ifdef LINUX
//
//      //m_pathNetnodePath = "/netnodenet/";
//      //m_pathNetnodenetNet = "/netnodenet/net/";
//      //m_pathNetnodenetNet = "/netnodenet/net/";
//
//#else

      m_pathBase = directory_system()->home() / "netnode";


//#endif

      m_pathNetnodeBase = path_system()->logical_path(m_pathBase / "netnode");
      m_pathNetnodenet = path_system()->logical_path(m_pathBase / "netnodenet");
      m_pathNetnodenetNet = path_system()->logical_path(m_pathBase / "netnodenet/net");
      //m_pathNetnodenetNet = path_system()->logical_path(m_pathBase / "netnodenet/net");

      m_pmutexShouldBuild = create_newø<::parallelization::mutex>();;
      m_pmutexBrowserPreparation = create_newø<::parallelization::mutex>();;
      m_pmutexSession = create_newø<::parallelization::mutex>();;
      m_pmutexOutLink = create_newø<::parallelization::mutex>();;
      m_pmutexInLink = create_newø<::parallelization::mutex>();;
      m_pmutexTunnel = create_newø<::parallelization::mutex>();;
      m_pmutexImageSize = create_newø<::parallelization::mutex>();;
      m_pmutexSimage = create_newø<::parallelization::mutex>();;
      m_pmutexSpider = create_newø<::parallelization::mutex>();;
      m_pmutexRsa = create_newø<::parallelization::mutex>();;
      m_pmutexMusicDbPool = create_newø<::parallelization::mutex>();;
      m_pmutexWayDbPool = create_newø<::parallelization::mutex>();;
      m_pmutexPersistentStr = create_newø<::parallelization::mutex>();;
      m_pmutexUiRedir = create_newø<::parallelization::mutex>();;
      m_pmutexTagId = create_newø<::parallelization::mutex>();;
      m_pmutexTagName = create_newø<::parallelization::mutex>();;

      calc_rsa_key();

      //estatus = 

      init1();

      m_bPrepareBrowserCpp = get_app()->is_true("prepare_browser_cpp");
      if (m_bPrepareBrowserCpp) start_browser_preparation();

      //if (!estatus)
      //{

      //   return estatus;

      //}
      fork([this]()
         {

            ::task_set_name("clrses20s");

            while (::task_get_run())
            {

               try
               {

                  defer_clean_session();

               }
               catch (...)
               {


               }

               ::preempt(20_s);

            }

         });

      //return estatus;

   }

   
   void script_manager::on_initialize_particle()
   {

      ::channel::on_initialize_particle();
      ::file_system_cache::on_initialize_particle();
      ::file_system_real_path_interface::on_initialize_particle();

   }


   void script_manager::destroy()
   {

      {
         synchronous_lock lock(m_pmutexBrowserPreparation);
         if (m_pprocessBrowserBuilder)
            m_pprocessBrowserBuilder->kill();
         m_pprocessBrowserBuilder.release();
      }

      m_pcache.defer_destroy_and_release();

      m_pcompiler.defer_destroy_and_release();

      ::channel::destroy();

   }


   // Call with the manager lock held.
   void script_manager::expire_debug_access_requests()
   {
      for (auto index = m_debugAccessRequests.get_count(); index > 0; --index)
      {
         auto & request = m_debugAccessRequests[index - 1];
         if (request.approved ? request.approved_at.elapsed() >= 15_minutes
                              : request.requested.elapsed() >= 5_minutes)
            m_debugAccessRequests.erase_at(index - 1);
      }
   }

   ::i64 script_manager::request_debug_access(const string & session, const string & address)
   {
      if (session.is_empty() || address.is_empty()) return 0;
      synchronous_lock lock(synchronization());
      expire_debug_access_requests();
      for (const auto & request : m_debugAccessRequests)
      {
         if (request.session == session && request.address == address) return request.id;
      }
      if (m_debugAccessRequests.get_count() >= 16) return 0;
      debug_access_request request;
      request.id = ++m_nextDebugAccessRequest;
      request.session = session;
      request.address = address;
      request.requested.Now();
      m_debugAccessRequests.add(request);
      return request.id;
   }

   bool script_manager::debug_access_approved(const string & session, const string & address)
   {
      if (session.is_empty() || address.is_empty()) return false;
      synchronous_lock lock(synchronization());
      expire_debug_access_requests();
      for (const auto & request : m_debugAccessRequests)
      {
         if (request.approved && request.session == session && request.address == address) return true;
      }
      return false;
   }

   bool script_manager::approve_debug_access(::i64 id)
   {
      synchronous_lock lock(synchronization());
      expire_debug_access_requests();
      for (auto & request : m_debugAccessRequests)
      {
         if (request.id != id || request.approved) continue;
         request.approved = true;
         request.approved_at.Now();
         return true;
      }
      return false;
   }

   bool script_manager::delete_pending_debug_access(::i64 id)
   {
      synchronous_lock lock(synchronization());
      expire_debug_access_requests();
      for (::collection::index index = 0; index < m_debugAccessRequests.get_count(); ++index)
      {
         const auto & request = m_debugAccessRequests[index];
         if (request.id == id && !request.approved)
         {
            m_debugAccessRequests.erase_at(index);
            return true;
         }
      }
      return false;
   }

   void script_manager::pending_debug_access(::array < debug_access_request > & requests)
   {
      synchronous_lock lock(synchronization());
      expire_debug_access_requests();
      requests.erase_all();
      for (const auto & request : m_debugAccessRequests)
      {
         if (!request.approved)
         {
            auto entry = request;
            entry.session.empty();
            requests.add(entry);
         }
      }
   }


   string script_manager::browser_build_command()
   {
      auto pathRoot = m_pathNetnodenet / "net";
      auto pathBuilder = pathRoot / "tools/front-end/build.py";
      if (!file()->exists(pathBuilder))
         throw ::parsing_exception("Browser builder missing: tools/front-end/build.py");

      string strPython = node()->get_environment_variable("NETNODE_BROWSER_PYTHON");
      auto pathConfiguration = pathRoot / "tools/front-end/toolchain.local.json";
      if (strPython.is_empty() && file()->exists(pathConfiguration))
         strPython = file()->as_network_payload(pathConfiguration)["python"].as_string();
      if (strPython.is_empty()) strPython = "python";
      if (strPython.contains("\""))
         throw ::parsing_exception("Browser Python setting must be an executable path, without arguments");
      return "\"" + strPython + "\" -u \"" + pathBuilder + "\" --automatic --parent-pid "
         + ::as_string(node()->current_process_identifier());
   }


   void script_manager::start_browser_preparation()
   {
      try
      {
         ::operating_system::process_pointer process(e_create, this);
         if (!process->create_child_process(browser_build_command() + " --watch", true, m_pathNetnodenet / "net"))
            throw ::parsing_exception("Unable to start automatic browser preparation; configure NETNODE_BROWSER_PYTHON");
         {
            synchronous_lock lock(m_pmutexBrowserPreparation);
            m_pprocessBrowserBuilder = process;
         }
         fork([this, process]()
         {
            while (::task_get_run())
            {
               auto strOutput = process->read();
               if (strOutput.has_character()) informationf("Browser preparation: %s", strOutput.c_str());
               if (process->has_exited())
               {
                  auto strRemaining = process->read();
                  if (strRemaining.has_character()) informationf("Browser preparation: %s", strRemaining.c_str());
                  break;
               }
               preempt(100_ms);
            }
            if (!process->has_exited()) process->kill();
         });
      }
      catch (...)
      {
         // Regular pages remain usable even if the optional toolchain is absent.
         warningf("Automatic browser preparation unavailable; check Python and Emscripten configuration");
      }
   }


   void script_manager::prepare_browser_page(const ::file::path & pathPage)
   {
      if (!m_bPrepareBrowserCpp) return;
      synchronous_lock lock(m_pmutexBrowserPreparation);
      string command;
      try
      {
         command = browser_build_command();
      }
      catch (const ::parsing_exception & error)
      {
         throw browser_build_error(error.get_message());
      }

      ::operating_system::process_pointer process(e_create, this);
      if (!process->create_child_process(command + " \"" + pathPage + "\"", true, m_pathNetnodenet / "net"))
         throw browser_build_error("Unable to start the browser compiler. Check the Python configuration.");

      string diagnostics;
      auto collect = [&](const string & output)
      {
         if (output.is_empty()) return;
         informationf("Browser compilation: %s", output.c_str());
         constexpr character_count maximum = 64 * 1024;
         if (diagnostics.length() < maximum)
            diagnostics += output.left(maximum - diagnostics.length());
      };

      auto start = ::time::now();
      while (::task_get_run())
      {
         collect(process->read());
         if (process->has_exited())
         {
            collect(process->read());
            if (process->m_exitstatus.m_iExitCode == 0) return;
            throw browser_build_error("Browser build failed.\n\n" + diagnostics);
         }
         if (start.elapsed() > 180_s) break;
         preempt(100_ms);
      }
      process->kill();
      throw browser_build_error("Browser compilation cancelled or timed out.\n\n" + diagnostics);
   }


   void script_manager::init1()
   {

      if (m_bCompiler)
      {

         //auto estatus = 

         construct_newø(m_pcache);

         //if (!estatus)
         //{

         //   return estatus;

         //}

         m_pcache->m_pmanager = this;

         m_pcompiler = allocateø script_compiler();

         //estatus = 

         m_pcompiler->initialize_dynamic_source_script_compiler(this);

         //if (!estatus)
         //{

         //   return estatus;

         //}

         m_pcompiler->m_pscriptmanager2 = this;

         //estatus = 

         m_pcompiler->init1();

         //if (!estatus)
         //{

         //   return estatus;

         //}

         file_watcher()->add_watch(m_pathNetnodenetNet, m_pcompiler, true);

      }

#ifdef WINDOWS

      // auto pcontext = get_context();

      {

         auto pwatcher = allocateø clear_include_matches_file_watcher(this);

         pwatcher->m_pmanager = this;

         // auto pcontext = get_context();

         file_watcher()->add_watch(m_pathNetnodenetNet, pwatcher, true);

      }

      ::file::listing_base listing;

      auto papp = get_app();

      listing.set_listing(m_pathNetnodenet);

      directory()->enumerate(listing);

      for (auto& path : listing)
      {

         if (case_insensitive_string_begins(path.title(), "net-"))
         {

            auto pwatcher = allocateø clear_include_matches_file_watcher(this);

            pwatcher->m_pmanager = this;

            file_watcher()->add_watch(path, pwatcher, true);

         }

      }

#endif

      LoadEnv();

      //return true;

   }


   ::file_system_real_path_interface* script_manager::get_file_system_real_path_interface()
   {

      return this;

   }


   ::pointer<script_instance>script_manager::get(const ::file_system_cache_item & pfilesystemcacheitem)
   {

      ::pointer<script>pscript;

      return get(pfilesystemcacheitem, pscript);

   }


   ::file_system_cache_item script_manager::netnode_file_path(const ::scoped_string& scopedstrName, ::file_system_interface* pfilesysteminterface)
   {

      auto pfilesystemcacheitem = pfilesysteminterface->file_system_item(scopedstrName);

      if (!pfilesystemcacheitem.is_ok())
      {

         pfilesystemcacheitem = pfilesysteminterface->file_system_item(string(scopedstrName) + ".ds");

      }

      pfilesystemcacheitem.m_strName2 = scopedstrName;

      pfilesystemcacheitem.m_strName2.find_replace("\\", "/");

      //file_system_has_script(pfilesystemcacheitem);

      return pfilesystemcacheitem;

   }


   ::pointer<script_instance>script_manager::get(const ::file_system_cache_item & pfilesystemcacheitem, ::pointer<script>& pscript)
   {

      return m_pcache->create_instance(pfilesystemcacheitem, pscript);

   }


   void script_manager::handle(::dynamic_source::httpd_socket* phttpdsocket1)
   {

      string strHead;

      class ::time timeGetHereStart;

      class ::time timeGetHereEnd;

      timeGetHereStart.Now();

      if (!m_filesystemcacheitemSeed.is_ok())
      {

         m_filesystemcacheitemSeed = netnode_file_path(m_strSeed1, this);

      }

      ::pointer<script_instance>pinstance = get(m_filesystemcacheitemSeed);

      timeGetHereEnd.Now();

      if (pinstance)
      {

         pinstance->m_itemN40585.m_timeGetHere = timeGetHereEnd - timeGetHereStart;

         phttpdsocket1->m_timeWaitingToBuild += pinstance->m_itemN40585.m_timeGetHere;

      }

      auto pinformation = phttpdsocket1->m_pInformationN40585.defer_get_new< information_n40585 >(this);

      if (!pinstance)
      {

         string strHtml;

         strHtml += "<html>";
         strHtml += "<head>";
         strHtml += "<title>";
         strHtml += "Try again soon";
         strHtml += "</title>";
         strHtml += "</head>";
         strHtml += "<body>";
         strHtml += "<h1>";
         strHtml += "Try again soon";
         strHtml += "</h1>";
         strHtml += "<p>";
         strHtml += "Root Script (seed) is compiling/building or failed to compile.";
         strHtml += "</p>";
         strHtml += "</body>";
         strHtml += "</html>";

         phttpdsocket1->m_response.file()->print(strHtml);

         return;

      }

      auto timeT1 = ::time::now();

      auto pscriptmain1 = createø < script_main >();

      pinstance->m_pscriptmain1 = pscriptmain1;

      pscriptmain1->initialize_script_main(this, phttpdsocket1, pinstance->m_pscript1);

      //pscriptmain1->defer_run_property(id_create);

      //pscriptmain1->call_procedures(id_create);

      //pscriptmain1->m_pscriptmain1 = pscriptmain1;

      //pscriptmain1->m_phttpdsocket1 = ;

      //pscriptmain1->m_pscriptmanager1 = this;

      //::string strUrl;

      //strUrl = pdssocket->request().m_strRequestUri;

      //pmain->m_url = strUrl;

      pscriptmain1->init1();

      phttpdsocket1->m_pscript = pinstance;

      pinstance->m_itemN40585.m_timeT1 = timeT1.elapsed();

      auto timeInitialize = ::time::now();

      pinstance->initialize_script_instance(pscriptmain1);

      auto timeRunCreate = ::time::now();

      pinstance->defer_run_property(id_create);

      auto timeCallCreate = ::time::now();

      pinstance->call_procedures(id_create);

      auto pthread = phttpdsocket1->get_thread();

      pinstance->m_itemN40585.m_timeCallCreateElapsed = timeCallCreate.elapsed();

      pinstance->m_itemN40585.m_timeRunCreateElapsed = timeCallCreate - timeRunCreate;

      pinstance->m_itemN40585.m_timeInitializeElapsed = timeRunCreate - timeInitialize;

      if (::is_set(pthread))
      {

         pthread->m_pobjectScript = pinstance;

         //if (::is_set(pinstance))
         //{

         //   pinstance->set_context_thread(pthread REFERENCING_DEBUGGING_COMMA_P_FUNCTION_LINE(pinstance));

         //}

      }

      pinstance->m_strDebugRequestUri = phttpdsocket1->inattr("request_uri");

      if (pinstance->m_strDebugRequestUri.case_insensitive_find_index("google") > 0)
      {

         informationf("resident");

      }

      pinstance->m_strDebugThisScript = m_filesystemcacheitemSeed.m_strName2;

      auto timeDinit = ::time::now();

      pinstance->dinit();

      pinstance->m_pscriptmain1->main_initialize();

      if (pinstance->m_iDebug > 0)
      {

         pinstance->print("<pre>" + escape_diagnostics(pinstance->m_pscript1->m_strError) + "</pre>");

      }

      if (!pinstance->m_pscript1->HasCompileOrLinkError())
      {

         class ::time timeMainRunPrefix;

         timeMainRunPrefix.Now();

         //pdssocket->m_timeMainRunPrefixElapsed = timeMainRunPrefix - timeStart;

         phttpdsocket1->m_timeMainRunStart.Now();

         auto timeRun = ::time::now();

         try
         {

            pinstance->run();

            pinstance->m_itemN40585.m_timeRunElapsed = timeRun.elapsed();

            pinstance->m_itemN40585.m_timeInitElapsed = timeRun - timeDinit;

         }
         catch (const ::heating_up_exception& e)
         {

            throw e;

         }
         catch (const exit_exception&)
         {

         }
         catch (const ::exception& e)
         {

            string str = e.get_message();

            pinstance->dprint("str");

            informationf("Error: exception * at script_manager::handle run");

            informationf("%s", str.c_str());

         }
         catch (...)
         {

            informationf("Error: Exception at script_manager::handle run");

         }

         phttpdsocket1->m_timeMainRunEnd.Now();

         try
         {

            pinstance->m_pscriptmain1->main_finalize();

         }
         catch (const ::exception&)
         {

            informationf("Error: exception at script_manager::handle main_finalize");

         }
         catch (...)
         {

            informationf("Error: Exception at script_manager::handle main_finalize");

         }

         try
         {

            if (pinstance->m_pscriptmain1->m_iDebug > 0)
            {
               pinstance->outheader("Cache-Control") = "private, no-store";
               pinstance->outheader("Pragma") = "no-cache";
               pinstance->outheader("Referrer-Policy") = "no-referrer";
            }
            pinformation->m_itema.add(pinstance->m_itemN40585);

         }
         catch (const ::exception&)
         {

            informationf("Error: exception at script_manager::handle pinformation");

         }
         catch (...)
         {

            informationf("Error: Exception at script_manager::handle pinformation");

         }

      }
      //else
      //{
      //   pdssocket->write("<html>");
      //   pdssocket->write("<head>");.
      //   pdssocket->write("<title>");
      //   pdssocket->write("Try again soon");
      //   pdssocket->write("</title>");
      //   pdssocket->write("</head>");
      //   pdssocket->write("<body>");
      //   pdssocket->write("<h1>");
      //   pdssocket->write("Try again soon");
      //   pdssocket->write("</h1>");
      //   pdssocket->write("</body>");
      //   pdssocket->write("</html>");
      //}

      //auto pinst2 = pinstance.m_p;

      //pinst2->destroy();

      //if (pinst2->m_countReference > 2)
      //{

      //   pinstance.m_p = nullptr;



      //   try
      //   {
      //      pinst2->release();
      //   }
      //   catch (const ::exception&)
      //   {
      //      informationf("Error: exception at script_manager::handle destroy pinstance");
      //   }
      //   catch (...)
      //   {
      //      informationf("Error: Exception at script_manager::handle destroy pinstance");
      //   }
      //   __check_pending_releases(pinst2);

      //}


      //try
      //{
      //   pinstance.release();
      //}
      //catch (const ::exception&)
      //{
      //   informationf("Error: exception at script_manager::handle destroy pinstance");
      //}
      //catch (...)
      //{
      //   informationf("Error: Exception at script_manager::handle destroy pinstance");
      //}

      //auto pmain2 = pmain.m_p;

      //pmain2->destroy();

      //if (pmain2->m_countReference > 0)
      //{

      //   pmain.m_p = nullptr;

      //   auto c = pmain2->release();

      //   if (c > 0)
      //   {

      //      __check_pending_releases(pmain2);

      //   }

      //}

      ::defer_destroy_and_release(pscriptmain1);

      ::defer_destroy_and_release(pinstance);

      if (::is_set(pthread))
      {

         pthread->m_pobjectScript.release();

      }

   }


   static string escape_diagnostics(string text)
   {
      text.find_replace("&", "&amp;");
      text.find_replace("<", "&lt;");
      text.find_replace(">", "&gt;");
      return text;
   }


   ::payload script_manager::get_output_internal(::dynamic_source::script_interface* pinstanceParent, const ::file_system_cache_item & pfilesystemcacheitem)
   {

//      string strName = ::str::get_word(scopedstrNameParam, "?");


      if (!pfilesystemcacheitem->is_ok())
      {

         if (pinstanceParent != nullptr)
         {

            if (pinstanceParent->m_pscriptmain1->m_iDebug > 0)
            {

               if (pinstanceParent->m_pscript1->m_textstreamError.m_pfile->size() > 0)
               {

                  pinstanceParent->m_pscriptmain1->netnodesocket()->response().m_pmemfileBody->print("script_manager::get_output_internal is_empty script parent" + pinstanceParent->m_pscript1->m_pfilesystemcacheitem->path());

               }

            }

         }

         return e_type_empty;

      }

      ::payload payload;

      {

         ::pointer<script>pscript;

         {

            ::pointer<script_interface>pimpl;

            ::pointer<::dynamic_source::script_instance>pinstance;

            {

               auto pscriptmain1 = pinstanceParent->main();

               class ::time timeGetHereStart;

               class ::time timeGetHereEnd;

               timeGetHereStart.Now();

               try
               {
                  pinstance = get(pfilesystemcacheitem, pscript);
               }
               catch (const browser_build_error & error)
               {
                  if (pscriptmain1->m_iDebug > 0)
                  {
                     pinstanceParent->outheader("Cache-Control") = "private, no-store";
                     pinstanceParent->outheader("Referrer-Policy") = "no-referrer";
                     pinstanceParent->output_file()->print(
                        "<section aria-label=\"WebAssembly build diagnostics\"><h2>WebAssembly build diagnostics</h2>"
                        "<p>Compilation or linking failed. Compiler output follows.</p><pre>"
                        + escape_diagnostics(error.get_message()) + "</pre></section>");
                  }
                  return false;
               }

               timeGetHereEnd.Now();

               auto timeGetHere = timeGetHereEnd - timeGetHereStart;

               if (pinstance)
               {

                  pinstance->m_itemN40585.m_timeGetHere = timeGetHere;

               }
               
               if (pinstanceParent)
               {

                  //if (pfilesystemcacheitem.begins_eat(m_pathNetnodePath))
                  //{

                  //   strName.begins_eat("/net/");

                  //}

                  ::string strName = pfilesystemcacheitem->path();

                  if (strName.begins_eat(m_pathNetnodenet))
                  {

                     strName.begins_eat("/net/");

                  }

                  pinstanceParent->m_pscriptmain1->netnodesocket()->m_timeWaitingToBuild += timeGetHere;

               }

               if (pinstance == nullptr || pscript == nullptr)
               {

                  return false;

               }

               if (pinstance && pinstanceParent && pscript)
               {

                  pimpl = pscriptmain1;

                  //pimpl = ::createø < script_interface >();

                  //pimpl->m_strNote = "impl://" + pinstance->m_strNote;

                  //pimpl->initialize(pinstanceParent);

                  //pimpl->m_pscript2 = pinstance->m_pscript2;

                  //pimpl->run_property(id_create);
                  //
                  //pimpl->call_routine(CREATE_ROUTINE);

                  //pimpl->init1();

                  pinstance->initialize_script_instance(pinstanceParent);

                  //pinstance->m_pscriptmain1 = pscriptmain1;

                  if (pinstanceParent->m_bOnTopicInclude && !pscriptmain1->m_pscriptinterfaceTopic)
                  {

                     pscriptmain1->m_pscriptinterfaceTopic = pinstance;

                  }

                  pinstance->m_itemN40585.m_timeT1 = pinstanceParent->m_timeLastIncludingChildElapsed;

                  auto timeInitialize = ::time::now();

                  pinstance->initialize(pimpl);

                  //auto timeRunCreate = ::time::now();

                  pinstance->m_pinstanceParent1 = pinstanceParent;

                  //pinstance->defer_run_property(id_create);

                  //auto timeCallCreate = ::time::now();

                  //pinstance->call_procedures(id_create);

                  //pinstance->m_itemN40585.m_timeCallCreateElapsed = timeCallCreate.elapsed();
                  
                  //pinstance->m_itemN40585.m_timeRunCreateElapsed = timeCallCreate - timeRunCreate;

                  pinstance->m_itemN40585.m_timeInitializeElapsed = timeInitialize.elapsed();

                  if (pinstanceParent->m_pscriptmain1->m_iDebug > 0)
                  {

                     pinstanceParent->m_strDebugRequestUri = pinstanceParent->m_pscriptmain1->netnodesocket()->m_request.m_strRequestUri;

                     pinstanceParent->m_strDebugThisScript = pfilesystemcacheitem->path();

                     ::pointer<::dynamic_source::ds_script>pdsscript = pscript;

                     if (pdsscript != nullptr)
                     {

                        try
                        {

                           if (pdsscript->m_strError.has_character())
                           {

                              pinstanceParent->output_file()->print("<pre>" + escape_diagnostics(pscript->m_strError) + "</pre>");

                           }

                        }
                        catch (...)
                        {

                        }

                     }

                  }

               }

               if (pscript->HasCompileOrLinkError())
               {

                  try
                  {

                     pinstance->destroy();

                  }

                  catch (...)
                  {

                  }
                  return false;

               }

               auto timeDinit = ::time::now();

               pinstance->dinit();

               auto timeRun = ::time::now();

               if (pinstance->m_pscriptmain1
                  && pinstance->m_pscriptmain1->netnodesocket()->m_request.m_strRequestUri.contains(".env"))
               {

                  information(".env");

               }

               payload = pinstance->run_script();

               pinstance->m_itemN40585.m_timeRunElapsed = timeRun.elapsed();

               pinstance->m_itemN40585.m_timeInitElapsed = timeRun - timeDinit;

               try
               {

                  pinstance->destroy();

               }
               catch (...)
               {

               }

               try
               {

                  auto pinformation = pinstanceParent->m_pscriptmain1->netnodesocket()->m_pInformationN40585.defer_get_new< information_n40585 >(this);

                  pinformation->m_itema.add(pinstance->m_itemN40585);

               }
               catch (...)
               {

               }

            }

         }

      }

      //auto pinst2 = pinstance.m_p;

      //if (pinst2->m_countReference > 1)
      //{

      //   pinstance.m_p = nullptr;

      //   //pinst2->release();

      //   __check_pending_releases(pinst2);

      //}

 /*     auto pimpl2 = pimpl.m_p;

      pimpl->destroy();*/

      //if (pimpl2->m_countReference > 1)
      //{

      //   pimpl.m_p = nullptr;

      //   //pimpl2->release();

      //   __check_pending_releases(pimpl2);

      //}

      return payload;

   }


   void script_manager::LoadEnv()
   {
      /*char_pointer buf;
      ::u32 dwSize = GetDllDirectory(nullptr, nullptr);
      buf = ___new ::i8[dwSize + 1024];
      GetDllDirectory(dwSize + 1024, buf);
      information(buf);
      //SetDllDirectory(buf);
      GetDllDirectory(dwSize + 1024, buf);
      information(buf);
      del*/

      //// auto pcontext = get_context();


      ::file::path str;
      str = m_pathNetnodeBase / "stage\\basis";
      str = ";" + str;
      ::file::path str2;
      str2 = m_pathNetnodeBase / "netnode\\library\\include";
      str2 = ";" + str2;
      str = str + str2;

      string strNew;
#ifdef WINDOWS_DESKTOP
      ::u32 dwSize = GetEnvironmentVariableW(L"PATH", nullptr, 0);
      LPWSTR lpsz = øraw_new wchar_t[dwSize + 1024];
      dwSize = GetEnvironmentVariableW(L"PATH", lpsz, dwSize + 1024);
      strNew = lpsz;
      delete lpsz;
#elif defined(UNIVERSAL_WINDOWS)

      throw ::exception(todo);

#else
      strNew = getenv("PATH");
#endif
      strNew += str;
#ifdef WINDOWS_DESKTOP
      SetEnvironmentVariableW(L"PATH", wstring(strNew));
#elif defined(UNIVERSAL_WINDOWS)

      throw ::exception(todo);

#else
      setenv("PATH", strNew, 1);
#endif


      // just verifying

#ifdef WINDOWS_DESKTOP

      string strPath = node()->get_environment_variable("PATH");

#elif defined(UNIVERSAL_WINDOWS)

      throw ::exception(todo);

#else
      //      LPCTSTR pcsz = getenv("PATH");
#endif

      on_load_env();

   }


   void script_manager::run(const ::file_system_cache_item& pfilesystemcacheitem)
   {

      auto pmemfile = create_memory_file();

      script_instance* pinstance = get(pfilesystemcacheitem);

      if (pinstance != nullptr)
      {

         pinstance->m_pscript1->run(pinstance);

      }

   }


   string script_manager::get_library_build_log()
   {

      //string_stream str;

      //POSITION pos = m_pcompiler->m_mapLib.get_start_position();
      //while(pos != nullptr)
      {
         //      library_class * plib;
         //      string strClass;
         //         m_pcompiler->m_mapLib.get_next_assoc(pos, strClass, (void * &) plib);
         //         memfile.transfer_from(plib->m_memfileError);
      }

      //str << m_strPersistentError;

      //return str;

      return m_strPersistentError;

   }




   script_manager::clear_include_matches_file_watcher::clear_include_matches_file_watcher(::particle* pparticle)
   {

      m_pmanager = nullptr;

      initialize(pparticle);

   }


   void script_manager::clear_include_matches_file_watcher::operator()(::file::action* paction)
   {

      ::file::path path;

      path = paction->m_pathFolder;

      path /= paction->m_pathFile;

      if (path.case_insensitive_contains("\\.git\\") || path.case_insensitive_contains("/.git/"))
      {

         return;

      }

      if (path.case_insensitive_contains("\\.git") || path.case_insensitive_contains("/.git"))
      {

         return;

      }

      if (path.case_insensitive_ends(".tmp"))
      {

         return;

      }

      // todo (camilo) equal file comparison, for clearing include matching only changed files
      try
      {

         m_pmanager->clear_file_system_cache_item(path);

      }
      catch (...)
      {

      }

      try
      {

         _synchronous_lock synchronouslock(m_pmanager->m_pmutexShouldBuild, DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);

         m_pmanager->m_mapShouldBuild2[path] = true;

      }
      catch (...)
      {

      }

   }


   ::file::real_and_logical_path script_manager::_real_path2(const ::file::path& strBase, const ::file::path& str)
   {
      
      ::file::path strRealPath = strBase / str;

      auto realandlogicalpath = _real_path1(strRealPath);

      return realandlogicalpath;

      //if (file_system_file_exists(pfilesystemcacheitem))
      //   return pfilesystemcacheitem;
      //else if (file_system_is_folder(pfilesystemcacheitem))
      //   return pfilesystemcacheitem;
      //else
      //   return {};
   }

   // #ifdef WINDOWS
   // #define is_absolute_path(scopedstr) ((isalpha(scopedstr[0]) && psz[1] == ':') \
   //    || (scopedstr[0] == '\\' && psz[1] == '\\'))
   // #else
   // #define is_absolute_path(scopedstr) (scopedstr[0] == '/')
   // #endif


   ::file::real_and_logical_path script_manager::_real_path1(const ::scoped_string & scopedstrName)
   {

      //#ifdef WINDOWS
      //
      //      if(file_path_is_absolute(str))
      //      {
      //
      //         if(file_system_file_exists(str))
      //            return str;
      //         return "";
      //      }
      //      else
      //      {
      //         return real_path(m_pathNetnodenetNet, str);
      //      }
      //#else

      ::file::path path;

      if (file_path_is_absolute(scopedstrName))
      {

         path = path_system()->real_path(scopedstrName);

      }

      if (path.has_character())
      {

         return { path, scopedstrName };

      }

      auto pathLogical = m_pathNetnodenetNet / scopedstrName;

      path = path_system()->real_path(pathLogical);

      return { path, pathLogical };
      
   }

   
   ::pointer<::dynamic_source::session>script_manager::get_session(const ::scoped_string& scopedstrId)
   {

      _synchronous_lock synchronouslock(m_pmutexSession, DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);

      auto p = m_mapSession.find(scopedstrId);

      if (p)
      {

         auto timeNow = ::earth::time::now();

         auto timeExpiry = p->element2()->m_timeExpiry;

         if (timeNow < timeExpiry)
         {

            p->element2()->m_timeExpiry = ::earth::time::now() + m_timeSessionExpiration;

            return p->element2();

         }

         p->element2().m_p->~session();

         ::new(p->element2().m_p) ::dynamic_source::session();
         
         p->element2()->initialize_dynamic_source_session(scopedstrId, this);

         return p->element2();

      }

      auto psession = allocateø ::dynamic_source::session();

      psession->initialize_dynamic_source_session(scopedstrId, this);

      psession->m_timeExpiry = ::earth::time::now() + m_timeSessionExpiration;

      m_mapSession.set_at(scopedstrId, psession);

      return psession;

   }


   void script_manager::defer_clean_session()
   {

      _synchronous_lock synchronouslock(m_pmutexSession, DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);

      ::earth::time timeNow;

      timeNow = ::earth::time::now();

      auto p = m_mapSession.begin();

      while (!m_mapSession.is_end(p))
      {

         auto pNext = p + 1;

         if (p->payload().is_null())
         {

            m_mapSession.erase(p);

         }
         else if (p->element2()->m_countReference <= 1)
         {

            if (timeNow > p->element2()->m_timeExpiry)
            {

               m_mapSession.erase(p);

            }

         }

         p = pNext;

      }

   }


   //   ::u32 ThreadProcRsa(LPVOID lp)
   //   {
   //      script_manager * pmanager = (script_manager *) lp;
   //      pmanager->calc_rsa_key();
   //      return 0;
   //   }

   ::pointer<::crypto::rsa>script_manager::get_rsa_key()
   {

      /*if(m_timeLastRsa.elapsed() > (5000))
      {

         calc_rsa_key();

         m_timeLastRsa= ::time::now();

      }*/

      _synchronous_lock synchronouslock(m_pmutexRsa, DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);

      auto psystem = system();

      auto pcrypto = psystem->crypto();

      return pcrypto->generate_rsa_key();

   }


   string script_manager::get_rsa_key(script_interface* pscriptinterface)
   {

      pscriptinterface->session_id(); // trigger session creation;

      ::pointer<::crypto::rsa>prsa = get_rsa_key();

      pscriptinterface->set_session_payload("rsa", prsa);

      return prsa->n;

   }




   void script_manager::calc_rsa_key()
   {

      auto psystem = system();

      auto pcrypto = psystem->crypto();

      auto prsa = pcrypto->generate_rsa_key();

      _synchronous_lock synchronouslock(m_pmutexRsa, DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);

      m_rsaptra.add(prsa);

      if (m_rsaptra.get_size() > 23)
      {

         m_rsaptra.erase_at(0);

      }

   }

   void script_manager::on_load_env()
   {
   }

   void script_manager::register_plugin(const ::scoped_string & scopedstrHost, const ::file_system_cache_item& pfilesystemcacheitem, script* pscript)
   {

      plugin_map_item item;

      item.m_strHost = scopedstrHost;
      item.m_strScript = pfilesystemcacheitem.path();
      item.m_strPlugin = pfilesystemcacheitem.m_strName2;

      m_pluginmapitema.add(___new plugin_map_item(item));

      m_pcache->register_script(pfilesystemcacheitem, pscript);


   }

   string script_manager::get_root_plugin()
   {
      return "netnode://script_seed";
   }


   void script_manager::wait_link_out(const ::scoped_string & scopedstrServer, ::sockets::link_in_socket* pinsocket)
   {

      while (true)
      {

         if (has_link_out_link(scopedstrServer, pinsocket, nullptr))
            break;

         sleep(100_ms);

      }

   }


   bool script_manager::has_link_out_link(const ::scoped_string & scopedstrServer, ::sockets::link_in_socket* pinsocket, ::httpd::socket* phttpdsocket)
   {

      _synchronous_lock synchronouslock(m_pmutexOutLink, DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);

      auto p = m_mapOutLink.find(scopedstrServer);

      ::sockets::link_out_socket* psocket = nullptr;

      if (::is_ok(p))
      {

         psocket = p->element2();

         if (psocket != nullptr)
         {

            single_lock sl2(m_pmutexInLink, true);

            if (phttpdsocket != nullptr)
            {

               pinsocket->m_in = phttpdsocket;

               ASSERT(pinsocket->get_input_memory_file() != nullptr);

               pinsocket->get_input_memory_file()->write(phttpdsocket->get_input_memory_file());

               pinsocket->server_to_link_in(phttpdsocket);

               phttpdsocket->set_end();

            }

            m_pmapInLink->set_at(psocket, pinsocket);

         }

         m_mapOutLink.erase(scopedstrServer);

      }

      if (psocket == nullptr)
         return false;

      return true;

   }

   ::sockets::link_in_socket* script_manager::get_link_in(const ::scoped_string & scopedstrServer, ::sockets::link_out_socket* poutsocket)
   {

      single_lock sl2(m_pmutexInLink, true);

      auto iterator = m_pmapInLink->find(poutsocket);

      {

         single_lock sl3(m_pmutexTunnel, true);

         tunnel_map_item item;

         item.m_strServer = scopedstrServer;
         item.m_time.Now();

         m_mapTunnel.set_at(scopedstrServer, item);

      }

      if (::is_ok(iterator))
         return nullptr;

      ::sockets::link_in_socket* pinsocket = iterator->element2();

      m_pmapInLink->erase(poutsocket);

      return pinsocket;

   }


   bool script_manager::is_online(const ::scoped_string & scopedstrServer)
   {

      _synchronous_lock synchronouslock(m_pmutexTunnel, DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);

      auto p = m_mapTunnel.find(scopedstrServer);

      if (::is_end(p))
      {

         return false;

      }

      if (p->payload().m_time.elapsed() > 60_s)
      {

         return false;

      }

      return true;

   }


   ::sockets::link_out_socket* script_manager::create_link_out(const ::scoped_string & scopedstrServer, ::httpd::socket* phttpdsocket)
   {

      ::sockets::link_out_socket* psocket = ___new sockets::link_out_socket ();

      //psocket->m_phandler = phttpdsocket->m_phandler;

      psocket->SetSocketHandler(phttpdsocket->socket_handler());

      {

         _synchronous_lock synchronouslock(m_pmutexTunnel, DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);

         tunnel_map_item item;

         item.m_strServer = scopedstrServer;
         item.m_time.Now();

         m_mapTunnel.set_at(scopedstrServer, item);

      }

      {

         _synchronous_lock synchronouslock(m_pmutexOutLink, DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);

         m_mapOutLink.set_at(scopedstrServer, psocket);

      }

      return psocket;

   }


   i32_size script_manager::get_image_size(const ::file::path& strFile)
   {

      _single_lock synchronouslock(m_pmutexImageSize);

      synchronouslock._lock();

      ::i32_size size;

      if (m_mapImageSize.find(strFile, size))
         return size;

      synchronouslock.unlock();

      size.cx = 49;

      size.cy = 49;

      if (extract_image_size(strFile, &size))
      {

         synchronouslock._lock();

         m_mapImageSize.set_at(strFile, size);

         synchronouslock.unlock();

      }

      return size;

   }


   bool script_manager::extract_image_size(const ::file::path& strFile, ::i32_size* psize)
   {

      // auto pcontext = get_context();

      auto pfile = file()->get_file(strFile, ::file::e_open_binary | ::file::e_open_read | ::file::e_open_share_deny_write | ::file::e_open_no_exception_on_open);

      if (!pfile || pfile->m_estatus.failed())
      {

         return false;

      }

      // http://www.cplusplus.com/forum/beginner/45217/

      pfile->seek_to_end();

      filesize len = pfile->get_position();

      if (len < 24)
      {
         return false;
      }

      pfile->seek_to_begin();

      // Strategy:
      // reading GIF dimensions requires the first 10 bytes of the file
      // reading PNG dimensions requires the first 24 bytes of the file
      // reading JPEG dimensions requires scanning through jpeg chunks
      // In all formats, the file is at least 24 bytes big, so we'hi read that always
      ::u8 buf[24];

      if (pfile->read({ buf, 24 }) < 24)
      {
         return false;
      }

      // http://www.64lines.com/jpeg-width-height
      if (buf[0] == 0xFF && buf[1] == 0xD8 && buf[2] == 0xFF && buf[3] == 0xE0 && buf[6] == 'J' && buf[7] == 'F' && buf[8] == 'I' && buf[9] == 'F' && buf[10] == '\0')
      {
         ::u16 block_length = buf[4] * 256 + buf[5];
         ::i32 i = 4;
         while (i < len)
         {

            i += block_length;               //Increase the file index to get to the next block

            if (i >= len)
               return false;   //Check to protect against segmentation faults

            pfile->set_position(i);

            if (pfile->read({ buf, 4 }) < 4)
               return false;

            if (buf[i] != 0xFF)
               return false;   //Check that we are truly at the start of another block

            if (buf[i + 1] == 0xC0)
            {
               //0xFFC0 is the "Start of frame" marker which contains the file i32_size
               //The structure of the 0xFFC0 block is quite simple [0xFFC0][ushort length][uchar precision][ushort x][ushort y]

               if (pfile->read({ buf, 5 }) < 5)
                  return false;

               psize->cy = buf[i + 1] * 256 + buf[i + 2];
               psize->cx = buf[i + 3] * 256 + buf[i + 4];
               return true;
            }
            else
            {
               block_length = buf[2] * 256 + buf[3];   //Go to the next block
            }
         }
         return false;
      }

      // JPEG: (first two bytes of buf are first two bytes of the jpeg file; rest of buf is the DCT frame
      if (buf[0] == 0xFF && buf[1] == 0xD8 && buf[2] == 0xFF)
      {

         psize->cy = (buf[7] << 8) + buf[8];

         psize->cx = (buf[9] << 8) + buf[10];

         return true;

      }

      // GIF: first three bytes say "GIF", next three give version number. Then dimensions
      if (buf[0] == 'G' && buf[1] == 'I' && buf[2] == 'F')
      {

         psize->cx = buf[6] + (buf[7] << 8);

         psize->cy = buf[8] + (buf[9] << 8);

         return true;

      }

      // PNG: the first frame is by definition an IHDR frame, which gives dimensions
      if (buf[0] == 0x89 && buf[1] == 'P' && buf[2] == 'N' && buf[3] == 'G' && buf[4] == 0x0D && buf[5] == 0x0A && buf[6] == 0x1A && buf[7] == 0x0A
         && buf[12] == 'I' && buf[13] == 'H' && buf[14] == 'D' && buf[15] == 'R')
      {

         psize->cx = (buf[16] << 24) + (buf[17] << 16) + (buf[18] << 8) + (buf[19] << 0);

         psize->cy = (buf[20] << 24) + (buf[21] << 16) + (buf[22] << 8) + (buf[23] << 0);

         return true;

      }

      return false;

   }


   ::file::path script_manager::get_stage_path(const ::file::path& strScriptPath)
   {

      ::file::path strPath = strScriptPath;

      strPath.find_replace(":/", ".");
      strPath.find_replace(":\\", ".");
      strPath.find_replace("/", ".");
      strPath.find_replace("\\", ".");
//#ifdef WINDOWS
      return m_pathBase / "netnode/netnode" / m_pcompiler->m_strDynamicSourceStage / m_pcompiler->m_pintegrationcontext->m_strStagePlatform / m_pcompiler->m_strDynamicSourceConfiguration / strPath;
//#else
  //    strPath.begins_eat(".");
      //return "/ca2/stage/"+m_pcompiler->m_strStagePlatform+"/","lib" + strPath);
    //  return ::file::path("/ca2") / m_pcompiler->m_strDynamicSourceStage / "x86" / "lib" + strPath;
//#endif

   }


   ::file::path script_manager::get_full_stage_path(const ::file::path& strScript)
   {

      return get_stage_path(strScript);

   }


   ::file::path script_manager::netnode_file_path(const ::file::path& strName, const ::scoped_string & scopedstrModifier)
   {

      ::file::path strTransformName = strName;

      strTransformName.find_replace(":", "");

      ::file::path strScript;

      strScript = strName.title();

      //// auto pcontext = get_context();

      auto pathProjectRoot = path_system()->logical_path(m_pcompiler->m_pintegrationcontext->m_pathProjectRoot);

#ifdef WINDOWS

      return pathProjectRoot / m_pcompiler->m_strDynamicSourceStage / m_pcompiler->m_pintegrationcontext->m_strPlatform / m_pcompiler->m_strDynamicSourceConfiguration / "dynamic_source" / strTransformName.folder() / strScript + scopedstrModifier + ".dll";

#else

      return pathProjectRoot / m_pcompiler->m_strDynamicSourceStage / m_pcompiler->m_pintegrationcontext->m_strStagePlatform / m_pcompiler->m_strDynamicSourceConfiguration / "dynamic_source" / strTransformName.folder() / strScript + scopedstrModifier + ".so";

#endif

   }


   bool script_manager::should_build(const ::file::path& strScriptPath)
   {

      _synchronous_lock synchronouslock(m_pmutexShouldBuild, DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);

      ::logic::boolean bShouldBuild = false;

      if (!m_mapShouldBuild2.find(strScriptPath, bShouldBuild))
      {

         return false;

      }

      return bShouldBuild;

   }

} // namespace dynamic_source





