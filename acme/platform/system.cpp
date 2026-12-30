#include "platform.h"
#include "acme/filesystem/filesystem/resource_folder_pool.h"
#include "library.h"
#include "node.h"
#include "acme.h"
#include "system_setup.h"
#include "system.h"
#include "release_mode_trace_level.h"
#include "console_lifecycle_trace.h"
#include "startup_delay_debug.h"
#include "shutdown_delay_debug.h"
#include "std_trace_output.h"
#include "system_factory.h"
//#include "sequencer.h"
#include "application.h"
#include "acme/nano/nano.h"
#include "acme/nano/http/http.h"
#include "component.h"
#include "hyperlink.h"
#include "session.h"
#include "simple_log.h"
#include "subsystem.h"
#include "acme/accessibility/accessibility.h"
#include "acme/innate_ui/innate_ui.h"
#include "acme/compress/compress.h"
#include "acme/compress/uncompress.h"
#include "acme/constant/id.h"
#include "acme/constant/user_message.h"
//#include "acme/constant/idpool.h"
#include "acme/exception/library_not_loaded.h"
#include "acme/filesystem/filesystem/directory_system.h"
#include "acme/filesystem/filesystem/file_system.h"
#include "acme/filesystem/filesystem/path_system.h"
#include "acme/filesystem/filesystem/directory_system.h"
#include "acme/filesystem/filesystem/file_context.h"
#include "acme/filesystem/filesystem/file_system.h"
#include "acme/filesystem/file/transfer.h"
#include "acme/graphics/image/pixmap.h"
#include "acme/exception/interface_only.h"
#include "acme/exception/translator.h"
#include "acme/handler/extended_topic.h"
#include "acme/handler/request.h"
#include "acme/handler/topic.h"
#include "acme/user/micro/message_box.h"
#include "acme/operating_system/dynamic_library.h"
#include "acme/operating_system/file.h"
#include "acme/operating_system/process_process.h"
#include "acme/operating_system/summary.h"
#include "acme/parallelization/synchronous_lock.h"
#include "acme/platform/debug.h"
#include "acme/platform/node.h"
#include "acme/platform/profile_logger.h"
#include "acme/prototype/datetime/datetime.h"
#include "acme/prototype/mathematics/mathematics.h"
#include "acme/prototype/prototype/prototype.h"
#include "acme/prototype/prototype/url.h"
#include "acme/regular_expression/context.h"
//#include "acme/prototype/prototype/payload.h"
//#include "acme/prototype/string/hex.h"
#include "acme/nano/http/http.h"
#include "acme/nano/speech/speech.h"
#include "acme/user/micro/user.h"
#include "acme/windowing/sandbox/host_interaction.h"
#include "acme/windowing/window.h"
#include "acme/windowing/windowing.h"
#include "acme/windowing/windowing_policy.h"
#include "graphics/image/pixmap.h"
#include "prototype/string/_str.h"
#include "user/micro/message_box.h"
// #include "acme/user/user/conversation.h"

#if defined(LINUX)

bool debian_is_package_installed(const ::scoped_string & scopedstrPackageName);
::string_array_base debian_not_installed_packages(const ::string_array_base & straPackageNames);
::string debian_install_packages_command_line(const ::string_array_base & straPackageNames);
::string debian_install_package_file_command_line(const ::file::path & pathPackageFile);
::string_array_base debian_run_operating_system_package_installation_update_command_line_array();


bool fedora_is_package_installed(const ::scoped_string & scopedstrPackageName);
::string_array_base fedora_not_installed_packages(const ::string_array_base & straPackageNames);
::string fedora_install_packages_command_line(const ::string_array_base & straPackageNames);
::string fedora_install_package_file_command_line(const ::file::path & pathPackageFile);
::string_array_base fedora_run_operating_system_package_installation_update_command_line_array();


bool opensuse_is_package_installed(const ::scoped_string & scopedstrPackageName);
::string_array_base opensuse_not_installed_packages(const ::string_array_base & straPackageNames);
::string opensuse_install_packages_command_line(const ::string_array_base & straPackageNames);
::string opensuse_install_package_file_command_line(const ::file::path & pathPackageFile);
::string_array_base opensuse_run_operating_system_package_installation_update_command_line_array();

#endif

//extern "C" void nano_dynamic_library_factory(::factory::factory * pfactory);


//CLASS_DECL_ACME void subsystem_factory(::factory::factory * pfactory);

//#elif defined(UNIVERSAL_WINDOWS)
//
//extern "C" void nano_user_universal_windows_factory(::factory::factory * pfactory);
//
//#endif
//
//#elif defined(MACOS)
//
//extern "C" void nano_user_macos_factory(::factory::factory* pfactory);
//
//#endif


void operating_system_factory(::factory::factory * pfactory);

CLASS_DECL_ACME::string get_operating_system_name();


CLASS_DECL_ACME void exception_message_box(::particle* pparticle, ::exception& exception,
   const ::scoped_string & scopedstrMoreDetails);


CLASS_DECL_ACME void trace_category_static_init(::platform::system* psystem);


CLASS_DECL_ACME void trace_category_static_term();


CLASS_DECL_ACME bool is_x11();


CLASS_DECL_ACME bool is_wayland();


::file::path _system_config_folder_path()
{

   ::file::path pathSystemConfigFolder;

#ifdef WINDOWS

   pathSystemConfigFolder = getenv("AppData");

#else // WINDOWS

   pathSystemConfigFolder = getenv("HOME");

#ifdef MACOS

   pathSystemConfigFolder /= "Application Support";

#else // MACOS

   pathSystemConfigFolder /= ".config";

#endif // !MACOS

#endif // !WINDOWS

   return pathSystemConfigFolder;

}


::file::path _ca2_config_system_folder_path()
{

   auto pathSystemConfigFolder = _system_config_folder_path();

   auto pathCa2ConfigSystemFolder = pathSystemConfigFolder / "ca2/config/system";

   return pathCa2ConfigSystemFolder;

}


CLASS_DECL_ACME ::string international_date_time_with_milliseconds(const class ::time & time)
{

   ::string strTime;

   ::earth::time earthtime(time);

   strTime.formatf("%04d-%02d-%02d %02d:%02d:%02d %03d",
                  earthtime.year(),
                  earthtime.month(),
                  earthtime.day(),
                  earthtime.hour(),
                  earthtime.minute(),
                  earthtime.second(),
                  time.millisecond());


   return strTime;

}

//static ::platform::system * g_psystem = nullptr;


//extern const_char_pointer g_pszTopLevelDomainList[];


enum_dialog_result message_box_for_console(const ::scoped_string& scopedstr, const ::scoped_string& scopedstrTitle,
   const ::user::enum_message_box& emessagebox);


#include "acme/_operating_system.h"


void initialize_nano_http(::factory::factory* pfactory);
void set_common_system_image_color_indexes(const ::color_indexes & colorindexes);

namespace platform
{

#if STARTUP_DELAY_DEBUG || SHUTDOWN_DELAY_DEBUG
   static long long console_trace_now()
   {

      return std::chrono::duration_cast<std::chrono::nanoseconds>(
         std::chrono::steady_clock::now().time_since_epoch()).count();

   }
#endif


   console_lifecycle_trace::console_lifecycle_trace() :
      m_iPhaseStart(0),
      m_bShuttingDown(false)
   {

#if STARTUP_DELAY_DEBUG
      m_iPhaseStart = console_trace_now();
#endif

   }


   console_lifecycle_trace::~console_lifecycle_trace()
   {

#if SHUTDOWN_DELAY_DEBUG
      if (m_bShuttingDown)
      {

         std::fprintf(stderr, "Shutdown phase 'console entry point: shutdown through system release': %.3f ms\n",
            (console_trace_now() - m_iPhaseStart) / 1000000.0);

      }
#endif

   }


   void console_lifecycle_trace::system_constructed()
   {

#if STARTUP_DELAY_DEBUG
      auto iNow = console_trace_now();
      std::fprintf(stderr, "Startup phase 'console entry point: construct system': %.3f ms\n",
         (iNow - m_iPhaseStart) / 1000000.0);
      m_iPhaseStart = iNow;
#endif

   }


   void console_lifecycle_trace::system_initialized()
   {

#if STARTUP_DELAY_DEBUG
      std::fprintf(stderr, "Startup phase 'console entry point: initialize system': %.3f ms\n",
         (console_trace_now() - m_iPhaseStart) / 1000000.0);
#endif

   }


   void console_lifecycle_trace::start_shutdown()
   {

#if SHUTDOWN_DELAY_DEBUG
      m_iPhaseStart = console_trace_now();
      m_bShuttingDown = true;
#endif

   }


   ::platform::system* system::s_p = nullptr;


   system::system()
   {

      m_presourcefolderpool = new ::resource_folder_pool;

      m_bAttemptedToInitializeMatter = false;

      if (!s_p)
      {

         s_p = this;

      }

      m_pcontext = nullptr;
      // m_papexsystem = nullptr;
      // m_paquasystem = nullptr;
      // m_paurasystem = nullptr;
      // m_paxissystem = nullptr;
      // m_pbasesystem = nullptr;
      // m_pbredsystem = nullptr;
      // m_pcoresystem = nullptr;

#ifndef WINDOWS

      ::unsetenv("LD_LIBRARY_PATH");

#endif

      // Let get_trace_level() resolve the build default and any command-line
      // or configuration override during logger initialization.
      m_etracelevelMinimum = e_trace_level_undefined;

      m_bBranchMainThread = false;
      m_bSystemLoadedFromALibrary = false;


#ifdef _DEBUG
      ::atom atom;
      ::i32 iAtom1 = sizeof(atom);
      ::i32 iAtomType = sizeof(atom.m_etype);
      ::i32 iDomainId = sizeof(atom.m_domainid);
      ::payload payload;
      auto pType = &payload.m_etype;
      auto pAll = &payload.m_payloadall;
      ::i32 iType = sizeof(payload.m_etype);
      ::i32 iAll = sizeof(payload.m_payloadall);
      ::i32 iThis = sizeof(payload);
      ::i32 iAddUp = 0;
#if REFERENCING_DEBUGGING
      iAddUp += sizeof(payload.m_preferer);
#endif
      ::i32 iETypeSizeHere = (::i32)((::u8*)pAll - (::u8*)pType);
      // Account for compiler-inserted member and trailing alignment padding.
#if REFERENCING_DEBUGGING
      auto pLastEnd = reinterpret_cast<const unsigned char *>(&payload.m_preferer) + sizeof(payload.m_preferer);
#else
      auto pLastEnd = reinterpret_cast<const unsigned char *>(pAll) + sizeof(payload.m_payloadall);
#endif
      auto memberExtent = pLastEnd - reinterpret_cast<const unsigned char *>(&payload);
      auto payloadAlignment = alignof(::payload);
      ::i32 iComputed = static_cast<::i32>(
         ((memberExtent + payloadAlignment - 1) / payloadAlignment) * payloadAlignment);
      ::i32 iColor = sizeof(payload.m_color);
      ::i32 iStr = sizeof(payload.m_str);
      ::i32 iHls = sizeof(payload.m_hls);
      ::i32 iTime = sizeof(payload.m_time);
      ::i32 iAtom = sizeof(payload.m_atomPayload);
      ::i32 iFileTime = sizeof(payload.m_filetime);
      ::i32 iEarthTime = sizeof(payload.m_earthtime);
      if (iThis != iComputed)
      {

#ifndef RASPBERRYPIOS

         throw 0;

#endif

      }
#endif

      m_pintstringLanguageResourceMap = nullptr;

      m_bFinalizeIfNoSession = false;
      m_bFinalizeIfNoSessionSetting = true;
      m_bOperatingAmbientFactory = false;
      m_bGraphicsFactory = false;
      m_bWindowingFactory = false;


      m_timeProcedureTimerMinimumResolution = 10_ms;


      m_bRunMainLoop = true;

      operating_system_factory(factory());

      factory()->add_factory_item < ::nano::http::get>();
      factory()->add_factory_item < ::component >();
      factory()->add_factory_item < ::micro::message_box, ::user_interface::message_box >();
      factory()->add_factory_item < ::parallelization::mutex >();

      color_indexes bgra_indexes{2, 1, 0, 3 };
      color_indexes rgba_indexes{0, 1, 2, 3 };

#if defined(WINDOWS_DESKTOP)
      m_bDefaultRedLower = false;
      set_common_system_image_color_indexes(bgra_indexes);
#elif defined(LINUX)
      m_bDefaultRedLower = false;
      set_common_system_image_color_indexes(bgra_indexes);
#elif defined(FREEBSD) || defined(OPENBSD) || (defined(UNIVERSAL_WINDOWS) && OSBIT == 32)
      m_bDefaultRedLower = false;
      set_common_system_image_color_indexes(bgra_indexes);
#elif defined(__ANDROID__)
      m_bDefaultRedLower = false;
      set_common_system_image_color_indexes(bgra_indexes);
#else
      m_bDefaultRedLower = true;
      set_common_system_image_color_indexes(rgba_indexes);
#endif




   }


   system::~system()
   {

      SHUTDOWN_DELAY_TRACE_SCOPE("system destructor body");

      ::task_release();

      const bool traceShutdown = get_trace_level() >= e_trace_level_debug;
      if (traceShutdown)
         debug() << "platform::system::~system() (start)";

      m_pparticleSynchronization.release();

      trace_category_static_term();

      m_pcontext = nullptr;
      // m_papexsystem = nullptr;
      // m_paquasystem = nullptr;
      // m_paurasystem = nullptr;
      // m_paxissystem = nullptr;
      // m_pbasesystem = nullptr;
      // m_pbredsystem = nullptr;
      // m_pcoresystem = nullptr;

      if (traceShutdown)
         debug() << "platform::system::~system() (destroyed)";

      delete m_presourcefolderpool;
      m_presourcefolderpool = nullptr;

      if (s_p == this)
      {

         s_p = nullptr;

      }

      //::acme::get()->m_pmanualresethappeningReadyToExit->set_happening();
      //on_system_before_destroy();

   }


   void system::set_zip_file_session_maximum(::collection::count count)
   {

      m_countZipFileSessionMaximum.store(maximum((::collection::count) 1, count), ::std::memory_order_relaxed);

   }


   ::collection::count system::zip_file_session_maximum() const
   {

      return m_countZipFileSessionMaximum.load(::std::memory_order_relaxed);

   }


   ::resource_folder_pool * system::resource_folder_pool()
   {

      return m_presourcefolderpool;

   }


   void system::application_main()
   {

      if (!m_papplicationMain)
      {

         øraw_construct(m_papplicationMain);

      }

      m_pcontext = m_papplicationMain;
      application_main(m_papplicationMain);

   }


   void system::transfer_application(::pointer < ::platform::application >&& papplication)
   {

      m_papplicationMain = ::transfer(papplication);

      m_pcontext = m_papplicationMain;

   }


   // void system::on_set_platform()
   // {
   //
   //    ::platform::context::on_set_platform();
   //
   // }
   //

   enum_trace_level system::get_trace_level()
   {

      if (m_etracelevelMinimum != e_trace_level_undefined)
      {

         return m_etracelevelMinimum;

      }

      enum_trace_level etracelevel = e_trace_level_none;

      // if(is_debugger_attached())
      // {

      //    etracelevel = e_trace_level_information;

      // }
      // else
      // {

      //    etracelevel = e_trace_level_warning;

      // }

#ifdef _DEBUG

      etracelevel = e_trace_level_information;

#else

      etracelevel = CA2_RELEASE_MODE_TRACE_LEVEL;

      auto pathCa2ConfigSystemFolder = _ca2_config_system_folder_path();

      auto pathTraceLevelInformation = pathCa2ConfigSystemFolder / "trace_level_information.txt";

      if (this->has_argument("--plogwriter"))
      {

         informationf("selecting informational trace\n");

         etracelevel = e_trace_level_information;

      }
      else if (file_exists(pathTraceLevelInformation))
      {

         etracelevel = e_trace_level_information;

      }

#endif

      //if (etracelevel > e_trace_level_debug)
      //{

      auto strTraceLevel = this->get_argument_begins_eat("--trace-level=");

      if (strTraceLevel == "debug")
      {

         etracelevel = e_trace_level_debug;

      }
      else if (strTraceLevel == "information")
      {

         etracelevel = e_trace_level_information;

      }
      else if (strTraceLevel == "warning")
      {

         etracelevel = e_trace_level_warning;

      }

      //         for (::i32 i = 0; i < this->get_argument_count1(); i++)
      //         {
      //
      //            string strArg = this->get_argument1(i);
      //
      //            if (strArg == "verbose")
      //            {
      //
      //               etracelevel = e_trace_level_information;
      //
      //               break;
      //
      //            }
      //
      //         }

      //      }

      m_etracelevelMinimum = etracelevel;

      return m_etracelevelMinimum;

   }


   void system::defer_initialize_matter()
   {

      if (m_bAttemptedToInitializeMatter)
      {

         return;

      }

      initialize_matter();

   }


   void system::initialize_matter()
   {

      if (application()->m_bResource)
      {

         bool bMatterFromHttpCache = false;

         bool bMatterFromResource = false;

         auto pfile = file()->create_resource_file("app/_matter/main/_std/_std/Thomas Borregaard Sørensen.dedicatory");

         if (pfile)
         {

            information() << "found Thomas Borregaard Sørensen.dedicatory";

            bMatterFromResource = true;

         }
         else
         {

            warning() << "Thomas Borregaard Sørensen.dedicatory not found";

         }

         if (bMatterFromResource)
         {

            directory_system()->m_bMatterFromHttpCache = false;

            directory_system()->m_bMatterFromResource = true;

         }
         else
         {

            if (m_iMatterFromHttpCache == -1)
            {

               ::file::path pathSide = m_papplicationMain->appdata() / "_matter";

               ::file::path pathLocal = local_get_matter_path("app/_matter/main");

               bool bFileSystemMatter = directory_system()->is(pathSide) || directory_system()->is(pathLocal);

               bMatterFromHttpCache = !bFileSystemMatter;

            }
            else
            {

               bMatterFromHttpCache = m_iMatterFromHttpCache != 0;

            }

            directory_system()->m_bMatterFromHttpCache = bMatterFromHttpCache;

            directory_system()->m_bMatterFromResource = false;

         }

         m_bAttemptedToInitializeMatter = true;

      }

   }

   //void system::prepare_application()
   //{

   //   if (!is_task_set2())
   //   {
   //      
   //      branch_synchronously();

   //   }

   //   auto psession = session();

   //   if (psession == nullptr)
   //   {

   //      return;

   //   }

   //   auto papplication = psession->get_application(
   //      m_papplication->m_strAppId, true, nullptr);

   //   if (!papplication)
   //   {

   //      throw ::exception(error_failed, "failed to get application to be prepared");

   //   }

   //   papplication->prepare_application();

   //}


   ::task_message_queue* system::task_message_queue()
   {

      if (!m_ptaskmessagequeue)
      {

         create_task_message_queue();

      }

      return m_ptaskmessagequeue;

   }


   ::thread_storage* system::thread_storage(const ::task_index& taskindex)
   {

      critical_section_lock lock(&m_criticalsectionThreadStorage);

      auto pthreadstorage = _thread_storage_unlocked(taskindex);

      return pthreadstorage;

   }


   ::thread_storage* system::_thread_storage_unlocked(const ::task_index& taskindex)
   {

      auto ppairThreadStorage = m_mapThreadStorage.find(taskindex);

      if (!ppairThreadStorage)
      {

         return nullptr;

      }

      return &ppairThreadStorage->m_element2;

   }



   void system::on_initialize_particle()
   {
      ::platform::platform::on_initialize_particle();

      ::task::on_initialize_particle();

      //::output_debug_string("Going to create simple plogwriter\n");

      //m_plogger = create_newø < ::simple_log >();

      constructø(m_plogger);

      // {
      //
      //    ::trace_statement tracestatmentStartTime(this);
      //
      //    tracestatmentStartTime.m_etracelevel = e_trace_level_none;
      //
      //    tracestatmentStartTime << "Start Time: " << international_date_time_with_milliseconds(m_timeStart);
      //
      // }

      //constructø(m_pmutexTask);

      //constructø(m_pmutexTaskOn);

      //::output_debug_string("output_debug_string : simple plogwriter created\n");

      //information() << "information() << output_debug_string : simple plogwriter created";

#ifdef PARALLELIZATION_PTHREAD

#if defined(__APPLE__)

      m_bJoinable = true;

#endif

#endif

      //#ifdef WINDOWS_DESKTOP
      //
      //      //{
      //
      //      //   auto papp = ::app_factory::new_app();
      //
      //      //papplication->m_argc = __argc;
      //
      //      //papplication->m_argv = __argv;
      //
      //      //papplication->m_wargv = __wargv;
      //
      //      //papplication->m_envp = *__p__environ();
      //
      //      //papplication->m_wenvp = *__p__wenviron();
      //
      //      //papplication->m_hinstanceThis = hinstanceThis;
      //
      //      //papplication->m_hinstancePrev = hinstancePrev;
      //
      //      //papplication->m_nCmdShow = nCmdShow;
      //
      //      //papplication->is_console() = false;
      //
      //      //::i32 iExitCode = papplication->main_loop();
      //
      //      //return iExitCode;
      //
      //#elif !defined(UNIVERSAL_WINDOWS)
      //
      //      //papplication->set_args(g_argc, g_argv, g_envp);
      //
      //#endif
      //
      //m_ewindowing = e_windowing_none;

      //m_plogger->m_etracelevelMinimum = e_trace_level_warning;

      //m_strAppId = papplication->m_strAppId;


      //information() << "initialize_system trace_category_static_init";

      trace_category_static_init(this);


      //____creatable_from_base(simple_log, logger);

      //____creatable(task);

      //m_bPostedInitialRequest = false;

      //m_bOnInitializeWindowObject = false;

      //m_pcleanuptask = allocateø  ::parallelization::cleanup_task();

      //m_pcleanuptask->begin();
      //factory()->add_factory_item<::acme::idpool>();

      //m_pacme = nullptr;
      //m_pdirectorysystem = nullptr;
      //m_ppathsystem = nullptr;

      defer_construct_newø(m_pprototype);

      RUN_SELF_TEST(main);

      //::plane_system::on_initialize_particle();

   }


   void system::application_main(::platform::application* papplication)
   {

      STARTUP_DELAY_TRACE_SCOPE("system::application_main");

      if (!papplication->m_bUserApplication)
      {

         m_bMessageThread = false;

         papplication->m_bMessageThread = false;

      }

      {
         STARTUP_DELAY_TRACE_SCOPE("system::application_main: initialize application");
         papplication->initialize_application();
      }


      m_pdynamiclibrary->initialize(papplication);


      {
         STARTUP_DELAY_TRACE_SCOPE("system::application_main: create OS node");
         create_os_node(papplication);
      }

      if (!m_bConsole)
      {

         STARTUP_DELAY_TRACE_SCOPE("system::application_main: select operating ambient");
         do_operating_ambient_factory();

      }


      {
         STARTUP_DELAY_TRACE_SCOPE("system::application_main: system construct");
         system_construct(papplication);
      }


      {
         STARTUP_DELAY_TRACE_SCOPE("system::application_main: initialize layer");
         initialize_layer();
      }


      {
         STARTUP_DELAY_TRACE_SCOPE("system::application_main: initialize application context");
         papplication->initialize(papplication);
      }

      // system.branch_synchronously();

      // here system starts

      node()->node_main();


   }


   void system::initialize_layer()
   {

      //information() << "initialize_system factory()->initialize";

      factory()->initialize(this);

      //      //#ifdef LINUX
      //      //
      //      //      m_elinuxdistribution = e_linux_distribution_unknown;
      //      //
      //      //#endif
      //
      //      //m_edesktop = ::user::e_operating_ambient_none;
      //
      //      information() << "initialize_system os_construct";
      //
      //      os_construct();
      //
      //      //system() = this;
      //
      //      //      if (g_psystem == nullptr)
      //      //      {
      //      //
      //      //         g_psystem = this;
      //      //
      //      //      }


      //information() << "initialize_system create nano";

      //constructø(m_pnano);

      //m_psystemimpl = ___new system_impl();

      //set_os_data(LAYERED_ACME, this);

      //information() << "acme initialize_system end";

   }


   void system::init_task()
   {


      __check_refdbg

         task::init_task();

      __check_refdbg

         //call_init_system();

      /*auto estatus =*/
         init_system();

      if (m_pdirectorysystem && !m_bDirectorySystemInitialized)
      {

         m_pdirectorysystem->init_system();
         m_bDirectorySystemInitialized = true;

      }

      //if (!estatus)
      //{

      //   return estatus;

      //}

      //return estatus;

      m_bReadyToAttendRequests = true;

   }


   void system::on_branch_system_from_main_thread_startup(::task_handler* ptaskhandler)
   {

      information() << "platform::system::on_branch_system_from_main_thread_startup START";

      m_itask = nullptr;

      m_htask = nullptr;

      branch_synchronously({ .m_ptaskhandler = ptaskhandler });

      // To pair freebsd.h/main platform_create_system ___new system
      // This should be safe here in this node_gtk::node
      // because just above system() has begin_synch()
      // so the running thread is holding references to the system() thread.
      //release();

      information() << "platform::system::on_branch_system_from_main_thread_startup END";

   }


   void system::main()
   {

      if (this->is_console())
      {

         process_init();

         task_run(0_s);

         application()->main();

      }
      else
      {

         ::task::main();

      }

      on_system_end();

   }


   //   ::platform::node * system::node()
   //   {
   //
   //      return m_pnode;
   //
   //   }


   ::url::url_context* system::url()
   {

      return m_purlcontext;

   }


   class ::mathematics::mathematics* system::mathematics()
   {

      if (!m_pmathematics)
      {

         _synchronous_lock synchronouslock(this->synchronization());

         if (!m_pmathematics)
         {

            defer_construct_newø(m_pmathematics);

         }

      }

      return m_pmathematics;

   }


   class ::image::imaging* system::imaging()
   {

      throw ::interface_only("imaging requires aura layer or upper layer");

      return nullptr;

   }


   ::crypto::crypto* system::crypto()
   {

      if (!m_pcrypto)
      {

         initialize_crypto();

      }

      return m_pcrypto;

   }


   ::platform::system_factory* system::system_factory()
   {

      if (!m_psystemfactory)
      {

         construct_newø(m_psystemfactory);

      }

      return m_psystemfactory;

   }


   ::xml::xml* system::_xml()
   {

      return nullptr;

   }


   void system::create_os_node(::platform::application* papplication)
   {

      if (m_pnode)
      {

         return;

      }

      // Bootstrap the node and base services from the operating-system factory.
      auto pfactory = node_factory();

      if (!pfactory)
      {

         fatal() << "node_factory has failed";
         throw ::exception(error_resource);

      }

#if !defined(WINDOWS)

      constructø(m_pexceptiontranslator, pfactory);
      m_pexceptiontranslator->attach();

#endif

      papplication->constructø(m_pnode, pfactory);

      ensure_file_system_components();

   }


   void system::speak(const ::scoped_string& scopedstr, const ::scoped_string& scopedstrLang, enum_gender egender)
   {

      nano()->speech()->speak(scopedstr, scopedstrLang, egender);

   }


   ::factory::factory* system::node_factory()
   {

      auto& pfactory = factory("acme", OPERATING_SYSTEM_NAME);

      if (!pfactory)
      {

         return pfactory;

      }

      pfactory->merge_to_global_factory();

      return pfactory;

   }


   void system::process_init()
   {

      STARTUP_DELAY_TRACE_SCOPE("system::process_init");

      {

         STARTUP_DELAY_TRACE_SCOPE("system::process_init: construct core system objects");

      construct_newø(m_pmanualresethappeningPlatformSystemFinished);

      application()->initialize_application_flags();

      factory()->add_factory_item<::request>();

      ensure_file_system_components();

      m_pmutexHttpText = create_newø<::parallelization::mutex>();

      m_pmutexWindowing = create_newø<::parallelization::mutex>();

#if REFERENCING_DEBUGGING

      ::refdbg_top_track toptrack(this);

#endif

      construct_newø(m_purlcontext);

      //::acme::idpool::init(this);

      construct_newø(m_pdatetime);

      m_pnode->m_htaskSystem = m_htask;

      // Directory accessors calculate filesystem paths as they are needed.

      m_timeStart.Now();

      m_timeAfterApplicationFirstRequest = m_timeStart;

      }

#if !defined(APPLE_IOS)

      {

         STARTUP_DELAY_TRACE_SCOPE("system::process_init: capture startup diagnostics");

      auto pid = node()->current_process_identifier();

      string strPid = ::as_string(pid);

      //auto psystem = system();

      auto pdatetime = datetime();

      string strLogTime = pdatetime->date_time_text_for_file_with_no_spaces();
      const string strTraceTimestamp = strLogTime;

      strLogTime.replace_with("/", "-");

      strLogTime.replace_with("/", "_");

#if defined(WINDOWS)
      if (ca2_standard_trace_file_enabled())
      {
         auto pathTrace = directory_system()->home() / "application" / application()->m_strAppId
            / (strTraceTimestamp + "-pid" + strPid + "-trace-log.txt");
         directory_system()->create(pathTrace.folder());
         file_system()->ensure_exists(pathTrace);
         ca2_set_standard_trace_path(wstring(pathTrace));
      }
#endif

      {

         string strExecutable = this->get_executable();

         string_array straArguments;

         for (::i32 i = 0; i < this->get_argument_count1(); i++)
         {

            string strArgument = this->get_argument1(i);

            straArguments.add(strArgument);

         }

         string strCmd = strExecutable + " " + straArguments.implode("\n");

         string strAppId = application()->m_strAppId;

         string strCmdLineDumpFileName = strAppId / (strLogTime + "-pid" + strPid + "-command_line.txt");

         ::file::path pathCmdLineDumpFile = directory_system()->home() / "application" / strCmdLineDumpFileName;

         file_system()->put_contents(pathCmdLineDumpFile, strCmd);

      }

      {

         string_array straEnv;
#ifdef WINDOWS_DESKTOP
         if (this->m_wenvp)
         {

            ::i32 iIndex = 0;

            for (auto wenv = this->m_wenvp; *wenv != 0; wenv++, iIndex++)
            {

               auto thisEnv = *wenv;

               ::i32 iLen = (::i32)wcslen(thisEnv);

               /*if (iLen >= 42)
               {
                  output_debug_string("aaa");
               }
               else*/
               if (!wcsncmp(thisEnv, L"Path=", 5))
               {

                  //output_debug_line("Environment Variables : Found PATH");

               }
               else if (!wcsncmp(thisEnv, L"VsPer", 5))
               {

                  //output_debug_line("Environment Variables : Found VSPER*");

               }

               straEnv.add(thisEnv);

            }

         }
         else
#endif
            if (this->m_envp)
            {

               for (auto env = this->m_envp; *env != 0; env++)
               {

                  auto thisEnv = *env;

                  straEnv.add(thisEnv);

               }

            }

         string strEnv = straEnv.implode("\n");

         string strAppId = application()->m_strAppId;

         string strEnvDumpFileName = strAppId / strLogTime + "-pid" + strPid + "-environment_variables.txt";

         ::file::path pathEnvDumpFile = directory_system()->home() / "application" / strEnvDumpFileName;

         file_system()->put_contents(pathEnvDumpFile, strEnv);

      }

      {

         STARTUP_DELAY_TRACE_SCOPE("system::process_init: report_system_instance");

         report_system_instance();

      }

#endif

      }

   }


   //   void system::start()
   //   {
   //
   ////      auto estatus = create_os_node();
   ////
   ////      if (!estatus)
   ////      {
   ////
   ////         //return estatus;
   ////
   ////         estatus = ::success_none;
   ////
   ////      }
   //
   //      estatus = os_application_system_run();
   //
   //      if (!estatus)
   //      {
   //
   //         return estatus;
   //
   //      }
   //
   //      return estatus;
   //
   //   }


   ::task* system::get_task(const ::task_index& taskindex)
   {

      //critical_section_lock criticalsectionlock(&m_criticalsectionTask);

      auto pthreadstorage = thread_storage(taskindex);

      return pthreadstorage->m_ptask;

   }


   //itask system::get_task_id(const ::task* ptask)
   //{

   //   critical_section_lock criticalsectionlock(&m_criticalsectionTask);

   //   itask itask;

   //   if (!m_taskidmap.lookup((::task* const)ptask, itask))
   //   {

   //      return 0;

   //   }

   //   return itask;

   //}


   void system::set_task(::task* ptask)
   {

      critical_section_lock criticalsectionlock(&m_criticalsectionThreadStorage);

      __refdbg_add_referer_for(ptask);

      auto& threadstorage = m_mapThreadStorage[ptask->m_taskindex];

      threadstorage.m_ptask = ptask;

      threadstorage.m_taskindex = ptask->m_taskindex;

      threadstorage.m_htask = ptask->m_htask;

      threadstorage.m_itask = ptask->m_itask;


      //if (pthreadstorage->m_ptask)
      //{

      //   throw ::exception(error_wrong_state);

      //}

      //pthreadstorage->m_ptask = ptask;

      ////m_taskmap[itask] = ptask;

      ////m_taskidmap[ptask] = itask;

   }


   void system::unset_task(::task* ptask)
   {

      critical_section_lock criticalsectionlock(&m_criticalsectionThreadStorage);

      auto ppairThreadStorage = m_mapThreadStorage.find(ptask->m_taskindex);

      if (ppairThreadStorage.is_null())
      {

         return;

      }

      if (!ppairThreadStorage->m_element2.m_ptask)
      {

         throw ::exception(error_wrong_state);

      }

      if (ppairThreadStorage->m_element2.m_ptask != ptask)
      {

         throw ::exception(error_wrong_state);

      }

      m_mapThreadStorage.erase(ppairThreadStorage);

   }


   bool system::is_task_set(const ::task_index& taskindex)
   {

      critical_section_lock criticalsectionlock(&m_criticalsectionThreadStorage);

      auto pthreadstorage = _thread_storage_unlocked(taskindex);

      return pthreadstorage && ::is_set(pthreadstorage->m_ptask);

   }


   //bool system::is_active(::task* ptask)
   //{

   //   if (::is_null(ptask))
   //   {

   //      return false;

   //   }

   //   return is_task_on(ptask->m_itask);

   //}


   //void system::set_task_on(itask atom)
   //{

   //   critical_section_lock criticalsectionlock(&m_criticalsectionTaskOn);

   //   m_mapTaskOn.set_at(atom, atom);

   //}


   //void system::set_task_off(itask atom)
   //{

   //   critical_section_lock criticalsectionlock(&m_criticalsectionTaskOn);

   //   m_mapTaskOn.erase_item(atom);

   //}


   void system::term()
   {

      SHUTDOWN_DELAY_TRACE_SCOPE("system::term");


      for (auto & pSingleton : m_mapSingletons.payloads())
      {

         try
         {

            pSingleton.defer_destroy_and_release();

         }
         catch (...)
         {


         }

      }

      //  auto pacmewindowing = m_pacmewindowing;
      //
      //  if (pacmewindowing)
      //  {
      //
      //     m_pmanualresethappeningReadyToExit = allocateø  manual_reset_happening();
      //     m_pmanualresethappeningMainLoopEnd = allocateø  manual_reset_happening();
      //
      //     auto pReadyToExit = m_pmanualresethappeningReadyToExit;
      //     auto pMainLoopEnd = m_pmanualresethappeningMainLoopEnd;
      //
      //     if (!m_procedureTaskEnded)
      //     {
      //
      //        m_procedureTaskEnded = [pReadyToExit]()
      //        {
      //
      //           pReadyToExit->set_happening();
      //
      //        };
      //
      //        m_pacmewindowing->windowing_post_quit();
      //
      //        pMainLoopEnd->_wait(2.5_min);
      //
      //     }
      //
      //  }
      //
      // m_pacmewindowing.release();

      m_pmapRegularExpressionContext.release();

      m_pfactoryFolder.release();

      m_pdirectorysystem.release();
      m_pfilesystem.release();
      m_ppathsystem.release();

      m_purlcontext.release();

      m_pdatetime.release();

      //::acme::idpool::term();

      //m_pnode->user_post_quit();
      m_pmicrouser.defer_destroy_and_release();
      m_pnode.release();

      //try
      //{

      //   ::acme::acme::g_pacme->factory_close();

      //}
      //catch (...)
      //{

      //}

      //m_mapFactory.clear();

      //m_mapComponentFactory.clear();
      //m_ptaskmessagequeue.defer_destroy();

      destroy_task_message_queue();

      //destroy();


      //m_mapLibrary4.clear();



   }


   void system::on_system_termination()
   {

      try
      {

         term2();

      }
      catch (...)
      {

      }

      try
      {

         term1();

      }
      catch (...)
      {

      }

      try
      {

         term();

      }
      catch (...)
      {

      }

      try
      {

         process_term();

      }
      catch (...)
      {

      }

   }


   void system::erase_from_any_hook(::matter* pmatter)
   {


   }


   string system::os_get_user_theme()
   {

      return m_strOsUserTheme;

   }


   ::particle* system::ui_destroyed_synchronization()
   {
      return m_pmutexUiDestroyed;
   }


   text::table* system::texttable()
   {
      return m_ptexttable;

   }


   ::internet::internet* system::internet()
   {

      return m_pinternet;

   }


   datetime::datetime* system::datetime()
   {

      return m_pdatetime;

   }


   path_system* system::path_system() const
   {

      const_cast<system*>(this)->ensure_file_system_components();

      return m_ppathsystem;

   }


   geometry::geometry* system::geometry()
   {

      return m_pgeometry;

   }


   ::file::watcher* system::file_watcher() const
   {

      return m_pfilewatcher;

   }


   void system::ensure_file_system_components()
   {

      ::critical_section_lock lock(&m_mutexFileSystemComponents);

      if (m_bFileSystemComponentsInitialized || m_bFileSystemComponentsInitializing)
      {

         return;

      }

      try
      {

         if (!m_pdirectorysystem)
         {

            øraw_construct(m_pdirectorysystem);

         }

         if (!m_pfilesystem)
         {

            øraw_construct(m_pfilesystem);

         }

         if (!m_ppathsystem)
         {

            øraw_construct(m_ppathsystem);

         }

         m_pdirectorysystem->m_pfilesystem = m_pfilesystem;
         m_pdirectorysystem->m_ppathsystem = m_ppathsystem;
         m_pfilesystem->m_pdirectorysystem = m_pdirectorysystem;
         m_pfilesystem->m_ppathsystem = m_ppathsystem;
         m_ppathsystem->m_pdirectorysystem = m_pdirectorysystem;
         m_ppathsystem->m_pfilesystem = m_pfilesystem;

         m_bFileSystemComponentsInitializing = true;

         {

            STARTUP_DELAY_TRACE_SCOPE("system::ensure_file_system_components: initialize members");

            m_pfilesystem->initialize(this);
            m_ppathsystem->initialize(this);
            m_pdirectorysystem->initialize(this);

         }

         {

            STARTUP_DELAY_TRACE_SCOPE("system::ensure_file_system_components: init_system members");

            m_pfilesystem->init_system();
            m_pdirectorysystem->init_system();
            m_bDirectorySystemInitialized = true;

         }

         m_bFileSystemComponentsInitialized = true;

         m_bFileSystemComponentsInitializing = false;

      }
      catch (...)
      {

         m_pdirectorysystem.release();
         m_pfilesystem.release();
         m_ppathsystem.release();
         m_bDirectorySystemInitialized = false;
         m_bFileSystemComponentsInitialized = false;
         m_bFileSystemComponentsInitializing = false;

         throw;

      }

   }


   file_system* system::file_system() const
   {

      const_cast<system*>(this)->ensure_file_system_components();

      return m_pfilesystem;

   }


   directory_system* system::directory_system() const
   {

      const_cast<system*>(this)->ensure_file_system_components();

      return m_pdirectorysystem;

   }


   xml::xml* system::xml()
   {

      if (!m_pxml)
      {

         initialize_xml();

      }

      return m_pxml;

   }


   base64* system::base64()
   {

      return m_pbase64;

   }


   prototype::prototype* system::prototype()
   {

      return m_pprototype;

   }


   networking::networking* system::networking()
   {

      return m_pnetworking;

   }


   ::platform::node* system::node()
   {

      return m_pnode;

   }


   ::platform::remoting * system::remoting()
   {

      return m_premoting;

   }


   class ::time* system::file_listing_cache_time()
   {

      return &m_timeFileListingCache;

   }


   ::string system::http_text(const ::scoped_string& scopedstrPath, const ::scoped_string& scopedstrKey, const scoped_string& strLocale, const ::scoped_string& strSchema)
   {

      if (!m_papplicationMain->m_bFetchFromNetnode)
      {

         return {};

      }

      ::string str;

      if (m_mapText[scopedstrPath].find(scopedstrKey, str))
      {

         return str;

      }

      ::property_set set;

      set["raw_http"] = true;

      http()->get(str, "https://ca2.site/text?path=" + scopedstrPath + "&key=" + scopedstrKey, set);

      m_mapText[scopedstrPath].set_at(scopedstrKey, str);

      return str;

   }


   void system::process_machine_event_data(machine_event_data* pdata)
   {

   }




   particle* system::matter_mutex()
   {

      return m_pmutexMatter;

   }


   ::u32 system::crc32(::u32 uCrc, const ::block& block)
   {

      _synchronous_lock synchronouslock(this->synchronization());

      if (!m_pcompressZlibCrc32)
      {

         m_pcompressZlibCrc32 = new_zlib_compress();

      }

      auto pcompress = m_pcompressZlibCrc32;

      if (!pcompress)
      {

         throw "Couldn't create compress_zlib::compress instance.";

      }

      return pcompress->crc32(uCrc, block);

   }


void system::open_internet_link_in_browser(const ::scoped_string & scopedstrUrl, const ::scoped_string & scopedstrBrowser, const ::scoped_string & scopedstrProfile, const ::scoped_string & scopedstrTarget)
   {

      throw ::interface_only();

   }


void system::open_internet_link(const ::scoped_string & scopedstrUrl, const ::scoped_string & scopedstrProfile, const ::scoped_string & scopedstrTarget)
   {

      throw ::interface_only();
      //open_profile_link(strUrl, strProfile, strTarget);

   }


   // void system::open_url(string strUrl, string strProfile, string strTarget)
   // {
   //
   //    throw ::exception(::error_interface_only);
   //
   // }


   bool system::_handle_uri(const ::block& block)
   {

      if (::handler::handler::_handle_uri(block))
      {

         return true;

      }

      return false;

   }


   //void system::__tracea(enum_trace_level elevel, const ::scoped_string & scopedstrFunction, const ::scoped_string & scopedstrFile, ::i32 iLine, const ::scoped_string & scopedstr) const
   //{

   //   if (!m_ptracelog)
   //   {

   //      ::information(psz);

   //      return;

   //   }

   //   m_ptracelog->__tracea(elevel, pszFunction, pszFile, iLine, psz);

   //}


   //   void system::main_user_async(const ::procedure & procedure, ::enum_priority epriority)
   //   {
   //
   //      throw ::interface_only();
   //
   //   }
   //
   //
   //   void system::main_user_sync(const ::procedure & procedure, const class time & time, enum_priority epriority)
   //   {
   //
   //      auto proutine = ___sync_routine(routine);
   //
   //      main_user_async(proutine, epriority);
   //
   //      auto waitresult = proutine->wait(time);
   //
   //      if (!waitresult.succeeded())
   //      {
   //
   //         return ::error_timeout;
   //
   //      }
   //
   //      return proutine->m_estatus;
   //
   //   }


   //void system::init_task()
   //{

   //   __check_refdbg

   //   task::init_task();

   //   __check_refdbg

   //   call_init_system();

   //}


   void system::term_task()
   {

      SHUTDOWN_DELAY_TRACE_SCOPE("system::term_task");

      if (m_pacmewindowing)
      {

         // Native event loops do not observe the task's finishing flag.
         m_pacmewindowing->windowing_post_quit();

         m_pacmewindowing->set_finish();

         m_pacmewindowing->kick_idle();

      }

      task::term_task();

   }


   string system::__get_text(const ::scoped_string & scopedstr)
   {

      return scopedstr;

   }


   //pointer< ::extended::sequence < ::conversation > > system::message_box(::user::interaction * puserinteraction, const ::scoped_string & scopedstrText, const ::scoped_string & scopedstrTitle, const ::e_message_box & emessagebox)
   //{

   //   auto psequence = allocateø  ::sequence < ::conversation > ();

   //   psequence->set_status(error_interface_only);

   //   //return presult;

   //   //auto pprocess = allocateø  status < enum_dialog_result > ();

   //   //pprocess->set_result(message_box_for_console(pszText, pszTitle, emessagebox));

   //   return psequence;

   //}


   //void system::on_initialize_window_object()
   //{

   //   if (m_bOnInitializeWindowObject)
   //   {

   //      return ::success_none;

   //   }

   //   m_bOnInitializeWindowObject = true;

   //   auto estatus = _on_initialize_window_object();

   //   if (!estatus)
   //   {

   //      return estatus;

   //   }

   //   return estatus;

   //}


   //CLASS_DECL_ACME class system * system()
   //{
   //
   //   return ::g_psystem;
   //
   //}
   //


   task_group* system::task_group(enum enum_priority)
   {

      return nullptr;

   }


   task_tool* system::task_tool(::enum_task_tool etool)
   {

      return nullptr;

   }


   void system::show_operating_system_information_box(::user::activation_token * puseractivationtoken)
   {


   }


   void system::inline_init()
   {

      init_system();

   }


   //void system::call_init_system()
   //{

   //   try
   //   {

   //      init_system();

   //   }
   //   catch (::exception& exception)
   //   {

   //      //auto pmessageboxpayload = __initialize_new ::message_box_payload(exception.m_strMessage, m_strAppId, e_message_box_ok, exception.m_strDetails);

   //      //send(pmessageboxpayload);

   //      string strMoreDetails;

   //      strMoreDetails = "caught at system::call_init_system";

   //      m_pnode->report_exception_to_user(this, exception, strMoreDetails);

   //      m_estatus = exception.m_estatus;

   //   }

   //}


   void system::init_system()
   {

      //__check_refdbg

      //set_current_handles();

      //__check_refdbg

      //::platform::application * pappStartup = ::platform::application::g_p;

      //if (::is_null(pappStartup))
      //{

      //   pappStartup = new_app(m_strAppId);

      //}

      //if (!pappStartup)
      //{

      //   return -1;

      //}

      //application() = pappStartup;

      m_papplicationMain->initialize(this);

      m_papplicationMain->property_set().merge(property_set());

      //*((::APPLICATION_FLAGS *)this) = *application();

      process_init();

      init1();

      init2();

      //   auto & pfactory = node_factory();
      //
      //   if (!pfactory)
      //   {
      //
      //      //fatal() <<"node_factory has failed (status=" << (const void &) pfactory << ")";
      //
      //      throw ::exception(error_resource);
      //
      //   }
      //
      //   //auto estatus = create_os_node();
      //   create_os_node();

      //if (!estatus)
      //{

      //   fatal() <<"create_os_node has failed " << estatus;

      //   return estatus;

      //}

      //estatus = process_init();

      //if (!estatus)
      //{

      //   return estatus;

      //}

      //return success;

   }



   ::nano::nano* system::nano()
   {

      if (!m_pnano)
      {

         //initialize_nano_window(factory());

         construct_newø(m_pnano);

      }

      return m_pnano;

   }


   ::component* system::component(const ::scoped_string& scopedstrComponent)
   {

      _synchronous_lock synchronouslock(this->ui_destroyed_synchronization());

      auto& pcomponent = m_mapComponent[scopedstrComponent];

      if (pcomponent.is_null())
      {

         auto strComponentPath = component_path(scopedstrComponent);

         if (strComponentPath.is_empty())
         {

            throw ::exception(error_failed, "Feature Component doesn't have a feature component path");

         }

         constructø(pcomponent);

         pcomponent->m_strComponent = scopedstrComponent;

         pcomponent->m_strComponentPath = strComponentPath;

      }

      return pcomponent;

   }


   ::string system::component_path(const ::scoped_string& scopedstrComponent)
   {

      return {};

   }


   void system::defer_innate_ui()
   {

      if (!m_pinnateui)
      {

         if (auto pnode = node())
         {

            try
            {

               pnode->defer_innate_ui();

            }
            catch (...)
            {

            }

         }

         if (!factory()->has_factory_item<::innate_ui::innate_ui>())
         {

            auto strToolkit = get_innate_ui_toolkit_id();

            if (strToolkit.has_character())
            {

               try
               {

                  auto pfactory = factory("innate_ui", strToolkit);

                  if (pfactory)
                  {

                     pfactory->merge_to_global_factory();

                  }

               }
               catch (...)
               {

               }

            }

         }

         if (!factory()->has_factory_item<::innate_ui::innate_ui>())
         {

            auto pfactory = factory("innate_ui", "micro");

            if (pfactory)
            {

               pfactory->merge_to_global_factory();

            }

         }

         constructø(m_pinnateui);

      }

   }


   ::innate_ui::innate_ui* system::innate_ui()
   {

      defer_innate_ui();

      return m_pinnateui;

   }


   void system::defer_audio()
   {

      throw ::interface_only();

   }


   //::nano::nano * system::nano()
   //{
   //
   //   if (!m_pnanohttp)
   //   {
   //
   //      initialize_nano_http(factory());
   //
   //      constructø(m_pnanohttp);
   //
   //   }
   //
   //   return m_pnanohttp;
   //
   //}


   //   ::nano::http * system::nano_http()
   //   {
   //
   //      if (!m_pnanohttp)
   //      {
   //
   //         initialize_nano_http(factory());
   //
   //         constructø(m_pnanohttp);
   //
   //      }
   //
   //      return m_pnanohttp;
   //
   //   }
   //
   //
   bool system::has_audio()
   {

      return false;

   }


   void system::init1()
   {

      //initialize_context_1();

   }


   void system::init2()
   {

      //initialize_matter();

      if (application()->m_bSession)
      {

         //return ::success;
         create_session();

      }

      //::string strRoot = "ca2.site";

      //::file::path pathGooglePayload = "C:\\sensitive\\sensitive\\api\\google\\account\\" + strRoot + ".network_payload";

      //auto payloadGoogle = file()->as_network_payload(pathGooglePayload);

      //::string strClientId = payloadGoogle["web"]["client_id"];

      //auto straRedirectUri = payloadGoogle["web"]["redirect_uris"].as_string_array();

      //auto iFind = straRedirectUri.find_first_begins("https://" + strRoot + "/");

      //if (iFind < 0)
      //{

      //   throw ::exception(error_failed);

      //}

      if (application()->m_bSession)
      {

         session()->branch_synchronously();

      }


   }


   //void system::set_current_handles()
   //{


   //}


   //::pointer<::acme::library> system::library(const ::scoped_string & scopedstrComponent, const ::scoped_string & scopedstrImplementationParam)
   //{

   //   string strImplementation(strImplementationParam);

   //   strImplementation.case_insensitive_begins_eat(strComponent + "_");

   //   string strLibrary;

   //   strLibrary = strComponent + "_" + strImplementation;

   //   auto& plibrary = library(strLibrary);

   //   if (!plibrary)
   //   {

   //      return plibrary;

   //   }

   //   return plibrary;

   //}


   //::pointer<::acme::library>& system::library(const ::scoped_string & scopedstrComponent, const ::scoped_string & scopedstrImplementation)
   //{

   //   // Ex. "draw2d" (Component) and implementation: either "draw2dcairo", "cairo", "draw2d_cairo"

   //   if (strComponent.is_empty() || strImplementation.is_empty())
   //   {

   //      throw error_bad_argument;

   //   }

   //   auto psystem = system();

   //   _synchronous_lock synchronouslock(&psystem->m_pmutexLibrary2);

   //   auto & plibrary = psystem->m_mapLibrarySquare[strComponent][strImplementation];

   //   if (plibrary.is_initialized())
   //   {

   //      return plibrary;

   //   }

   //   string strLibrary;

   //   strLibrary = strComponent + "_" + strImplementation;

   //   _load_library(plibrary, strLibrary);

   //   return plibrary;

   //}


   //::pointer<::acme::library>system::open_containerized_component_library(const ::scoped_string & scopedstrComponent, const ::scoped_string & scopedstrImplementation)
   //{

   //   // Ex. "draw2d" (Component) and implementation: either "draw2dcairo", "cairo", "draw2d_cairo"

   //   string strComponent(pszComponent);

   //   string strImplementation(pszImplementation);

   //   strComponent.trim();

   //   strImplementation.trim();

   //   string strLibrary;

   //   if (strImplementation.is_empty())
   //   {

   //      return nullptr;

   //   }

   //   strImplementation.case_insensitive_begins_eat(strComponent + "_");

   //   strImplementation.case_insensitive_begins_eat(strComponent);

   //   auto psystem = system();

   //   _synchronous_lock synchronouslock(&psystem->m_pmutexContainerizedLibrary);

   //   ::pointer<::acme::library>plibrary = psystem->m_mapContainerizedLibrary[strComponent][strImplementation];

   //   if (plibrary && plibrary->is_opened())
   //   {

   //      return plibrary;

   //   }

   //   strLibrary = strComponent + "_" + strImplementation;

   //#ifdef CUBE

   //   auto plibraryfactory = ::system_setup::get_first(::system_setup::flag_library, strLibrary);

   //   if (!plibraryfactory)
   //   {

   //      return nullptr;

   //   }

   //   plibrary = plibraryfactory->create_library();

   //#else

   //   if (!plibrary)
   //   {

   //      plibrary = allocateø  ::acme::library();

   //      plibrary->initialize_matter(this);

   //   }

   //   if (!plibrary->open(strLibrary))
   //   {

   //      return nullptr;

   //   }

   //   if (!plibrary->is_opened())
   //   {

   //      return nullptr;

   //   }

   //#endif

   //   return plibrary;

   //}


   class ::time system::get_update_poll_time(const ::atom& atom)
   {

      return 0_s;

   }


   ::acme::library* system::on_get_library(const ::scoped_string & scopedstrLibrary)
   {

      return nullptr;

   }


   //   ::extended::transport < ::factory::factory > system::([a-z0-9_]+)_factory(const ::scoped_string & scopedstrComponent, const ::scoped_string & scopedstrImplementation)
   //   {
   //
   //      auto& pfactory = m_mapFactoryMap[strComponent][strImplementation];
   //
   //      string strComponent(pszComponent);
   //
   //      string strImplementation(pszImplementation);
   //
   //      strImplementation.case_insensitive_begins_eat(strComponent + "_");
   //
   //      strImplementation.case_insensitive_begins_eat(strComponent);
   //
   //   //#ifdef CUBE
   //
   //      //auto pfnFactoryExchange = m_mapFactoryExchange[strComponent][strImplementation];
   //
   //      //if (::is_null(pfnFactoryExchange))
   //      //{
   //
   //      //   return ::error_failed;
   //
   //      //}
   //
   //#ifdef CUBE
   //
   //      _synchronous_lock synchronouslock(m_pmutexContainerizedLibrary);
   //
   //      auto & plibrary = m_mapContainerizedLibrary[strComponent][strImplementation];
   //
   //      if (plibrary && plibrary->is_opened())
   //      {
   //
   //         return plibrary;
   //
   //      }
   //
   //      string strLibrary = strComponent + "_" + strImplementation;
   //
   //      auto pfnFactoryExchange = ::system_setup::get_factory_item_exchange(strLibrary);
   //
   //      //if (::is_null(pfnFactoryExchange))
   //      if (::is_null(pfnFactoryExchange))
   //      {
   //
   //         return ::error_failed;
   //
   //      }
   //
   //      plibrary = allocateø  ::acme::library();
   //
   //      plibrary->initialize_matter(this);
   //
   //      construct_newø(plibrary->m_pfactory);
   //
   //      plibrary->m_pfactory->initialize_matter(this);
   //
   //      pfnFactoryExchange(plibrary->m_pfactory);
   //
   //      return plibrary;
   //
   //   #else
   //
   //      auto plibrary = open_containerized_component_library(pszComponent, pszImplementation);
   //
   //      if (!plibrary)
   //      {
   //
   //         return ::error_failed;
   //
   //      }
   //
   //      string strFunctionName = strComponent + "_" + strImplementation + "_factory";
   //
   //      PFN_factory ([a-z0-9_]+)_factory = plibrary->get < PFN_factory >(strFunctionName);
   //
   //      if (([a-z0-9_]+)_factory == nullptr)
   //      {
   //
   //         ([a-z0-9_]+)_factory = plibrary->get < PFN_factory >(strComponent + "_factory");
   //
   //         if (([a-z0-9_]+)_factory == nullptr)
   //         {
   //
   //            ([a-z0-9_]+)_factory = plibrary->get < PFN_factory >("factory_exchange");
   //
   //            if (([a-z0-9_]+)_factory == nullptr)
   //            {
   //
   //               return ::error_failed;
   //
   //            }
   //
   //         }
   //
   //      }
   //
   //      construct_newø(pfactory);
   //
   //      plibrary->m_pfactory->initialize_matter(this);
   //
   //      ([a-z0-9_]+)_factory(plibrary->m_pfactory);
   //
   //      return plibrary;
   //
   //#endif
   //
   //   }


   void system::check_exit()
   {


   }


   ::regular_expression_pointer system::create_regular_expression(const ::scoped_string & scopedstrStyle, const ::scoped_string & scopedstr)
   {

      auto pcontext = get_regular_expression_context(scopedstrStyle);

      if (!pcontext)
      {

         return nullptr;

      }

      auto pregularexpression = pcontext->compile(scopedstr);

      if (!pregularexpression)
      {

         return nullptr;

      }

      return pregularexpression;

   }


   ::pointer<::regular_expression::context> system::get_regular_expression_context(const ::scoped_string & scopedstrStyle)
   {

      _synchronous_lock synchronouslock(this->synchronization());

      defer_construct_newø(m_pmapRegularExpressionContext);

      auto& pcontext = (*m_pmapRegularExpressionContext)[scopedstrStyle];

      if (!pcontext)
      {

         auto& pfactory = factory("regular_expression", scopedstrStyle);

         if (!pfactory)
         {

            throw ::exception(error_resource);

         }

         pfactory->constructø(this, pcontext);

      }

      return pcontext;

   }


   ::regular_expression_pointer system::compile_pcre(const ::scoped_string & scopedstr)
   {

      return create_regular_expression("pcre2", scopedstr);

   }


   ::pointer<::regular_expression::context> system::get_pcre_context()
   {

      return get_regular_expression_context("pcre2");

   }


   //   ::i32 system::pcre_add_tokens(string_array& stra, const ::scoped_string & scopedstrTopic, const ::scoped_string & scopedstrRegexp, ::i32 nCount)
   //   {
   //
   //      throw_todo();
   //
   //      return -1;
   //
   //   }


   ::string system::fetch_public_internet_domain_extension_list_text()
   {

      throw interface_only();

      return {};

   }


   void system::get_public_internet_domain_extension_list(string_array_base& stra)
   {

      //::file::path pathPublicDomainExtensionList = "https://ca2.site/public_internet_domain_extension_list.txt";

      //file()->load_lines(stra, pathPublicDomainExtensionList);

      string str = fetch_public_internet_domain_extension_list_text();

      stra.add_lines(str);

      stra.erase_empty();

      //auto psz = str.c_str();

      //while (*psz != '\0')
      //{

      //   string str(*psz);

      //   auto pStart = str.find('(');

      //   if (::is_null(pStart))
      //   {

      //      stra.add(str);

      //      continue;

      //   }

      //   auto pEnd = str(pStart + 1).find(')');

      //   if (::is_null(pEnd))
      //   {

      //      string strItem = str(0, pStart);

      //      stra.add(strItem);

      //      continue;

      //   }

      //   stra.add({ pStart, pEnd - pStart - 1 });

      //}

      stra.trim();

      stra.erase_empty();

      information() << "platform::system::get_public_internet_domain_extension_list";

      for (auto& str : stra)
      {

         informationf("%s", str.c_str());

      }

      //return ::success;

   }


   void system::branch_asynchronously(const create_task_attributes_t& createtaskattributes)
   {

      ::task::branch_asynchronously(createtaskattributes);

   }


   void system::create_session(::collection::index iEdge)
   {

      if (session(iEdge))
      {

         //return ::success;
         return;

      }

      auto psession = on_create_session(iEdge);

      //if (!psession)
      //{

      //   return false;

      //}

      add_session(iEdge, psession);

      //return ::success;

   }


   ::pointer<::platform::session> system::on_create_session(::collection::index iEdge)
   {

      ::pointer<::platform::session> psession;

      //auto estatus =
      øraw_construct(psession);

      //psession->set_platform();

      if (!m_papplicationMain->m_bUserApplication)
      {

         psession->m_bMessageThread = false;

      }

      psession->initialize(this);

      psession->m_pcontext = m_pcontext;
      //psession->m_psystem = this;
      //psession->m_pnode = m_pnode;

      if (m_papplicationMain)
      {

         m_papplicationMain->m_pplatformsession = psession;

      }

      //if (!estatus)
      //{

      //   return estatus;

      //}

      psession->m_iEdge = iEdge;

      return psession;

   }


   ::platform::session* system::session(::collection::index iEdge)
   {

      auto iterator = m_sessionmap.find(iEdge);

      if (iterator.is_null())
      {

         return nullptr;

      }

      return iterator->element2();

   }


   void system::add_session(::collection::index iEdge, ::platform::session* psession)
   {

      if (!::is_set(psession))
      {

         return;

      }

      bool bWasEmpty = m_sessionmap.is_empty();

      m_sessionmap[iEdge] = psession;

      on_add_session(psession);

      if (bWasEmpty)
      {

         m_bFinalizeIfNoSession = m_bFinalizeIfNoSessionSetting;

      }

   }


   void system::on_add_session(::platform::session* pacmesession)
   {

      if (pacmesession->m_iEdge == 0)
      {

         if (m_pcontext && !m_pcontext->m_pplatformsession)
         {

            m_pcontext->m_pplatformsession = pacmesession;

         }

      }

      //pacmesession->m_psystem = this;

   }


   void system::erase_session(::collection::index iEdge)
   {

      auto psession = m_sessionmap[iEdge];

      m_sessionmap.erase(iEdge);

      if (m_sessionmap.is_empty() && m_bFinalizeIfNoSession)
      {

         set_finish();

      }

      //   if (psession)
      //   {
      //
      //      class time time;
      //
      //      time.Now();
      //
      //      while (true)
      //      {
      //
      //         if (psession->m_countReference <= 1)
      //         {
      //
      //            break;
      //
      //         }
      //
      //         preempt(100_ms);
      //
      //         if (time.elapsed() > 10_s)
      //         {
      //
      //            break;
      //
      //         }
      //
      //      }
      //
      //   }
      //
   }


   void system::set_finish()
   {

      ::task::set_finish();

   }


   void system::on_request(::request* prequest)
   {

      auto psession = session();

      if (psession == nullptr)
      {

         return;

      }

      information() << "::apex::system::on_request session = " << ::platform::type(psession).name() << "(" << ((iptr)psession) <<
         ")";

      psession->post_request(prequest);

   }


   void system::process_exit_status(::particle* pparticle, const ::e_status& estatus)
   {

      if (estatus == error_exit_system)
      {

         pparticle->system()->set_finish();

      }

   }


   //void system::on_start_system()
   //{

   //   ////*auto estatus =*/ m_pnode->on_start_system();

   //   //if (!estatus)
   //   //{

   //   //   return estatus;

   //   //}

   //   //return estatus;

   //}


   // void system::defer_start_system()
   // {
   //
   //    auto prequest = create_newø<::request>();
   //
   //    prequest->m_ecommand = e_command_system_start;
   //
   //    ::string strAppId = m_papplication->m_strAppId;
   //
   //    prequest->m_strAppId = strAppId;
   //    // prequest->m_bPreferSync = true;
   //
   //    post_request(prequest);
   //
   // }



   //void system::post_application_start()
   //{

   //   auto prequest = create_newø<::request>();

   //   prequest->m_ecommand = e_command_application_start;

   //   ::string strAppId = m_papplication->m_strAppId;

   //   prequest->m_strAppId = strAppId;
   //   //prequest->m_bPreferSync = true;

   //   post_request(prequest);

   //}


   //void system::defer_post_initial_request()
   //{

   //   if (!m_bPostedInitialRequest)
   //   {

   //      m_bPostedInitialRequest = true;

   //      auto prequest = create_newø<::request>();

   //      post_request(prequest);


   //      auto prequest = create_newø<::request>();

   //      auto strCommandLine = this->m_strCommandLine;

   //      strCommandLine.trim();

   //      prequest->m_strAppId = application()->m_strAppId;

   //      ::string strApp;

   //      if (strCommandLine.has_character())
   //      {

   //         information() << "system::defer_post_initial_request ***strCommandLine*** : ***" << strCommandLine << "***";

   //         prequest->m_strCommandLine = strCommandLine;

   //         prequest->property_set()._008ParseCommandFork(
   //            strCommandLine,
   //            prequest->m_payloadFile,
   //            strApp);

   //      }
   //      else
   //      {

   //         strApp = this->m_args[0];

   //         ::string_array straFiles;

   //         for (::i32 iArgument = 1; iArgument < this->m_argc;)
   //         {

   //            auto iArgumentBefore = iArgument;

   //            if (node()->defer_consume_main_arguments(
   //               this->m_argc,
   //               this->m_args,
   //               iArgument)
   //               && iArgument > iArgumentBefore)
   //            {

   //               continue;

   //            }

   //            if (application()->defer_consume_main_arguments(
   //               this->m_argc,
   //               this->m_args,
   //               iArgument)
   //               && iArgument > iArgumentBefore)
   //            {

   //               continue;

   //            }

   //            ::string strArgument = this->m_args[iArgument];

   //            if (strArgument.begins("-"))
   //            {

   //               prequest->property_set()._008AddArgument(strArgument);

   //            }
   //            else
   //            {

   //               straFiles.add(strArgument);

   //            }

   //            iArgument++;

   //         }

   //         if (straFiles.has_elements())
   //         {

   //            prequest->m_ecommand = e_command_file_open;

   //            if (straFiles.size() == 1)
   //            {

   //               prequest->m_payloadFile = straFiles[0];

   //            }
   //            else
   //            {

   //               prequest->m_payloadFile.string_array_reference() = straFiles;

   //            }

   //         }

   //      }

   //      payload("command_line_arg0") = strApp;

   //      application()->property_set().merge(prequest->property_set());

   //      post_request(prequest);

   //   }

   //}


   //void system::defer_post_application_start_file_open_request()
   //{

   //   if (!m_bPostedCommandLineFileOpen)
   //   {

   //      m_bPostedCommandLineFileOpen = true;

   //      auto prequest = m_prequestApplicationStartFileOpen;

   //      //auto prequest = create_newø<::request>();

   //      //auto strCommandLine = this->command_line();

   //      //strCommandLine.trim();

   //      //prequest->m_strAppId = application()->m_strAppId;

   //      //::string strApp;

   //      //if (strCommandLine.has_character())
   //      //{

   //      //   information() << "system::defer_post_initial_request ***strCommandLine*** : ***" << strCommandLine << "***";

   //      //   prequest->m_strCommandLine = strCommandLine;

   //      //   prequest->property_set()._008ParseCommandFork(
   //      //      strCommandLine,
   //      //      prequest->m_payloadFile,
   //      //      strApp);

   //      //}
   //      //else
   //      //{

   //      //   strApp = this->m_args[0];

   //      //   ::string_array straFiles;

   //      //   for (::i32 iArgument = 1; iArgument < this->m_argc;)
   //      //   {

   //      //      auto iArgumentBefore = iArgument;

   //      //      if (node()->defer_consume_main_arguments(
   //      //         this->m_argc,
   //      //         this->m_args,
   //      //         iArgument)
   //      //         && iArgument > iArgumentBefore)
   //      //      {

   //      //         continue;

   //      //      }

   //      //      if (application()->defer_consume_main_arguments(
   //      //         this->m_argc,
   //      //         this->m_args,
   //      //         iArgument)
   //      //         && iArgument > iArgumentBefore)
   //      //      {

   //      //         continue;

   //      //      }

   //      //      ::string strArgument = this->m_args[iArgument];

   //      //      if (strArgument.begins("-"))
   //      //      {

   //      //         prequest->property_set()._008AddArgument(strArgument);

   //      //      }
   //      //      else
   //      //      {

   //      //         straFiles.add(strArgument);

   //      //      }

   //      //      iArgument++;

   //      //   }

   //      //   if (straFiles.has_elements())
   //      //   {

   //      //      if (straFiles.size() == 1)
   //      //      {

   //      //         prequest->m_payloadFile = straFiles[0];

   //      //      }
   //      //      else
   //      //      {

   //      //         prequest->m_payloadFile.string_array_reference() = straFiles;

   //      //      }

   //      //   }

   //      //}

   //      if (prequest)
   //      {

   //         if (!prequest->m_payloadFile.is_empty())
   //         {

   //            prequest->m_ecommand = e_command_file_open;

   //            //payload("command_line_arg0") = strApp;

   //            application()->property_set().merge(prequest->property_set());

   //            /// prequest->m_bPreferSync = true;

   //            post_request(prequest);
   //         }

   //      }

   //   }

   //}


   //void system::post_application_started()
   //{

   //   auto prequest = create_newø<::request>();
   //   
   //   prequest->m_ecommand = e_command_application_started;
   //   prequest->m_strAppId = m_papplication->m_strAppId;
   //   //prequest->m_bPreferSync = true;

   //   post_request(prequest);

   //}


   void system::canonical_system_main()
   {

      process_init();

      if (this->is_console())
      {

         application()->main();

      }
      else
      {

         // on canonical system on_start_system is called before main loop
         on_start_system();

         //auto estatus =
         main();

         //if (!estatus)
         //{

         //   return estatus;

         //}

         //return estatus;

      }

      if (m_iExitCode == 0 && m_estatus.failed())
      {

         m_iExitCode = m_estatus.exit_code();

      }


   }


   void system::system_main()
   {

      init_system();

      m_pnode->system_main();

   }


   //::application* system::get_main_application()
   //{

   //   throw ::interface_only();

   //   return nullptr;

   //}


   //void system::system_construct(::i32 argc, char_pointer * argv, char_pointer * envp)
   //{

   //   throw ::interface_only();

   //}


   //void system::system_construct(::i32 argc, wchar_t** argv, wchar_t** envp)
   //{

   //   throw ::interface_only();

   //}

   //
   //   void system::inline_init()
   //   {
   //
   //      auto estatus = process_init();
   //
   //      if (!estatus)
   //      {
   //
   //         return estatus;
   //
   //      }
   //
   //      return ::success;
   //
   //   }
   //
   //
   void system::inline_term()
   {

      //return ::success;

   }


   //   void system::on_start_system()
   //   {
   //
   //      return ::success;
   //
   //   }
   //
   //
   //void system::on_end()
   //{

   //   on_system_termination();

   //   //return ::success;

   //}


   void system::on_system_end()
   {

      SHUTDOWN_DELAY_TRACE_SCOPE("system::on_system_end");

      /*auto estatus = */
      {
         SHUTDOWN_DELAY_TRACE_SCOPE("system::on_system_termination");
         on_system_termination();
      }

      //if (!estatus)
      //{

      //   return estatus;

      //}

      /*estatus = */
      {
         SHUTDOWN_DELAY_TRACE_SCOPE("system::inline_term");
         inline_term();
      }

      //if (!estatus)
      //{

      //   return estatus;

      //}

      //return estatus;
      //
#ifdef __MCRTDBG

      _CrtDumpMemoryLeaks();

#endif

      m_pmanualresethappeningPlatformSystemFinished->set_happening();

   }


   void system::report_system_instance()
   {

      string strAppId = application()->m_strAppId;

      if (strAppId.has_character())
      {

         string strModifier;

         string strDate;

         {

            STARTUP_DELAY_TRACE_SCOPE("report_system_instance: format timestamp");

            strDate = datetime()->date_time_text_for_file_with_no_spaces();

         }

         string strPid;

         strPid = ::as_string(node()->current_process_identifier());

         strModifier = strDate + "_" + strPid;

         ::file::path pathFolder;

#ifdef __ANDROID__

         pathFolder = this->m_pathCacheDirectory / strAppId;

#else

         {

            STARTUP_DELAY_TRACE_SCOPE("report_system_instance: resolve application data folder");

            pathFolder = directory_system()->roaming() / strAppId;

         }

#endif


         pathFolder /= "instance";

         // The timestamp is formatted as YYYY-MM-DD_HH-MM-SS.
         pathFolder /= strDate.substr(0, 4);
         pathFolder /= strDate.substr(5, 2);
         pathFolder /= strDate.substr(8, 2);

         ::file::path path = pathFolder / (strModifier + "_command_line.txt");

         {

            STARTUP_DELAY_TRACE_SCOPE("report_system_instance: write command line metadata");

            file_system()->put_contents(path, this->command_line_text());

         }

         ::file::path pathExecutable;

         {

            STARTUP_DELAY_TRACE_SCOPE("report_system_instance: resolve module path");

            pathExecutable = file_system()->module();

         }

         string strAppTitle;

         {

            STARTUP_DELAY_TRACE_SCOPE("report_system_instance: resolve executable title");

            strAppTitle = node()->executable_title_from_appid(strAppId);

         }

         path = pathFolder / (strModifier + "_executable.txt");

         {

            STARTUP_DELAY_TRACE_SCOPE("report_system_instance: write executable metadata");

            file_system()->put_contents(path, pathExecutable);

         }

      }

   }


   ::platform::application* system::get_main_app()
   {


      throw ::interface_only();


      return nullptr;

   }


   ::factory::factory* system::folder_factory()
   {

      if (m_pfactoryFolder)
      {

         return m_pfactoryFolder;

      }

      m_pfactoryFolder = factory("folder", "zip");

      m_pfactoryFolder->merge_to_global_factory();

      return m_pfactoryFolder;

   }


   void system::system_construct(::platform::application* papplication)
   {

      ::particle::initialize(papplication);
      //m_papplication = papplication;


      ///*auto estatus = */ ::main::system_construct(papplication);

      /*  if (!estatus)
       {

       return estatus;

       }

       return estatus;*/

      if (m_papplicationMain)
      {

         m_papplicationMain->m_pplatformsystem = this;

      }


   }


   //void system::system_construct(::i32 argc, wchar_t** argv, wchar_t** envp)
   //{

   //   acme_main_data::system_construct(argc, argv, envp);

   //}


   //   void system::os_construct()
   //   {
   //
   //
   //   }


#ifdef _DEBUG


   ::i64 system::increment_reference_count()
   {

      return ::object::increment_reference_count();

   }


   ::i64 system::decrement_reference_count()
   {

      return ::object::decrement_reference_count();

   }


#endif


   ::lresult system::system_id_topic(::i32 iId, ::i64 llWparam, ::i64 llLparam)
   {

      auto lresult = call_id_topic((::enum_id)iId, llWparam, llLparam, nullptr);

      return lresult;
      
   }


   void system::handle(::topic* ptopic, ::handler_context* phandlercontext)
   {

      if (ptopic->id() == id_defer_create_context_button)
      {

         auto pwindow = acme_windowing()->get_application_host_window();

         ::cast < ::acme::sandbox_windowing::host_interaction> phostinteraction = pwindow->m_pacmeuserinteraction;

         phostinteraction->create_context_button();

      }
      //else if (ptopic->id() == id_defer_post_initial_request)
      //{

      //   defer_post_initial_request();

      //}

      else if (ptopic->id() == id_operating_system_user_theme_change)
      {

         // auto pnode = node();
         //
         // string strTheme = pnode->os_get_user_theme();
         //
         // if (strTheme != m_strOsUserTheme)
         // {
         //
         //    m_strOsUserTheme = strTheme;
         //
         // }

      }
      else if (ptopic->id() == id_open_hyperlink)
      {

         auto plink = ptopic->_extended_topic()->m_payload.cast<::hyperlink>();

         if (plink)
         {

            //if (plink->m_bProfile)
            {

               open_internet_link(plink->m_strLink, plink->m_strBrowserAccount, plink->m_strTarget);

            }
            //else
            {

               // open_link(plink->m_strLink, plink->m_strProfile, plink->m_strTarget);

            }

         }

      }
//      else if (ptopic->id() == id_initialize_host_window)
//      {
//
//         acme_windowing()->defer_initialize_host_window(nullptr);
//
//
//      }
      else if (ptopic->id() == id_app_activated)
      {

         node()->on_app_activated(ptopic->user_activation_token());

         if (::is_set(application()))
         {

            application()->handle(ptopic, phandlercontext);

         }

      }
      else if (ptopic->id() ==  ::id_initialize_host_window)
      {
         
         this->user();
         
         ::particle * pparticle = acme_windowing()->defer_initialize_host_window(nullptr);
         
         auto ll =  (::i64) pparticle;
         
         ptopic->m_lresult = ll;
         
      }
      else if (ptopic->id() == ::id_did_pick_document_at_url)
      {

         if (::is_set(application()))
         {

            auto pszUrl = (const_char_pointer )ptopic->m_lparam.m_lparam;

            application()->did_pick_document_at_url(pszUrl);

         }

      }
      else if (ptopic->id() ==  ::id_get_operating_system_dark_mode_reply)
      {

         if (ptopic->m_wparam)
         {

            set_background_color(::color::black);

         }
         else
         {

            set_background_color(::color::white);

         }

         if (m_pnano)
         {

            m_pnano->handle(ptopic, phandlercontext);

         }

      }

   }


   ::lresult system::call_message(const ::user::enum_message& emessage, ::wparam wparam, ::lparam lparam, ::particle* pparticle)
   {

      return 0;

   }



   //   void system::add_handler(::matter * pmatter, bool bPriority)
   //   {
   //
   //
   //   }


   // void system::add_signal_handler(const ::signal_handler& signalhandler, const ::atom& atomSignal)
   // {
   //
   //
   // }
   //
   //
   // void system::erase_signal_handler(::signal_handler::base* pbase)
   // {
   //
   // }


   //   void system::erase_signal_handlers(::particle * pparticle)
   //   {
   //
   //   }


   void system::node_will_finish_launching()
   {

      //   auto pnode = node();
      //
      //   pnode->_will_aaa_finish_launching();

      //   auto pnode = session();
      //
      //   auto puser = user();
      //
      //   auto pwindowing = system()->windowing();
      //
      //   pwindowing->_will_aaa_finish_launching();

      auto pnode = node();

      pnode->_will_finish_launching();

      //return ::success;

   }


   void system::node_did_finish_launching()
   {

      //   auto pnode = node();
      //
      //   pnode->_will_aaa_finish_launching();

      //   auto pnode = session();
      //
      //   auto puser = user();
      //
      //   auto pwindowing = system()->windowing();
      //
      //   pwindowing->_will_aaa_finish_launching();

      auto pnode = node();

      pnode->_did_finish_launching();

      //return ::success;

   }


   void system::on_open_untitled_file()
   {

      if (has_finishing_flag() || !m_papplicationMain || m_papplicationMain->has_finishing_flag())
      {

         return;

      }

      //if(!m_papplication->m_bPostedApplicationDefaultStartOrFileOpenRequest)
      //{
         
      auto prequest = create_newø < ::request >();

      prequest->m_ecommand = ::e_command_file_new;

      m_papplicationMain->post_request(prequest);

      //m_papplication->m_bPostedApplicationDefaultStartOrFileOpenRequest = true;

      //m_papplication->post_request(prequest);
         
      //}


      //defer_start_

      //if (!m_bPostedInitialRequest)
      //{

      //   defer_post_initial_request();

      //}

      //      throw ::interface_only();

      //throw ::interface_only();

   }


   void system::on_open_file(const ::scoped_string & scopedstrFile)
   {

      throw ::interface_only();

   }


   ::pointer<::compress> system::_new_compress(const ::scoped_string& scopedstrImplementation)
   {

      auto pcompress = create<::compress>("compress", scopedstrImplementation);

      if (!pcompress)
      {

         throw ::exception(error_resource);

      }

      return pcompress;

   }


   ::pointer<::uncompress> system::_new_uncompress(const ::scoped_string& scopedstrImplementation)
   {

      auto puncompress = create<::uncompress>("compress", scopedstrImplementation);

      if (!puncompress)
      {

         throw ::exception(error_resource);

      }

      /// *ppuncompress = puncompress;

      //puncompress->increment_reference_count();

      return puncompress;

   }


   ::pointer<::compress> system::new_zlib_compress()
   {

      if (!m_pfactoryitemCompressZlib)
      {

         auto& pfactory = this->factory("compress", "zlib");

         m_pfactoryitemCompressZlib = pfactory->get_factory_item<::compress>();

      }

      __refdbg_add_referer

         auto pcompress = m_pfactoryitemCompressZlib->__call__create_particle();

      pcompress->initialize(this);

      return pcompress;

   }


   ::pointer<::uncompress> system::new_zlib_uncompress()
   {

      if (!m_pfactoryitemUncompressZlib)
      {

         auto& pfactory = this->factory("compress", "zlib");

         m_pfactoryitemUncompressZlib = pfactory->get_factory_item<::uncompress>();

      }

      __refdbg_add_referer

         auto puncompress = m_pfactoryitemUncompressZlib->__call__create_particle();

      puncompress->initialize(this);

      return puncompress;

   }


   void system::_compress(const ::payload& payloadTarget, const ::payload& payloadSource,
      const ::scoped_string& scopedstrImplementation)
   {

      ::pointer<::compress> pcompress = _new_compress(scopedstrImplementation);

      ///*auto estatus =*/ new_compress(&pcompress.m_p, scopedstrImplementation);

      /*  if (!estatus)
       {

       return estatus;

       }*/

      auto pfileTarget = file_system()->get_file(payloadTarget,
         ::file::e_open_write | ::file::e_open_defer_create_directory |
         ::file::e_open_binary);

      auto pfileSource = file_system()->get_file(payloadSource, ::file::e_open_read | ::file::e_open_binary);

      /*estatus = */
      pcompress->transfer(pfileTarget, pfileSource);

      //if (!estatus)
      //{

      //   return estatus;

      //}

      //return estatus;

   }


   void system::_uncompress(const ::payload& payloadTarget, const ::payload& payloadSource,
      const ::scoped_string& scopedstrImplementation,
      transfer_progress_function transferprogressfunction)
   {

      ::pointer<::uncompress> puncompress = _new_uncompress(scopedstrImplementation);

      ///*auto estatus = */ new_uncompress(&puncompress.m_p, scopedstrImplementation);

      //if (!estatus)
      //{

      //   return estatus;

      //}

      auto pfileTarget = file_system()->get_file(payloadTarget,
         ::file::e_open_write | ::file::e_open_defer_create_directory |
         ::file::e_open_binary);

      auto pfileSource = file_system()->get_file(payloadSource, ::file::e_open_read | ::file::e_open_binary);

      /*estatus = */
      puncompress->transfer(pfileTarget, pfileSource, transferprogressfunction);

      //if (!estatus)
      //{

      //   return estatus;

      //}

      //return estatus;

   }


   void system::zlib_compress(const ::payload& payloadTarget, const ::payload& payloadSource)
   {

      ::pointer<::compress> pcompress = new_zlib_compress();

      ///*auto estatus =*/ new_compress(&pcompress.m_p, scopedstrImplementation);

      /*  if (!estatus)
       {

       return estatus;

       }*/

      auto pfileTarget = file_system()->get_file(payloadTarget,
         ::file::e_open_write | ::file::e_open_defer_create_directory |
         ::file::e_open_binary);

      if (!pfileTarget.ok())
      {

         throw ::io_exception(error_io, "zlib_compress: Failure opening target file");

      }

      auto pfileSource = file_system()->get_file(payloadSource, ::file::e_open_read | ::file::e_open_binary | ::file::e_open_share_deny_write);

      if (!pfileSource.ok())
      {

         throw ::io_exception(error_io, "zlib_compress: Failure opening source file");

      }

      /*estatus = */
      pcompress->transfer(pfileTarget, pfileSource);

      //if (!estatus)
      //{

      //   return estatus;

      //}

      //return estatus;

   }


   void system::zlib_uncompress(const ::payload& payloadTarget, const ::payload& payloadSource,
      transfer_progress_function transferprogressfunction)
   {

      ::pointer<::uncompress> puncompress = new_zlib_uncompress();

      ///*auto estatus = */ new_uncompress(&puncompress.m_p, scopedstrImplementation);

      //if (!estatus)
      //{

      //   return estatus;

      //}

      auto pfileTarget = file_system()->get_file(payloadTarget,
         ::file::e_open_write | ::file::e_open_defer_create_directory |
         ::file::e_open_binary);

      auto pfileSource = file_system()->get_file(payloadSource, ::file::e_open_read | ::file::e_open_binary);

      /*estatus = */
      puncompress->transfer(pfileTarget, pfileSource, transferprogressfunction);

      //if (!estatus)
      //{

      //   return estatus;

      //}

      //return estatus;

   }


   bool system::fast_is_decompressable_folder(const ::file::path& path)
   {

      auto bZip = path.case_insensitive_ends(".zip");

      if (bZip)
      {

         return true;

      }

      return false;

   }


   //::pointer < ::subparticle > system::message_box(const ::scoped_string & scopedstrMessage, const ::scoped_string & scopedstrTitle, const ::e_message_box & emessagebox, const ::scoped_string & scopedstrDetails)
   //{
   //
   //   auto psequencer = nano()->message_box(strMessage, strTitle, emessagebox, strDetails);
   //
   //   send(pmessageboxpayload);
   //
   //   return psequencer;
   //
   //}

   ::pointer<::platform::application> system::new_app(const ::scoped_string& scopedstrAppId)
   {

      ::pointer<::platform::application> papp;

      string strAppId = scopedstrAppId;

      auto psetup = system_setup::get_first(::system_setup::flag_application, strAppId);

      if (psetup)
      {

         auto pelementApp = psetup->create_application_as_particle();

         papp = pelementApp;

         //papp.reset(papp.m_p REFERENCING_DEBUGGING_COMMA_THIS_FUNCTION_FILE_LINE);

         if (papp)
         {

            strAppId = papp->m_strAppId;

         }

      }

      //#ifndef CUBE

      if (!papp)
      {

         if (strAppId.is_empty() || this->is_console())
         {

            papp = createø<::platform::application>();

            papp->increment_reference_count();

         }
         else
         {

            string strLibrary = strAppId;

            strLibrary.replace_with("_", "/");

            strLibrary.replace_with("_", "-");

            if (application()->m_bVerbose)
            {

               information("\n\n::apex::session::get_new_application assembled library path " + strLibrary + "\n\n");

            }

            //auto psystem = system()->m_papexsystem;

            auto& plibrary = this->library(strLibrary);

            if (!plibrary)
            {

#ifndef UNIVERSAL_WINDOWS

               //            output_error_message("papp \"" + strAppId + "\" cannot be created.\n\nThe library \"" + strLibrary + "\" could not be loaded. " + plibrary->m_strMessage, "ca2", e_message_box_icon_error);

               //output_error_message("papp \"" + strAppId + "\" cannot be created.\n\nThe library \"" + strLibrary + "\" could not be loaded. ", "ca2", e_message_box_icon_error);

               information(
                  "papp \"" + strAppId + "\" cannot be created.\n\nThe library \"" + strLibrary +
                  "\" could not be loaded. " + "ca2");

#endif

               return nullptr;

            }

            if (application()->m_bVerbose)
            {

               information("\n\n::apex::session::get_new_application Found library : " + strLibrary + "\n\n");

            }

            // error anticipation is not perfect prediction and may affect results
            // so anticipation may be counter-self-healing
            // specially if what it would avoid on error is exactly we want if successful
            // who doesn't try it, won't taste it neither possibly enjoy it
            //          if (!plibrary->is_opened())
            //          {
            //
            //             informationf("\n\n::apex::session::get_new_application Failed to load library : " + strLibrary + "\n\n");
            //
            //             return nullptr;
            //
            //          }

            if (application()->m_bVerbose)
            {

               information("\n\n::apex::session::get_new_application Opened library : " + strLibrary + "\n\n");

            }

            plibrary->create_factory();

            auto pfactory = plibrary->m_pfactory;

            if (pfactory)
            {

               papp = createø<::platform::application>(pfactory);

               if (!papp)
               {

                  information(
                     "\n\n::apex::session::get_new_application\n...but this ___new found library:\n\n   -->  " +
                     strLibrary + "  <--\n\ncannot instantiate application with following AppId:\n\n   -->  " + strAppId
                     + "  <--\n\nIs it missing application factory_item?\n\n\n");

               }

               ::e_status estatus;

               //         if(papp)
               //         {
               //
               //            estatus = papp->initialize(pparticle);
               //
               //         }

               information("\n\n\n|(4)----");
               information("| app : " + strAppId + "(papp=0x" + ::hex::upper_case_from((uptr)papp.m_p) + ")\n");
               information("|\n");
               information("|\n");
               information("|----");

            }

         }

      }

      //#endif

      if (!papp)
      {

         return nullptr;

      }

      //#ifdef WINDOWS_DESKTOP
      //
      //      WCHAR wsz[1024];
      //
      //      DWORD dwSize = sizeof(wsz) / sizeof(WCHAR);
      //
      //      GetUserNameW(wsz, &dwSize);
      //
      //      string strUserName = wsz;
      //
      //#endif // WINDOWS_DESKTOP

      //   if (is_verbose())
      //   {
      //
      //      informationf("\n\n\n|(3)----");
      //      informationf("| app : " + strAppId + "\n");
      //      informationf("|\n");
      //      informationf("|\n");
      //      informationf("|----");
      //
      //   }
      //
      //   if (is_verbose())
      //   {
      //
      //      informationf("\n\n\n|(2)----");
      //      informationf("| app : " + strAppId + "\n");
      //      informationf("|\n");
      //      informationf("|\n");
      //      informationf("|----");
      //
      //   }
      //
      //
      //   if (is_verbose())
      //   {
      //
      //      informationf("\n\n\n|(1)----");
      //      informationf("| app : " + strAppId + "\n");
      //      informationf("|\n");
      //      informationf("|\n");
      //      informationf("|----");
      //
      //   }

      papp->m_strAppId = strAppId;

      //if (m_strAppId.is_empty())
      //{

      //   m_strAppId = strAppId;

      //}

      return papp;

   }


   void system::post(const ::procedure& procedure)
   {

      ::task::post(procedure);

   }


   bool system::_handle_call(::payload& payload, const ::scoped_string & scopedstrObject, const ::scoped_string & scopedstrMember,
      ::property_set& propertyset)
   {

      try
      {

         bool bOk = false;

         if (m_papplicationMain)
         {

            if (m_papplicationMain->_handle_call(payload, scopedstrObject, scopedstrMember, propertyset))
            {

               return true;

            }

         }

      }
      catch (...)
      {

      }

      return false;

   }


   string system::get_latest_deployment_number(const ::scoped_string & scopedstrBranch)
   {

      return "(lastest deployed build)";

   }


   //   void system::windowing_send(const ::procedure & procedure)
   //   {
   //
   //      auto pmanualresethappening = allocateø  manual_reset_happening();
   //
   //      windowing_post([pmanualresethappening, procedure]()
   //                     {
   //
   //                        procedure();
   //
   //                        pmanualresethappening->set_happening();
   //
   //      }
   //
   //      );
   //
   //      pmanualresethappening->wait(procedure.m_timeTimeout);
   //
   //   }


   void system::destroy()
   {

      SHUTDOWN_DELAY_TRACE_SCOPE("system::destroy");

#if !defined(WINDOWS)

      if (::is_set(m_pexceptiontranslator))
      {

         m_pexceptiontranslator->detach();

         m_pexceptiontranslator->destroy();

         m_pexceptiontranslator.release();

      }

#endif


      //::platform::context::destroy();

      {
         SHUTDOWN_DELAY_TRACE_SCOPE("system::destroy: task destruction");
         ::task::destroy();
      }

      auto ptask = ::get_task();

      if (ptask == this)
      {

         ::task_release();

      }

      //auto pplatform = ::platform::get();
      //
      // if(pplatform)
      // {
      //
      //    pplatform->m_psystem.release();
      //
      // }

   }


   ::string system::implementation_name(const ::scoped_string& scopedstrComponent,
      const ::scoped_string& scopedstrImplementation)
   {

      return scopedstrImplementation;

   }


   ::string system::library_name(const ::scoped_string& scopedstrComponent,
      const ::scoped_string& scopedstrImplementation)
   {

      return scopedstrComponent + "_" + scopedstrImplementation;

   }


   ::file::path system::local_get_matter_path()
   {

      return directory_system()->local() / "appmatter";

   }


   ::file::path system::local_get_matter_path(const ::scoped_string & scopedstrMatter)
   {

#ifdef UNIVERSAL_WINDOWS

      return "";

#else

      return local_get_matter_path() / scopedstrMatter;

#endif

   }


   ::file::path system::local_get_matter_cache_path()
   {

      return directory_system()->local() / "cache/appmatter";

   }


   ::file::path system::local_get_matter_cache_path(const ::scoped_string & scopedstrMatter)
   {

      return local_get_matter_cache_path() / scopedstrMatter;

   }


//    string system::get_system_configuration()
//    {
//
// #ifndef CA2_PLATFORM_VERSION
//
// #error "CA2_PLATFORM_VERSION not defined"
//
// #endif
//
// #ifndef CA2_BASIS
//
// #error "CA2_BASIS not defined"
//
// #endif
//
// #ifndef CA2_STAGE
//
// #error "CA2_STAGE not defined"
//
// #endif
//
// #if CA2_PLATFORM_VERSION == CA2_BASIS
//
//       return "basis";
//
//       //#pragma message "CA2_PLATFORM_VERSION is CA2_BASIS"
//
// #elif CA2_PLATFORM_VERSION == CA2_STAGE
//
//       return "stage";
//
//       //#pragma message "CA2_PLATFORM_VERSION is CA2_STAGE"
//
// #else
//
// #error "CA2_PLATFORM_VERSION has unsupported definition"
//
// #endif
//
//    }


   string system::get_system_platform()
   {

#ifdef X86

      return "x86";

#else

      return "x64";

#endif

   }


   void system::install_progress_add_up(::i32 iAddUp)
   {


   }


   bool system::is_operating_system_package_installed(const ::scoped_string & scopedstrPackageName)
   {

      auto psummary = node()->operating_system_summary();

      ::string strSystemFamily = psummary->m_strSystemFamily;

#if defined(LINUX)

      if (strSystemFamily.case_insensitive_equals("debian"))
      {

         return debian_is_package_installed(scopedstrPackageName);

      }
      else if (strSystemFamily.case_insensitive_equals("fedora"))
      {

         return fedora_is_package_installed(scopedstrPackageName);

      }
      else if (strSystemFamily.case_insensitive_equals("opensuse")
         || strSystemFamily.case_insensitive_equals("zypper"))
      {

         return opensuse_is_package_installed(scopedstrPackageName);

      }

#endif

      return false;

   }


   ::string_array_base system::not_installed_operating_system_packages(const ::string_array_base & straPackageNames)
   {

      auto psummary = node()->operating_system_summary();

      ::string strSystemFamily = psummary->m_strSystemFamily;

#if defined(LINUX)

      if (strSystemFamily.case_insensitive_equals("debian"))
      {

         return ::transfer(debian_not_installed_packages(straPackageNames));

      }
      else if (strSystemFamily.case_insensitive_equals("fedora"))
      {

         return ::transfer(fedora_not_installed_packages(straPackageNames));

      }
      else if (strSystemFamily.case_insensitive_equals("opensuse")
         || strSystemFamily.case_insensitive_equals("zypper"))
      {

         return ::transfer(opensuse_not_installed_packages(straPackageNames));

      }

#endif

      return straPackageNames;

   }


   ::string system::install_operating_system_packages_command_line(const ::string_array_base & straPackageNames)
   {

      auto psummary = node()->operating_system_summary();

      ::string strSystemFamily = psummary->m_strSystemFamily;

#if defined(LINUX)

      if (strSystemFamily.case_insensitive_equals("debian"))
      {

         return ::transfer(debian_install_packages_command_line(straPackageNames));

      }
      else if (strSystemFamily.case_insensitive_equals("fedora"))
      {

         return ::transfer(fedora_install_packages_command_line(straPackageNames));

      }
      else if (strSystemFamily.case_insensitive_equals("opensuse")
         || strSystemFamily.case_insensitive_equals("zypper"))
      {

         return ::transfer(opensuse_install_packages_command_line(straPackageNames));

      }

      else if (strSystemFamily.case_insensitive_equals("arch"))
      {

         ::string strCommandLine;
         strCommandLine.format("sudo pacman -S --needed -- {}", straPackageNames.implode(" "));
         return strCommandLine;

      }

#endif

      return "echo \"Unknown command line for installing operating packages.\"";

   }


   ::string system::install_operating_system_package_file_command_line(const ::file::path & pathPackageFile)
   {

      auto psummary = node()->operating_system_summary();

      ::string strSystemFamily = psummary->m_strSystemFamily;

#if defined(LINUX)

      if (strSystemFamily.case_insensitive_equals("debian"))
      {

         return ::transfer(debian_install_package_file_command_line(pathPackageFile));

      }
      else if (strSystemFamily.case_insensitive_equals("fedora"))
      {

         return ::transfer(fedora_install_package_file_command_line(pathPackageFile));

      }
      else if (strSystemFamily.case_insensitive_equals("opensuse")
         || strSystemFamily.case_insensitive_equals("zypper"))
      {

         return ::transfer(opensuse_install_package_file_command_line(pathPackageFile));

      }

#endif

      return "echo \"Unknown command line for installing operating package file.\"";

   }

   ::string system::defer_install_operating_system_packages(const ::string_array_base & straPackageNames)
   {

      auto straNotInstalledPackages = not_installed_operating_system_packages(straPackageNames);

      if (straNotInstalledPackages.is_empty())
      {

         return {};

      }

      ::string strCommandLine = install_operating_system_packages_command_line(straNotInstalledPackages);

      print_line(strCommandLine);

      defer_run_operating_system_package_installation_update_and_or_upgrade();

      //::i32 iExitCode = node()->posix_shell_command(strCommandLine, e_posix_shell_system_default, std_inline_log());

      ::string_array_base straCommands;

      straCommands.add(strCommandLine);

      straCommands.add("exit");

      ::i32 iExitCode = node()->pty2(straCommands);

      if (iExitCode != 0)
      {

         throw ::exception(error_failed);

      }

      ::string strInstalledPackages = straNotInstalledPackages.implode(" ");

      return strInstalledPackages;

   }


   void system::defer_run_operating_system_package_installation_update_and_or_upgrade()
   {

      if (payload("run_operating_system_package_installation_update_and_or_upgrade").is_true())
      {

         return;

      }

      payload("run_operating_system_package_installation_update_and_or_upgrade") = true;

      auto psummary = node()->operating_system_summary();

      ::string strSystemFamily = psummary->m_strSystemFamily;

      ::string_array_base straCommandLine;

#if defined(LINUX)

      if (strSystemFamily.case_insensitive_equals("debian"))
      {

         straCommandLine = debian_run_operating_system_package_installation_update_command_line_array();

      }
      else if (strSystemFamily.case_insensitive_equals("fedora"))
      {

         straCommandLine = fedora_run_operating_system_package_installation_update_command_line_array();

      }
      else if (strSystemFamily.case_insensitive_equals("opensuse"))
      {

         straCommandLine = opensuse_run_operating_system_package_installation_update_command_line_array();

      }

#endif

      if (straCommandLine.has_elements())
      {

         for (auto & strCommandLine : straCommandLine)
         {

            print_line(strCommandLine);

         }

         straCommandLine.add("exit");

         //::i32 iExitCode = node()->posix_shell_command(strCommandLine, e_posix_shell_system_default, std_inline_log());

         ::i32 iExitCode = node()->pty2(straCommandLine);

         if (iExitCode != 0)
         {

            error("Commands \"{}\" failed with exit code {}", straCommandLine.implode("; ").trimmed(), iExitCode);

            throw ::exception(error_failed);

         }

      }


   }


   class ::manager_room* system::manager_room()
   {

      return nullptr;

   }


   ::string system::get_application_server_name()
   {

      string strApplicationServerName = application()->m_strAppId;

      strApplicationServerName.replace_with(".", "/");

      strApplicationServerName.replace_with("-", "_");

      return strApplicationServerName;

   }


   ::draw2d::draw2d* system::draw2d()
   {

      return nullptr;

   }


   ::write_text::write_text* system::write_text()
   {

      return nullptr;

   }


   ::color::color system::background_color() const
   {

      return m_colorBackground;

   }


   ::f64 system::luminance() const
   {

      return m_dLuminance;

   }


   void system::set_background_color(const ::color::color& color)
   {

      if (m_colorBackground == color)
      {

         return;

      }

      m_colorBackground = color;

      m_dLuminance = m_colorBackground.get_luminance();

      set_dark_mode(m_dLuminance < 0.5);

   }


   ::color::color system::get_simple_ui_color(const ::e_element & eelement, const ::user::e_state & estate)
   {

      ::color::color color;

      if (eelement == ::e_element_background)
      {

         if (dark_mode())
         {

            color = argb(255, 0x50, 0x50, 0x58);

         }
         else
         {

            color = argb(255, 0xcd, 0xcd, 0xc8);

         }

      }
      else
      {

         if (dark_mode())
         {

            color = argb(255, 255, 255, 255);

         }
         else
         {

            color = argb(255, 49, 50, 42);

         }

      }

      return color;

   }


   ::color::color system::get_default_color(::color::color color)
   {

      return argb(255, 0, 0, 0);

   }


   void system::set_dark_mode(bool bDark)
   {

      m_bAcmeSystemDarkMode = bDark;

      if (m_bAcmeSystemDarkMode)
      {

         informationf("background_color :: Dark\n");

      }
      else
      {

         informationf("background_color :: Lite\n");

      }

      on_application_dark_mode_change();

   }


   bool system::dark_mode() const
   {

      if (((system*)this)->acme_windowing()->dark_mode_time() != m_timeDarkMode)
      {

         //((system *)this)->acme_windowing()->fetch_dark_mode();

         ((system*)this)->m_bAcmeSystemDarkMode = ((system*)this)->acme_windowing()->dark_mode();

         ((system*)this)->set_dark_mode_time(((system*)this)->acme_windowing()->dark_mode_time());

      }

      return m_bAcmeSystemDarkMode;

   }


   class ::time system::dark_mode_time() const
   {

      if (m_timeDarkMode != ((system*)this)->acme_windowing()->dark_mode_time())
      {

         dark_mode();

      }

      return m_timeDarkMode;

   }


   void system::set_dark_mode_time(const class ::time& time)
   {

      m_timeDarkMode = time;

   }



   void system::on_application_dark_mode_change()
   {

      auto ptopic = allocateø  ::topic(id_application_dark_mode_change);

      application()->handle(ptopic, nullptr);

   }


   bool system::defer_component_factory(const ::scoped_string& scopedstrComponent)
   {

      auto pnode = node();

      if (::is_set(pnode))
      {

         if (pnode->defer_component_factory(scopedstrComponent))
         {

            return true;

         }

         ::string strComponentDefaultImplementation = pnode->default_component_implementation(scopedstrComponent);

         if (strComponentDefaultImplementation.has_character())
         {

            auto pfactory = this->factory(scopedstrComponent, strComponentDefaultImplementation);

            if (pfactory)
            {

               debugf("Merging factory of component \"%s\" with implementation \"%s\"",
                  ::string(scopedstrComponent).c_str(), strComponentDefaultImplementation.c_str());


               pfactory->merge_to_global_factory();

               return true;

            }

         }


      }

      if (_defer_component_factory(scopedstrComponent))
      {

         return true;

      }

      return false;


   }


   bool system::_defer_component_factory(const ::scoped_string& scopedstrComponent)
   {

      //if (scopedstrComponent == "nano_dynamic_library")
      //{

      //   auto pfactory = this->factory();

      //   nano_dynamic_library_factory(pfactory);

      //   return true;

      //}

      //      else if (scopedstrComponent == "nano_user")
      //      {
      //
      //
      //#if defined(WINDOWS_DESKTOP)
      //
      //
      //         auto pfactory = this->factory();
      //
      //         nano_user_win32_factory(pfactory);
      //
      //         return;
      //
      //#elif defined(UNIVERSAL_WINDOWS)
      //
      //
      //         auto pfactory = this->factory();
      //
      //
      //         nano_user_universal_windows_factory(pfactory);
      //
      //
      //         return;
      //
      //#elif defined(MACOS)
      //
      //         auto pfactory = this->factory();
      //
      //         nano_user_macos_factory(pfactory);
      //
      //         return;
      //
      //#elif defined(APPLE_IOS)
      //
      //         return;
      //
      //#endif
      //
      //      }
      //      else if (scopedstrComponent == "nano_user")
      //      {
      //
      //
      //#if defined(WINDOWS_DESKTOP)
      //
      //
      //         auto pfactory = this->factory();
      //
      //         nano_user_win32_factory(pfactory);
      //
      //         return;
      //
      //#elif defined(UNIVERSAL_WINDOWS)
      //
      //
      //         auto pfactory = this->factory();
      //
      //
      //         nano_user_universal_windows_factory(pfactory);
      //
      //
      //         return;
      //
      //#elif defined(MACOS)
      //
      //         auto pfactory = this->factory();
      //
      //         nano_user_macos_factory(pfactory);
      //
      //         return;
      //
      //#elif defined(APPLE_IOS)
      //
      //         return;
      //
      //#endif
      //
      //      }

      return false;

   }


   ::micro::user* system::micro_user()
   {

      if (!m_pmicrouser)
      {

         construct_newø(m_pmicrouser);

      }

      return m_pmicrouser;

   }


   ::acme::windowing::windowing* system::acme_windowing()
   {

      if (!m_pacmewindowing)
      {

         _synchronous_lock synchronouslock(m_pmutexWindowing);

         if (!m_pacmewindowing)
         {

            do_windowing_factory();

            constructø(m_pacmewindowing);

         }

      }

      return m_pacmewindowing;

   }


   ::windowing::windowing* system::windowing()
   {

      return acme_windowing()->windowing_windowing();

   }





   void system::do_operating_ambient_factory()
   {

      auto strOperatingSystem = ::get_operating_system_name();

      auto& pfactory = factory("acme", strOperatingSystem);

      pfactory->merge_to_global_factory();

   }


   ::string system::get_subsystem_library_component_name()
   {

      return "subsystem";

   }


   ::string system::get_operating_ambient()
   {
#if defined(__LINUX__) && defined(__WAYLAND_DESKTOP__)
      // This profile ships the native Wayland factories for both rendering modes.
#if defined(CA2_JAMMY_WAYLAND)
      const char * selected = "jammy_wayland";
      if (const char * overrideBackend = std::getenv("CA2_WINDOWING"); overrideBackend && *overrideBackend)
      {
         ::string strOverride(overrideBackend);
         if (strOverride.case_insensitive_equals("jammy_x11") || strOverride.case_insensitive_equals("x11"))
         {
            selected = "jammy_x11";
         }
         else if (strOverride.case_insensitive_equals("jammy_wayland") || strOverride.case_insensitive_equals("wayland"))
         {
            selected = "jammy_wayland";
         }
      }
      else
      {
         const char * waylandDisplay = std::getenv("WAYLAND_DISPLAY");
         const char * x11Display = std::getenv("DISPLAY");
         if ((!waylandDisplay || !*waylandDisplay) && x11Display && *x11Display)
         {
            selected = "jammy_x11";
         }
      }
      payload("linux_selected_windowing_toolkit") = selected;
      return selected;
#else
      payload("linux_selected_windowing_toolkit") = "wayland";
      return "wayland";
#endif
#elif defined(FREEBSD_BASELINE_BUILD) || defined(OPENBSD_BASELINE_BUILD)
      return "jammy_x11";
#else
      // Retire the old override in every location it used to be read from.
      // Its contents are deliberately not promoted to the new forced setting.
      if (m_papplicationMain)
      {
         auto deactivate = [this](const ::file::path & path)
         {
            if (path.is_empty() || path.contains("://")) return;
            std::error_code error;
#if defined(WINDOWS)
            // Use the native UTF-16 path on both Windows and ReactOS/XP.
            const std::filesystem::path pathLegacy(::wstring(path.c_str()).c_str());
#else
            const std::filesystem::path pathLegacy(path.c_str());
#endif
            const auto backup = ::native_windowing_policy::deactivate_legacy(
               pathLegacy, error);
            if (error)
               warningf("Could not deactivate legacy windowing setting %s: %s", path.c_str(), error.message().c_str());
            else if (!backup.empty())
               informationf("Deactivated legacy windowing setting %s -> %s", path.c_str(), backup.filename().string().c_str());
         };
         try { deactivate(m_papplicationMain->defer_process_path("cloud-app://windowing.txt")); }
         catch (...) { warningf("Could not resolve the legacy cloud windowing setting"); }
         deactivate(directory_system()->roaming() / m_papplicationMain->m_strAppId / "windowing.txt");
         deactivate(::get_appconfig_folder_path() / "windowing.txt");
      }

      const auto desktop = ::windowing::get_eoperating_ambient_name();
#if (defined(LINUX) && !defined(__ANDROID__)) || defined(OPENBSD)
      const auto output = m_papplicationMain
         ? m_papplicationMain->application_file_setting("graphics3d_output.txt") : ::string();
      const auto forced = m_papplicationMain
         ? m_papplicationMain->application_file_setting("forced_raw_windowing.txt") : ::string();
      const auto forcedOnScreen = m_papplicationMain
         ? m_papplicationMain->application_file_setting("forced_raw_windowing_for_on_screen.txt") : ::string();
      const auto forcedOffScreen = m_papplicationMain
         ? m_papplicationMain->application_file_setting("forced_raw_windowing_for_off_screen.txt") : ::string();
      const auto effectiveForced = ::native_windowing_policy::effective_override(
         output.c_str(), forced.c_str(), forcedOnScreen.c_str(), forcedOffScreen.c_str());
      const auto selected = ::native_windowing_policy::select(true, desktop.c_str(),
         output.c_str(), effectiveForced, ::is_wayland(), ::is_x11());
      if (selected.invalid_override)
         warningf("Ignoring raw windowing override: expected x11, xcb or wayland");
      if (selected.missing_raw_session)
         throw ::exception(error_wrong_state,
            "Linux on-screen output requires a Wayland/X11 session or a valid forced_raw_windowing.txt");
      // XCB uses its own windowing factories with the shared X11 ambient.
      payload("linux_selected_windowing_toolkit") = selected.toolkit.c_str();
      return selected.ambient.c_str();
#else
      return desktop;
#endif
#endif
   }


   ::string system::get_user_toolkit_id()
   {

      ::string strUserToolkit = ::windowing::get_user_toolkit_id();

      ::string strOperatingAmbient = get_operating_ambient();

#if (defined(LINUX) && !defined(__ANDROID__)) || defined(OPENBSD)
      auto selected = payload("linux_selected_windowing_toolkit").as_string();
      if (selected.has_character()) return selected;
#endif

      if (strOperatingAmbient.has_character())
      {

         if (strOperatingAmbient == "windows")
         {

            return "win32";

         }
         else if (strOperatingAmbient == "macos")
         {

            return "appkit";

         }
         else if (strOperatingAmbient == "ios")
         {

            return "uikit";

         }

         return strOperatingAmbient;

      }

      return strUserToolkit;

   }


   string system::get_nano_user_toolkit_id()
   {

      ::string strToolkitId = get_user_toolkit_id();

      ::string strNanoUserToolkitId = strToolkitId;;

      return strNanoUserToolkitId;


   }


   string system::get_innate_ui_toolkit_id()
   {

#if defined(WINDOWS) || defined(__APPLE__)

      auto strToolkitId = get_user_toolkit_id();

      return strToolkitId;

#else

      return "micro";

#endif

   }


   string system::get_acme_windowing_toolkit_id()
   {

      ::string strToolkitId = get_user_toolkit_id();

      ::string strAcmeWindowingToolkitId = strToolkitId;

      return strAcmeWindowingToolkitId;

   }


   string system::get_subsystem_toolkit_id()
   {

      ::string strToolkitId = get_operating_ambient();

      ::string strAcmeWindowingToolkitId = strToolkitId;

      return strAcmeWindowingToolkitId;
   }


   void system::do_graphics_factory()
   {

      if (!m_bGraphicsFactory)
      {

         m_bGraphicsFactory = true;

         //if(!is_sandboxed())
         {

            nano()->graphics();

            // ::string strToolkit = get_acme_windowing_toolkit_id();
            //
            // m_pfactoryAcmeWindowing = this->factory("acme_windowing", strToolkit);
            //
            // m_pfactoryAcmeWindowing->merge_to_global_factory();

         }

      }

   }


   void system::do_windowing_factory()
   {

      if (!m_bWindowingFactory)
      {

         _synchronous_lock synchronouslock(m_pmutexWindowing);

         if (!m_bWindowingFactory)
         {

            m_bWindowingFactory = true;

            //if(!is_sandboxed())
            {

               //nano()->graphics();

               ::string strToolkit = get_acme_windowing_toolkit_id();

               m_pfactoryAcmeWindowing = this->factory("acme_windowing", strToolkit);

               m_pfactoryAcmeWindowing->merge_to_global_factory();

            }

         }

      }

   }


   ::platform::subsystem * system::MainSubsystem()
   {

      if (!m_psubsystem)
      {

         ::string strToolkit = get_subsystem_toolkit_id();

         auto strLibraryComponentName = get_subsystem_library_component_name();

         auto pfactorySubsystem = this->factory(strLibraryComponentName, strToolkit);

         pfactorySubsystem->merge_to_global_factory();

         constructø(m_psubsystem);

      }

      return m_psubsystem;

   }


   ::platform::profile_logger * system::profile_logger()
   {

      if (!m_pprofilelogger)
      {

         construct_newø(m_pprofilelogger);

      }

      return m_pprofilelogger;

   }


   //::pointer < ::message_box_payload > & system::realize(::pointer < ::message_box_payload > & pmessagebox)
   //{

   //   return micro_user()->realize(pmessagebox);

   //}


   //   ::pointer < ::message_box_payload > system::message_box(const ::scoped_string & scopedstrMessage, const ::scoped_string & scopedstrTitle,
   //                                                       const ::e_message_box & emessagebox,
   //                                                       const ::scoped_string & scopedstrDetails, ::nano::graphics::icon * picon)
   //   {
   //
   //
   //      return micro_user()->message_box(
   //strMessage,
   //strTitle,
   //emessagebox,
   //strDetails,
   //picon);
   //   }


   //::pointer < ::message_box_payload > system::exception_message_box(
   //    const ::exception & exception, const ::scoped_string & scopedstrMessage,
   //   const ::scoped_string & scopedstrTitle,
   //    const ::e_message_box & emessagebox, const ::scoped_string & scopedstrDetails, ::nano::graphics::icon * picon)
   //{
   //   return micro_user()->exception_message_box(
   //exception,
   //strMessage,
   //strTitle,
   //emessagebox,
   //strDetails,
   //picon);

   //}


   //::pointer < ::message_box_payload > system::message_console(const ::scoped_string & scopedstrMessage, const ::scoped_string & scopedstrTitle,
   //                                                           const ::e_message_box & emessagebox,
   //                                                           const ::scoped_string & scopedstrDetails, ::nano::graphics::icon * picon)
   //{
   //
   //   return micro_user()->message_console(
   //      strMessage,
   //      strTitle,
   //      emessagebox,
   //      strDetails,
   //      picon);

   //}


   //::pointer < ::message_box_payload > system::exception_message_console(
   //    const ::exception & exception, const ::scoped_string & scopedstrMessage,
   //   const ::scoped_string & scopedstrTitle,
   //    const ::e_message_box & emessagebox, const ::scoped_string & scopedstrDetails, ::nano::graphics::icon * picon)
   //{

   //   return micro_user()->exception_message_console(
   //      exception,
   //      strMessage,
   //      strTitle,
   //      emessagebox,
   //      strDetails,
   //      picon);

   //}


   //::windowing::windowing_base * system::windowing_base()
   //{

   //   if(!m_pwindowingbase)
   //   {

   //      do_graphics_and_windowing_system_factory();

   //      constructø(m_pwindowingbase);

   //   }

   //   return m_pwindowingbase;

   //}

   ::accessibility::accessibility *system::accessibility()
   {

      if (!m_paccessibility)
      {

#if defined(FREEBSD_BASELINE_BUILD) || defined(OPENBSD_BASELINE_BUILD)
         ::string strOperatingAmbientName = "posix";
#elif defined(CA2_JAMMY_WAYLAND) && defined(__WAYLAND_DESKTOP__)
         ::string strOperatingAmbientName = get_operating_ambient();
#elif defined(__LINUX__) && defined(__WAYLAND_DESKTOP__)
         ::string strOperatingAmbientName = "wayland";
#else
         ::string strOperatingAmbientName = ::windowing::get_eoperating_ambient_name();

#ifdef __SUNOS__
         strOperatingAmbientName = "gtk3";
#endif

#if (defined(LINUX) || defined(__BSD__)) && !defined(ANDROID)

         if (strOperatingAmbientName != "kde6")
            strOperatingAmbientName = "gtk4";

#endif
#endif

         information("Going to do accessibility factory with this operating ambient name: {}", strOperatingAmbientName);

         auto pfactoryAccessibility = factory("accessibility", strOperatingAmbientName);

         pfactoryAccessibility->merge_to_global_factory();

         constructø(m_paccessibility);

      }

      return m_paccessibility;

   }
   
   
   ::string system::operating_system_icon_url(const ::i32_size &size)
   {

      ::string strUrl;

      ::string strSystem;

      auto psummary = node()->operating_system_summary();

      strSystem = psummary->m_strSystem;

      auto strSystemRelease = psummary->m_strSystemRelease;

#if defined(WINDOWS) && defined(__REACTOS__)
      // Select artwork for the actual host, not just the compatibility build.
      auto strOperatingSystemName = node()->get_current_operating_system_name();
      if (strOperatingSystemName == "ReactOS")
         strSystem = "reactos";
      else if (strOperatingSystemName == "Windows XP")
         strSystem = "windowsxp";
#endif

      if (strSystem == "windows")
      {

         if (strSystemRelease == "10")
         {

            strSystem = "windows10";
         }
         else if (strSystemRelease == "11")
         {

            strSystem = "windows11";
         }
         else
         {

            strSystem = "windows" + strSystemRelease;
         }
      }

      strUrl.format("https://ca2.site/image/operating-system/{}/{}.png", size.cx, strSystem);


      return strUrl;
   }


   ::string system::operating_ambient_icon_url(const ::i32_size &size)
   {

      #if defined(WINDOWS) || defined(__APPLE__)

      return {};

      #else


      ::string strUrl;

      ::string strAmbient;

      auto psummary = node()->operating_system_summary();

      strAmbient = psummary->m_strAmbient;

      strUrl.format("https://ca2.site/image/operating-ambient/{}/{}.png", size.cx, strAmbient);

      return strUrl;

      #endif
   }

   ::string system::operating_system_kernel_icon_url(const ::i32_size &size)
   {
      auto psummary = node()->operating_system_summary();
      if (psummary->m_strKernel.is_empty())
         return {};
      ::string strUrl;
      strUrl.format("https://ca2.site/image/operating-system-kernel/{}/{}.png", size.cx, psummary->m_strKernel);
      return strUrl;
   }


   ::pixmap_pointer system::create_pixmap(const ::i32_size &size, ::enum_flag eflagCreate, ::i32 iGoodStride)
   {

      auto ppixmapNew = create_newø<::pixmap>();

      ppixmapNew->create_as_descriptor(size, eflagCreate, iGoodStride);

      return ppixmapNew;

   }



} // namespace acme


//CLASS_DECL_ACME::platform::system * system()
//{

// return g_psystem;

//}


//CLASS_DECL_ACME class ::plane_system * get_plane_system()
//{
//
//   return system();
//
////}
//
//
//CLASS_DECL_ACME string get_latest_deployment_number(const ::scoped_string & scopedstrBranch)
//{
//
//   return system()->get_latest_deployment_number(strBranch);
//
//}


//
//CLASS_DECL_ACME string __get_text(const ::scoped_string & scopedstr)
//{
//
//   return ::g_psystem->__get_text(str);
//
//}

//
//CLASS_DECL_ACME::platform::system * get_context_system()
//{
//
//   return g_psystem;
//
//}

//
//CLASS_DECL_ACME::platform::system * acme_system_init()
//{
//
//   g_psystem = ___new ::platform::system ();
//
//   return g_psystem;
//
//}


//CLASS_DECL_ACME void acme_system_term()
//{
//
//   ::acme::del(g_psystem);
//
//}


::i64 system_id_topic(::platform::system* psystem, ::i32 iId, ::i64 llWparam, ::i64 llLparam)
{

   if (!psystem)
   {

      return 0;

   }

   auto ll = psystem->call_id_topic((::enum_id) iId, llWparam, llLparam);
   
   return ll;

}


void node_will_finish_launching(::platform::system* psystem);

void node_did_finish_launching(::platform::system* psystem);


void system_on_open_untitled_file(::platform::system* psystem);


void system_on_open_file(::platform::system* psystem, const_char_pointer pszFile);


void node_will_finish_launching(::platform::system* psystem)
{

   if (!psystem)
   {

      return;

   }

   psystem->node_will_finish_launching();

}


void node_did_finish_launching(::platform::system* psystem)
{

   if (!psystem)
   {

      return;

   }

   psystem->node_did_finish_launching();

}


void system_on_open_untitled_file(::platform::system* psystem)
{

   if (!psystem)
   {

      return;

   }

   psystem->on_open_untitled_file();

}


void system_on_open_file(::platform::system* psystem, const_char_pointer pszFile)
{

   if (!psystem)
   {

      return;

   }

   psystem->on_open_file(pszFile);

}


//::pointer<::platform::system>platform_create_system(const ::scoped_string & scopedstrAppId)
//{
//
//   string strAppId(pszAppId);
//
//#if !defined(CUBE)
//
//   if (strAppId.has_character())
//   {
//
//      string strMessage;
//
//      string strLibrary = strAppId;
//
//      strLibrary.replace_with("_", "/");
//
//      strLibrary.replace_with("_", "-");
//
//      strLibrary.replace_with("_", ".");
//
//      auto plibrary = psystem->operating_system_library_open(strLibrary, strMessage);
//
//      if (!plibrary)
//      {
//
//         //{
//
//         //   //auto pfuture = __sync_future();
//
//         //   //message_box(strMessage, "Could not open required library. Want to give an yes/no answer insted of pression cancel?", e_message_box_icon_exclamation | e_message_box_yes_no_cancel, pfuture);
//
//         //   //pfuture->wait(10_s);
//
//         //   ::i32 iDialogResult = pfuture->m_var;
//
//         //   informationf("result " + as_string(iDialogResult));
//
//         //}
//
//         //throw ::exception(error_failed, strMessage + "\n\nCould not open required library.");
//
//         informationf("The application library for appid \"" + strAppId + "\" wasn't loaded.");
//
//      }
//
//   }
//
//#endif
//
//   auto pstaticsetup = ::system_setup::get_first(::system_setup::flag_system, "");
//
//   if (!pstaticsetup)
//   {
//
//      return nullptr;
//
//   }
//
//   auto pelement = pstaticsetup->create_particle();
//
//   if (!pelement)
//   {
//
//      return nullptr;
//
//   }
//
//   ::pointer<::platform::system>psystem = pelement;
//
//   if (!psystem)
//   {
//
//      return nullptr;
//
//   }
//
//   //psystem->m_strAppId = strAppId;
//
//   return ::transfer(psystem);
//
//}
//

CLASS_DECL_ACME task_pointer fork(::particle* pparticle, const ::procedure& procedure)
{

   return pparticle->system()->fork(procedure);

}

//CLASS_DECL_ACME ::acme::windowing::window *acme_windowing_window_from_HWND(void * pHWND)
//{
//
//
//   auto pacmewindowingwindow = ::system()->acme_windowing()->window_from_HWND(pHWND);
//
//   return pacmewindowingwindow;
//
//}
