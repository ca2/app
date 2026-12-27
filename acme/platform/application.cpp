//
// Created by camilo on 22/02/2022.
//
// app to application and back to acme namespace by camilo on 2022-09-17 18:54 <3ThomasBorregaardSorensen!!
#include "platform.h"
#include "application.h"
#include "startup_delay_debug.h"
#include "message.h"
#include "acme.h"
#include "application_menu.h"
#include "acme/exception/exit.h"
#include "acme/exception/interface_only.h"
#include "acme/filesystem/filesystem/directory_context.h"
#include "acme/filesystem/filesystem/directory_system.h"
#include "acme/filesystem/filesystem/file_system.h"
#include "acme/filesystem/filesystem/file_context.h"
#include "acme/filesystem/filesystem/file_system_options.h"
#include "acme/filesystem/filesystem/path_system.h"
#include "acme/handler/request.h"
#include "acme/operating_system/a_system_menu.h"
#include "acme/parallelization/synchronous_lock.h"
#include "acme/platform/node.h"
#include "acme/platform/platform_platform.h"
//#include "acme/handler/sequence.h"
#include "acme/platform/system.h"
#include "acme/platform/session.h"
#include "acme/prototype/geometry2d/size.h"
#include "acme/prototype/string/_str.h"
#include "acme/prototype/text/context.h"
#include "acme/nano/nano.h"
#include "acme/user/micro/message_box.h"
#include "acme/user/micro/user.h"
#include "acme/user/user/activation_token.h"
#include "acme/nano/graphics/icon.h"
#include "acme/windowing/windowing.h"
#include "acme/constant/id.h"
#include "operating_system/cpu_features.h"
#include "user/simple/dialog_box_line.h"

#ifdef WINDOWS_DESKTOP


#include "acme/_operating_system.h"


CLASS_DECL_ACME::file::path get_module_path(HMODULE hmodule);


#else


CLASS_DECL_ACME::file::path get_module_path();


#endif

CLASS_DECL_ACME string _001Concatenate(const ::scoped_string& scopedstr1, const ::scoped_string& scopedstrMid, const ::scoped_string& scopedstr2);

void _001TestSlashedPath();
void _001Test001(const ::scoped_string& scopedstr)
{

   ::string str;

   str = scopedstr;

   str += "123";

   ::debug() << str;

}


namespace platform
{


   application::application()
   {

      m_bIsService = false;
      //m_bUseCloudStorageForAppData = true;
      //use_gpu_swap_chain() = false;
      m_gpu.m_eoutputDraw2d = ::gpu::e_output_none;
      m_gpu.m_eoutputEngine = ::gpu::e_output_none;

      m_bUserApplication = true;


#ifdef _DEBUG
      ::i32 cx = 204;

//      _001Test001(::as_string(cx));

#endif
      //m_bTransferToContainer = true;
      //m_bTransferredToContainer = false;

      m_pfilesystemoptions = allocateø::filesystem::file_system_options();

      //m_bApplicationFirstRequest = true;

      //m_bPostedCommandLineFileOpen = false;


      _001TestSlashedPath();

      //if (!::platform::platform::s_pplatform->m_papplication)
      //{

      //   ::platform::platform::s_pplatform->m_papplication = this;

      //}

      //m_acme.m_papplication = this;
      //m_acme.m_papplication = this;

      m_pplatformapplication = this;
      // m_papexapplication = nullptr;
      // m_paquaapplication = nullptr;
      // m_pauraapplication = nullptr;
      // m_paxisapplication = nullptr;
      // m_pbaseapplication = nullptr;
      // m_pbredapplication = nullptr;
      // m_pcoreapplication = nullptr;
      
      //set_platform();


   }


   application::~application()
   {

      // m_papexapplication = nullptr;
      // m_paquaapplication = nullptr;
      // m_pauraapplication = nullptr;
      // m_paxisapplication = nullptr;
      // m_pbaseapplication = nullptr;
      // m_pbredapplication = nullptr;
      // m_pcoreapplication = nullptr;

      if (session() && session()->m_pcontext == this)
      {

         session()->m_pcontext = nullptr;

      }

      if (system() && system()->m_pcontext == this)
      {

         system()->m_pcontext = nullptr;

      }

      // if (m_pplatform && m_papplication == this)
      // {
      //
      //    m_papplication = nullptr;
      //
      // }

      /*   if (g_p == this)
       {

       m_pmain.release();

       ::acme::del(m_pmain);

       g_p = nullptr;



       }*/
       //   ::acme::finalize_system();

      //printf_line("platform::application destroyed");
      
   }


   void application::on_set_platform()
   {

      ::platform::context::on_set_platform();

      if (::is_null(system()->m_pcontext))
      {

         system()->m_pcontext = this;

      }

      __check_refdbg

      factory()->add_factory_item < ::platform::system >();

      __check_refdbg

      factory()->add_factory_item < ::platform::session >();

   }


   ::lresult application::handle_direct_id(const ::enum_id eid, ::wparam wparam, ::lparam lparam)
   {

      return 0;

   }


   void application::on_initialize_particle()
   {

      ::platform::context::on_initialize_particle();

      {

#include "deployment/build.h"

         m_strBuild = pszBuild;

      }

      if (m_strBuild.is_empty())
      {

         m_strBuild = "(unknown build version)";

      }


   }


   ::user::user * application::user()
   {

      return nullptr;

   }


   ::gpu::approach* application::get_gpu_approach()
   {

      if (!m_pgpuapproach)
      {

         create_gpu_approach();

      }

      return m_pgpuapproach;

   }
   
   
   ::gpu::approach* application::gpu_approach()
   {

      return m_pgpuapproach;

   }


   void application::create_gpu_approach()
   {


   }


//    ::file::path application::app_executable_path(const ::scoped_string & scopedstrPlatform, const ::scoped_string & scopedstrConfiguration)
//    {
//
// #ifdef WINDOWS
//
//       return stage("ca2 Store", scopedstrPlatform, scopedstrConfiguration) / "app.exe";
//
// #else
//
//       return stage("ca2 Store", scopedstrPlatform, scopedstrConfiguration) / "app";
//
// #endif
//
//    }
//
//
//    ::file::path application::app_app_admin_executable_path(const ::scoped_string & scopedstrPlatform, const ::scoped_string & scopedstrConfiguration)
//    {
//
//       return stage("ca2 Store", scopedstrPlatform, scopedstrConfiguration) / "app_app_admin.exe";
//
//    }
//
//
//    ::file::path application::app_app_nest_executable_path(const ::scoped_string & scopedstrPlatform, const ::scoped_string & scopedstrConfiguration)
//    {
//
//       return stage("ca2 Store", scopedstrPlatform, scopedstrConfiguration) / "app_app_nest.exe";
//
//    }
//
//
//    ::file::path application::app_app_executable_path(const ::scoped_string & scopedstrPlatform, const ::scoped_string & scopedstrConfiguration)
//    {
//
// #ifdef WINDOWS
//
//       return stage("ca2 Store", scopedstrPlatform, scopedstrConfiguration) / "app_app.exe";
//
// #else
//
//       return stage("ca2 Store", scopedstrPlatform, scopedstrConfiguration) / "app_app";
//
// #endif
//
//    }

   ::file::path application::local_appdata()
   {

      return directory_system()->local() / m_strAppId;

   }


   ::file::path application::appdata()
   {

      return directory_system()->roaming() / m_strAppId;

   }


//   ::file::path application::local_app_matter()
//   {
//
//      critical_section_lock synchronouslock(&m_criticalsectionLazyPaths);
//
//      if (!m_bLocalAppMatterFolderCalculated)
//      {
//
//#if defined(__APPLE__) || defined(_DEBUG) || defined(__ANDROID__) || defined(UNIVERSAL_WINDOWS)
//         if (is(application()->side_get_matter_path("app/_matter/main")))
//         {
//
//            m_pathLocalAppMatterFolder = application()->side_get_matter_path("");
//
//         }
//         else
//#endif
//         {
//
//            m_pathLocalAppMatterFolder = system()->local_get_matter_path();
//
//         }
//
//         m_bLocalAppMatterFolderCalculated = true;
//
//      }
//
//      return m_pathLocalAppMatterFolder;
//
//   }



   ::file::path application::machine_event_file_path()
   {

      return appdata() / "machine/happening/machine_event.bin";

   }




//
//   ::pointer<::message_box_payload> application::send_message_box(const ::scoped_string & scopedstrMessage,
//                                               const ::scoped_string & scopedstrTitle,
//                                               const ::user::e_message_box & emessagebox,
//                                               const ::scoped_string & scopedstrDetails,
//                                               ::nano::graphics::icon * picon)
//   {
//
//      auto pmessageboxpayload =
//         __initialize_new ::message_box_payload(scopedstrMessage, scopedstrTitle, emessagebox, scopedstrDetails, picon);
//
//      auto pmanualresetevent = create_newø<manual_reset_happening>();
//
//      pmessageboxpayload->m_functionOnMessageBoxResult =
//         [this, pmessageboxpayload, pmanualresetevent](message_box_payload *pmessageboxpayloadOnResult)
//      {
//         if (pmessageboxpayloadOnResult != pmessageboxpayload)
//         {
//
//            throw ::exception(error_wrong_state);
//         }
//         pmanualresetevent->set_happening();
//      };
//
//      post(pmessageboxpayload);
//
//      pmanualresetevent->wait();
//
//      return pmessageboxpayload;
//
//      
//
//      /*auto predicate = [this](::message_box_payload *)
//      {
//         post_message_box(scopedstrMessage, scopedstrTitle, functionOnResult, emessagebox, scopedstrDetails, picon);
//      }*/
//
//}
//
//
//      ::pointer<::message_box_payload> application::send_message_box(const ::exception & exception,
//         const ::scoped_string &scopedstrMessage,
//                                                               const ::scoped_string &scopedstrTitle,
//                                                               const ::user::e_message_box &emessagebox,
//                                                               const ::scoped_string &scopedstrDetails,
//                                                               ::nano::graphics::icon *picon)
//{
//
//   auto pmessageboxpayload =
//      __initialize_new ::message_box_payload(exception, scopedstrMessage, scopedstrTitle, emessagebox, scopedstrDetails, picon);
//
//   auto pmanualresetevent = create_newø<manual_reset_happening>();
//
//   pmessageboxpayload->m_functionOnMessageBoxResult =
//      [this, pmessageboxpayload, pmanualresetevent](message_box_payload *pmessageboxpayloadOnResult)
//   {
//      if (pmessageboxpayloadOnResult != pmessageboxpayload)
//      {
//
//         throw ::exception(error_wrong_state);
//      }
//      pmanualresetevent->set_happening();
//   };
//
//   post(pmessageboxpayload);
//
//   pmanualresetevent->wait();
//
//   return pmessageboxpayload;
//
//
//   /*auto predicate = [this](::message_box_payload *)
//   {
//      post_message_box(scopedstrMessage, scopedstrTitle, functionOnResult, emessagebox, scopedstrDetails, picon);
//   }*/
//}
//
//
//   void application::post_message_box(const ::scoped_string &scopedstrMessage,
//                                           const ::scoped_string &scopedstrTitle,
//                                           const ::user::e_message_box &emessagebox,
//                                           const ::function<void(::message_box_payload *)> & functionOnResult,
//                                           const ::scoped_string &scopedstrDetails, ::nano::graphics::icon *picon)
//   {
//
//   //   m_papplication->post_message_box_payload(scopedstrMessage, scopedstrTitle, emessagebox, functionOnResult,
//   //                                            scopedstrDetails, picon);
//      auto pmessageboxpayload =
//         __initialize_new ::message_box_payload(scopedstrMessage, scopedstrTitle, emessagebox, scopedstrDetails, picon);
//
//      pmessageboxpayload->m_functionOnMessageBoxResult = functionOnResult;
//
//      post(pmessageboxpayload);
//
//
//
//   }


//   void application::run_message_box(::message_box_payload * pmessageboxpayload)
//   {
//
//      auto pmicromessagebox = create_newø<::micro::message_box>();
//
//      //pmicromessagebox->m_pdialog = pmessageboxpayload;
//
//      system()->do_graphics_factory();
//
//      pmicromessagebox->show_modal(pmessageboxpayload);
//
//   }


   //void application::post_message_box_payload(::message_box_payload *pmessageboxpayload) 
   //{
   //
   //   ::system()->micro_user()->post_message_box_payload(pmessageboxpayload);
   //
   //}


   //::i32 application::application_main()
   //{

   //   implement_application();

   //   return m_iExitCode;

   //}


   //void application::initialize(::particle* pparticle)
   //{

   //   ::task::initialize(pparticle);

   //}


   //void application::start_application(::request* prequest)
// void application::start_application()
//    {
//
//
//       //bool application::start_application(::request * prequest)
//       //{
//    branch_synchronously();
//
// //      if(prequest && prequest->m_bPreferSync)
// //      {
// //
// //         branch_synchronously();
// //
// //         request(prequest);
// //
// //      }
// //      else
// //      {
// //
// //         branch();
// //
// //         if (::is_set(prequest))
// //         {
// //
// //            post_request(prequest);
// //
// //         }
// //
// //      }
// //
// //      //return true;
// //
// //      //   ;;;
// //      //}
//
//    }


   ::application_menu * application::application_menu()
   {

      if (defer_construct_newø(m_papplicationmenu))
      {

         m_papplicationmenu->m_strName = application_title();

         m_papplicationmenu->m_bPopup = true;

         on_update_application_menu();

      }

      return m_papplicationmenu;

   }


   void application::on_update_application_menu()
   {

      auto papplicationmenu = application_menu();

      papplicationmenu->erase_all();

      using namespace ::apex;

      {

         auto ppopupApp = papplicationmenu->defer_add_popup(application_title());

         //pmenuMain->add(pmenuApp);

         ppopupApp->defer_add_item("About " + application_title(), "show_about_box", "", "");

         ppopupApp->add_separator();

         ppopupApp->defer_add_item("Quit " + application_title(), "try_close_application", "", "");

      }

      //      {
      //
      //         auto ppopupView = papplicationmenu->popup("View");
      //
      //         //ppopupView->add(pmenuView);
      //
      //         ppopupView->item("Transparent Frame", "transparent_frame", "", "");
      //
      //      }
      //
      //      //applicationmenu().add_item(i++, _("Transparent Frame"), "transparent_frame");
      //
      ////      applicationmenu()->add_item(i++, "About " + m_strAppName, "show_about", "", "Show About");
      ////
      ////      applicationmenu()->add_item(i++, "Transparent Frame", "transparent_frame", "Ctrl+Shift+T", "Toggle Transparent Frame");

      application_menu_update();

   }


   //void application::on_initialize_application()
   //{

   //}

   //::factory::factory_pointer& application::factory()
   //{

   //   return this->::system()->factory();

   //}


   void application::initialize_application()
   {

      STARTUP_DELAY_TRACE_EVENT("startup: platform::application::initialize_application: before set_platform()");
      set_platform();
      STARTUP_DELAY_TRACE_EVENT("startup: platform::application::initialize_application: after set_platform()");

      // if (m_papplication == nullptr)
      // {
      //
      //    m_papplication = this;
      //
      //    defer_initialize_platform();
      //
      // }
      //
      // if (!m_psystem)
      // {
      //
      //    m_psystem = m_psystem;
      //
      // }

   }


#if REFERENCING_DEBUGGING


   void application::on_after_construct(::reference_referer* preferer)
   {


      m_prefererCreation = preferer;


      ::subparticle::on_after_construct(preferer);


   }


#endif


   void application::_001PostTryCloseApplication()
   {

      if (!::system()->is_console())
      {

         //system()->acme_windowing()->windowing_system_post_quit();

//         main_post([this]()
            {

  //             post([this]()
                  {

                     set_finish();

               }
                     //);

         }
               //);

      }

   }


   void application::application_on_status(::e_status estatus, ::particle* pparticle, ::i64 hi, void* p)
   {

      if (estatus == error_icloud_not_available)
      {

         if (!m_bGUIReady)
         {

            auto pusermessage = create_newø < user_message >();

            pusermessage->m_estatus = estatus;

            pusermessage->m_pparticle = pparticle;

            pusermessage->m_hi = hi;

            pusermessage->m_p = p;

            m_usermessagea.add_unique(pusermessage);

         }
         else
         {

            on_error_icloud_not_available(pparticle, hi, p);

         }

      }

   }


   void application::on_error_icloud_not_available(::particle* pparticle, ::i64 hi, void* p)
   {

      ::function < void(const ::atom& atom) > function;

      auto pmessagebox = createø < ::user_interface::message_box >();
      pmessagebox->initialize_message_box(
         "Application needs iCloud and it is not Available",
         "iCloud is not Available.",
         ::user::e_message_box_ok | ::user::e_message_box_icon_exclamation);

      pmessagebox->display(e_display_normal, {});

      pmessagebox->wait_for_dialog_response();

   }


   //void application::on_application_system_start()
   //{



   //}


   ::i32 application::application_main()
   {

      __check_refdbg

      initialize_application();

      __check_refdbg

      //output_debug_string("platform::application implement_application\n");

      ::e_status estatus = error_failed;

      ::e_status estatusEnd = error_failed;

      string strAppId;

      if (!::system()->is_console())
      {

         strAppId = m_strAppId;

      }

      if(m_strAppId.has_character())
      {

         string strPrgName = m_strAppId;

         strPrgName.replace_with(".", "/");

         strPrgName.replace_with("-", "_");

         m_strProgName = "com." + strPrgName;

      }

      //main.m_bAudio = main_hold_base::is_audio_enabled();

      //auto pfactoryitem = this->::system()->m_pfactory->get_factory_item<::platform::system>();

      //::pointer<::platform::system> psystem = pfactoryitem->create_particle();

      // ::set_task(m_psystem);

      //information() << "acme implement_application system_construct";

      //information() << "acme implement_application create_os_node";

      //m_psystem->create_os_node();

      //auto pnode = m_psystem->node();

      system()->application_main(this);

      //pnode->start_application(pnode, psystem);

      //         if (m_iExitCode == 0 && m_iExitCode != 0)
      //         {
      //
      //            m_iExitCode = m_iExitCode;
      //
      //         //}
      //
      //         }

      //auto psystem = platform_create_system(strAppId);

      /*estatus =*/

      //if (!estatus)
      //{

      //   return estatus;

      //}

      /*estatus = */ //psystem->__task_init();

      //if (!estatus)
      //{

      //   return estatus;

      //}


      //return estatus;

      //}

      return m_iExitCode;

   }


   void application::initialize_application_flags()
   {

      if (m_bVerbose.undefined())
      {

         m_bVerbose = true;

      }

      if (m_bDraw2d.undefined())
      {

         m_bDraw2d = !::system()->is_console();

      }

      if (m_bWriteText.undefined())
      {

         m_bWriteText = m_bDraw2d;

      }

      if (m_bUser.undefined())
      {

         m_bUser = !::system()->is_console();

      }

      if (m_bUserEx.undefined())
      {

         m_bUserEx = !::system()->is_console();

      }

      if (m_bImaging.undefined())
      {

         m_bImaging = !::system()->is_console();

      }

//      if (m_bCrypto.undefined())
//      {
//
//         m_bCrypto = !::system()->is_console();
//
//      }

      if (m_bResource.undefined())
      {

         m_bResource = !system()->m_bConsole;

         //m_bResource = true;

      }

#ifdef WINDOWS_DESKTOP

      if (m_bGdiplus.undefined())
      {

         m_bGdiplus = !::system()->is_console();

      }

#endif

#if defined(LINUX)

      if (m_bGtkApp.undefined())
      {

         m_bGtkApp = !::system()->is_console();

      }

#endif

      if (m_bShowApplicationInformation.undefined())
      {

         m_bShowApplicationInformation = false;

      }

      if (::system()->is_console())
      {

         if (m_bSession.undefined())
         {

            m_bSession = false;

         }

      }
      else // !is_console()
      {

         if (m_bSession.undefined())
         {

            m_bSession = true;

         }

      }

      //string strAppId = application()->m_strAppId;

   }



   //bool application::is_application() const
   //{

   //   return true;

   //}


   //bool application::is_system() const
   //{

   //   return false;

   //}


   //bool application::is_session() const
   //{

   //   return true;

   //}


   bool application::is_service() const
   {

      return false;

   }


   bool application::is_user_service() const
   {

      return false;

   }


   bool application::can_exit_application()
   {

      return true;

   }


   ::file::path application::get_module_path()
   {

      _synchronous_lock synchronouslock(synchronization(), DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);

      if (!m_bModulePath)
      {

#ifdef WINDOWS_DESKTOP

         m_pathModule = ::get_module_path((HMODULE)system()->m_hinstanceThis);

#elif defined(__ANDROID__)

         m_pathModule.empty();

#else

         //throw ::exception(todo);
         //m_pathModule = file_system()->module();
         m_pathModule = ::get_module_path();

#endif

         m_bModulePath = true;

      }

      return m_pathModule;

   }


   ::file::path application::get_module_folder()
   {

      _synchronous_lock synchronizationlock(synchronization(), DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);

      if (!m_bModuleFolder)
      {

         m_pathModuleFolder = get_module_path().folder();

         m_bModuleFolder = true;

      }

      return m_pathModuleFolder;

   }


   ::string application::app_name()
   {

      ::string strAppName;

      if (m_strAppName.has_character())
      {

         strAppName = m_strAppName;

      }
      else
      {

         string strAppIdUnderscore = m_strAppId;

         strAppIdUnderscore.find_replace("/", "_");

         strAppIdUnderscore.find_replace("-", "_");

         strAppName = strAppIdUnderscore;

      }

      return strAppName;

   }


   //::string node::app_name()
   //{




   //}


   ::string application::app_root()
   {

      auto iFind = m_strAppId.find_index('/');

      if (iFind < 0)
      {

         return{};

      }

      return m_strAppId.left(iFind);

   }


   ::request * application::get_command_line_request()
   {

      if(!m_prequestCommandLine)
      {

         //if (m_bCommandLineProcessed)
         //{

         //   return;

         //}

         //m_bCommandLineProcessed = true;

         //m_papplication->post(
         //   [this]()
         //   {
         //      m_papplication->process_command_line_options();
         //   });

         auto psystem = system();

         auto papplication = psystem;

         auto strCommandLineSystemNative = psystem->m_strCommandLineSystemNative;

         strCommandLineSystemNative.trim();

         ::payload payloadFile;

         ::string strAppId = m_strAppId;

         ::string strApp;

         ::property_set setRequest;

         if (strCommandLineSystemNative.has_character())
         {

            information() << "system::defer_post_initial_request command line: \"" << strCommandLineSystemNative << "\"";

            setRequest._008ParseCommandFork(strCommandLineSystemNative, payloadFile, strApp);

         }
         else if (psystem->m_argc > 0 && psystem->m_args)
         {

            strApp = psystem->m_args[0];

            ::string_array_base straFiles;

            for (::i32 iArgument = 1; iArgument < psystem->m_argc;)
            {

               auto iArgumentBefore = iArgument;

               if (node()->defer_consume_main_arguments(psystem->m_argc, psystem->m_args, iArgument) &&
                   iArgument > iArgumentBefore)
               {

                  continue;

               }

               if (papplication->defer_consume_main_arguments(psystem->m_argc, psystem->m_args, iArgument) &&
                   iArgument > iArgumentBefore)
               {

                  continue;

               }

               ::string strArgument = psystem->m_args[iArgument];

               if (strArgument.begins("-"))
               {

                  setRequest._008AddArgument(strArgument);

               }
               else
               {

                  straFiles.add(strArgument);

               }

               iArgument++;

            }

            if (straFiles.has_elements())
            {

               if (straFiles.size() == 1)
               {

                  payloadFile = straFiles[0];

               }
               else
               {

                  payloadFile.string_array_reference() = straFiles;

               }

            }

         }

         auto prequestCommandLine = create_newø<::request>();

         if (payloadFile.is_empty())
         {

            prequestCommandLine->m_ecommand = e_command_none;

         }
         else
         {

            prequestCommandLine->m_ecommand = e_command_file_open;

            prequestCommandLine->m_payloadFile = payloadFile;

            ///papplication->property_set().merge(prequest->property_set());

         }

         prequestCommandLine->property_set().merge(setRequest);

         payload("command_line_arg0") = strApp;

         prequestCommandLine->m_strAppId = strAppId;

         prequestCommandLine->m_bPreferSync = true;

         //m_bPostedApplicationDefaultStartOrFileOpenRequest = true;

         // call_request(prequest);

         //m_prequestApplicationStartFileOpen = prequest;

         m_prequestCommandLine = prequestCommandLine;

      }

      return m_prequestCommandLine;

      //return m_prequestApplicationStartFileOpen;

   }


   void application::post_request(::request * prequest)
   {

      ::platform::context::post_request(prequest);

   //   STARTUP_DELAY_TRACE_SCOPE_IF("platform::application::post_request", prequest && prequest->m_strAppId == "app/app");

   //   _post_request(prequest);

   //   //if (!m_bCommandLineProcessed)
   //   //{

   //   //   //m_bPostedApplicationFirstRequest = true;

   //   //   //{

   //   //   //   auto prequestStartApplication = create_newø<::request>();

   //   //   //   prequestStartApplication->m_ecommand = e_command_start_application;

   //   //   //   prequestStartApplication->m_strAppId = m_strAppId;

   //   //   //   m_psystem->_post_request(prequestStartApplication);

   //   //   //}

   //   //   defer_process_command_line();

   //   //   if (m_prequestCommandLine)
   //   //   {

   //   //       m_psystem->_post_request(m_prequestCommandLine);

   //   //   }

   //   //   // //on_application_activate();
   //   //   //
   //   //   // if (m_prequestCommandLine)
   //   //   // {
   //   //   //
   //   //   //    m_psystem->_post_request(m_prequestCommandLine);
   //   //   //
   //   //   //    if (prequest)
   //   //   //    {
   //   //   //
   //   //   //       m_psystem->_post_request(prequest);
   //   //   //
   //   //   //    }
   //   //   //
   //   //   // }
   //   //   // else
   //   //   // {
   //   //   //
   //   //   //
   //   //   // }
   //   //   //
   //   //   // //    if (!prequest->m_payloadFile.is_empty())
   //   //   // //    {
   //   //   // //
   //   //   // //       prequest->m_ecommand = e_command_file_open;
   //   //   // //
   //   //   // //       property_set().merge(prequest->property_set());
   //   //   // //
   //   //   // //       post_request(prequest);
   //   //   // //
   //   //   // //    }
   //   //   // //
   //   //   // // }
   //   //   // // else
   //   //   // // {
   //   //   // //
   //   //   // //    auto prequestDefaultStart = create_newø<::request>();
   //   //   // //
   //   //   // //    prequestDefaultStart->m_ecommand = e_command_default_start;
   //   //   // //
   //   //   // //    post_request(prequestDefaultStart);
   //   //   // //
   //   //   // // }
   //   //   // //
   //   //}

   //   //if (prequest)
   //   //{

   //   //   _post_request(prequest);

   //   //}


   }



   //   void application::process_command_line_options_2025()
   //{

   //   if (!m_bPostedCommandLineFileOpen)
   //   {

   //      m_bPostedCommandLineFileOpen = true;

   //      auto prequest = application_start_file_open_request();

   //      // auto prequest = m_prequestApplicationStartFileOpen;

   //      // auto prequest = create_newø<::request>();

   //      // auto strCommandLine = this->command_line();

   //      // strCommandLine.trim();

   //      // prequest->m_strAppId = application()->m_strAppId;

   //      //::string strApp;

   //      // if (strCommandLine.has_character())
   //      //{

   //      //   information() << "system::defer_post_initial_request ***strCommandLine*** : ***" << strCommandLine <<
   //      //   "***";

   //      //   prequest->m_strCommandLine = strCommandLine;

   //      //   prequest->property_set()._008ParseCommandFork(
   //      //      strCommandLine,
   //      //      prequest->m_payloadFile,
   //      //      strApp);

   //      //}
   //      // else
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

   //            property_set().merge(prequest->property_set());

   //            post_request(prequest);
   //         }
   //      }
   //   }
   //}



   ::string application::application_title()
   {

      auto textAppTitle = m_textAppTitle;

      string strAppTitle;

      if (textAppTitle.get_text().has_character())
      {

         strAppTitle = textAppTitle.get_text();

      }
      else
      {

         string_array_base stra;

         stra.explode("/", m_strAppId);

         strAppTitle = stra.slice(1).implode(" ");

         strAppTitle.replace_with(" ", "_");

         strAppTitle.replace_with(" ", "-");

         strAppTitle.replace_with(" ", ".");

      }

      return strAppTitle;

   }



   ::string application::application_name()
   {

      auto textAppName = m_textAppName;

      string strAppName;

      if (textAppName.get_text().has_character())
      {

         strAppName = textAppName.get_text();

      }
      else
      {

         string_array_base stra;

         stra.explode("/", m_strAppId);

         strAppName = stra.slice(1).implode(" ");

         strAppName.replace_with(" ", "_");

         strAppName.replace_with(" ", "-");

         strAppName.replace_with(" ", ".");

      }

      return strAppName;

   }


   //#ifdef WINDOWS
   //
   //
   //   void application::get_arguments_from_command_line()
   //   {
   //
   //      m_argc = __argc;
   //
   //      m_argv = __argv;
   //
   //      m_envp = *__p__environ();
   //
   //      m_wargv = __wargv;
   //
   //      m_wenvp = *__p__wenviron();
   //
   //      m_strCommandLine = ::GetCommandLineW();
   //
   //   }
   //
   //
   //#else
   //
   //
   //   void application::set_args(::i32 argc, char_pointer argv[], char_pointer envp[])
   //   {
   //
   //      m_argc = argc;
   //
   //      m_argv = argv;
   //
   //      m_envp = envp;
   //
   //   }
   //
   //
   //#endif


   //::i32 application::__implement()
   //{

   //   return main_loop();

   //}


   //::i32 application::main_loop()
   //{

   //   //__main(this);

   //   return m_iExitCode;

   //}
   void application::main()
   {

      ::task::main();

   }

   void application::init1()
   {


      initialize_context_1();


   }


   void application::init2()
   {


   }


   void application::init3()
   {

      string strFolder = m_strAppName;

      strFolder.replace_with("_", ".");
      strFolder.replace_with("-", "::");
      strFolder.replace_with("_", ":");

      m_strRelativeFolder = strFolder;

   }


   void application::init()
   {

      //if (!system()->m_bConsole)
      //{
//            application_menu();
  //    }

   }


   void application::prepare_application()
   {

      if(is_sandboxed())
      {

         m_euserexperience = e_user_experience_focus;

      }
      else
      {

         m_euserexperience = e_user_experience_desktop;

      }

      if (!is_task_set2())
      {

         branch_synchronously();

      }

      bool bOk = false;

      send([this, &bOk]()
      {
      
         on_prepare_application();

         on_after_prepare_application();

         bOk = true;

      });

      if (!bOk)
      {
         
         throw ::exception(error_failed);

      }

   }
   
   
   void application::on_prepare_application()
   {


      node()->on_prepare_application(this);


   }
         
   
   void application::on_after_prepare_application()
   {


   }



   void application::application_menu_update()
   {

   //#ifdef LINUX
   //
   //      auto psystem = system();
   //
   //      if (application()->m_bGtkApp)
   //      {
   //
   //         auto pnode = psystem->node();
   //
   //         if (pnode)
   //         {
   //
   //            pnode->set_application_menu(m_pappmenu, this);
   //
   //         }
   //
   //      }
   //
   //#else
   //
      system()->acme_windowing()->application_handle(id_application_menu_update, nullptr);
   //
   //#endif

   }


   void application::init_instance()
   {

      node()->add_application_capability(m_eapplicationcapabilitya);

   }


   //void application::init_task()
   //{

   //   ::task::init_task();

   //   //try
   //   //{

   //   //   pre_run();
   //   //   //{

   //   //   //   return false;

   //   //   //}

   //   //}
   //   //catch (const ::exception& e)
   //   //{

   //   //   informationf("application::init_task exception!!");

   //   //   handle_exception(e);

   //   //   session()->set_finish();

   //   //   throw e;

   //   //}
   //   //catch (...)
   //   //{

   //   //   //      return false;

   //   //   throw ::exception(error_exception);

   //   //}

   //   //return true;

   //}


   //void application::term_task()
   //{

   //   debug() << "::platform::applicationterm_task";

   //   ping();

   //   //try
   //   //{

   //   //   pos_run();

   //   //}
   //   //catch (...)
   //   //{

   //   //}

   //   ::task::term_task();

   //}


   void application::user_confirm_close_application()
   {

      auto pmessagebox = message_box("Are you sure you want to close application?", nullptr, ::user::e_message_box_yes_no);
      
      pmessagebox->message_box_response_callback()=                      [this](::user_interface::message_box * pmessagebox)
                       {
                          if (pmessagebox->get_dialog_response() == e_dialog_result_yes)
                          {

                             //auto papp = get_app();

                             //papp->_001PostTryCloseApplication();

                             //papp->_001PostTryCloseApplication();
                             try_close_application();
                          }
                          else if (pmessagebox->get_dialog_response() == e_dialog_result_cancel)
                          {
                          }
                       }

      ;
      
      pmessagebox->display(e_display_normal, {});
   
      //auto pmessageboxpayload = __initialize_new ::message_box_payload("Are you sure you want to close application?", nullptr, ::user::e_message_box_yes_no);

      //pmessageboxpayload->m_functionOnDialogResult = [this](const ::payload & payloadResult)
      //   {

      //      if (payloadResult == e_dialog_result_yes)
      //      {

      //         auto papp = get_app();

      //         papp->_001PostTryCloseApplication();

      //      }
      //      else if (payloadResult == e_dialog_result_cancel)
      //      {

      //      }

      //   };

      //post(pmessageboxpayload);

   }


   bool application::has_capability(enum_application_capability ecapability) const
   {

      return m_eapplicationcapabilitya.contains(ecapability);

   }


   void application::add_capability(enum_application_capability ecapability)
   {

      m_eapplicationcapabilitya.add_unique(ecapability);

   }


   //
   //class ::main main(argc, argv, envp);
   //
   //__main(main);
   //
   //class ::main main(argc, argv, envp);
   //
   //__main(main);


   bool application::handle_call(::payload& payload, const ::scoped_string & scopedstrObject, const ::scoped_string & scopedstrMember, ::property_set& propertyset)
   {

      if (scopedstrObject == "application")
      {

         return handle_application_call(payload, scopedstrMember, propertyset);

      }

      return false;

   }


   bool application::handle_application_call(::payload& payload, const ::scoped_string & scopedstrMember, ::property_set& propertyset)
   {

      return false;

   }


   //::file::path application::cloud_app_folder()
   //{

   //   return directory()->cloud_app(m_strAppId);

   //}


   //::file::path application::get_app_localconfig_folder()
   //{

   //   ::file::path pathFolder;

   //   if (m_bUseCloudStorageForAppData)
   //   {

   //      pathFolder = "cloud-app://";

   //   }
   //   else
   //   {

   //      pathFolder = directory_system()->application_app_data_path(m_strAppId);

   //   }

   //   if (m_bUseComputerNameInAppLocalConfigFolder)
   //   {

   //      auto strComputerName = node()->get_computer_name();

   //      pathFolder /= strComputerName;

   //   }

   //   return pathFolder;

   //}


   ::property_set application::local_ini(const ::scoped_string& scopedstrIniName)
   {

      ::string strIniName(scopedstrIniName);

      if (strIniName.is_empty())
      {

         strIniName = "this";

      }

      ::string strIniFileName;

      strIniFileName = strIniName + ".ini";

      ::file::path pathFolder("app-data://");

      auto pathIni = pathFolder / strIniFileName;

      auto set = file()->get_ini(pathIni);

      return ::transfer(set);

   }


   ::property_set application::cloud_ini(const ::scoped_string& scopedstrIniName)
   {

      ::string strIniName(scopedstrIniName);

      if (strIniName.is_empty())
      {

         strIniName = "this";

      }

      ::string strIniFileName;

      strIniFileName = strIniName + ".ini";

      ::file::path pathFolder("cloud-app://");

      auto pathIni = pathFolder / strIniFileName;

      auto set = file()->get_ini(pathIni);

      return ::transfer(set);

   }


#ifdef _DEBUG


   ::i64 application::increment_reference_count()
   {

      return ::platform::context::increment_reference_count();

   }
   
   
   ::i64 application::decrement_reference_count()
   {

      return ::platform::context::decrement_reference_count();

   }

#endif

   ::release_time_for_project application::release_time()
   {

      return ::system()->as_release_time_for_project("(not set)");

   }


   string application::get_visual_studio_build()
   {

      ::file::path path = directory_system()->roaming() / "programming/vs_build.txt";

      string strBuild = file_system()->as_string(path);

      strBuild.trim();

      return strBuild;

   }


   ::string application::get_application_name()
   {

      return m_strAppName;

   }


   void application::on_application_message(::platform::message * pmessage)
   {

      auto emessage = pmessage->m_emessage;

      if(emessage == ::e_message_request_uri)
      {

         ::string strUri = pmessage->m_memory.get_string();

         system()->post([this, strUri]()
                        {

                           system()->handle_uri(strUri);

                        });

      }
      else if (emessage == ::e_message_open_file_request)
      {

         auto prequest = create_newø <::request>();

         ::string strUri = pmessage->m_memory.get_string();

         prequest->m_payloadFile = strUri;

         prequest->m_ecommand = ::e_command_file_open;

         this->post_request(prequest);

      }


   }


   void application::set_locale(const scoped_string& scopedstrLocale, const ::action_context& context)
   {

      string strLocale(scopedstrLocale);


      strLocale.trim();

      m_strLocale = strLocale;

      on_set_locale(m_strLocale, context);

   }


   void application::set_schema(const ::scoped_string& scopedstrSchema, const ::action_context& context)
   {

      string strSchema(scopedstrSchema);

      strSchema.trim();

      m_strSchema = strSchema;

      on_set_schema(m_strSchema, context);

   }


   void application::on_set_locale(const ::scoped_string& scopedstrLocale, const ::action_context& context)
   {

      __UNREFERENCED_PARAMETER(scopedstrLocale);
      __UNREFERENCED_PARAMETER(context);

      //psystem->appa_load_string_table();
   }


   void application::on_set_schema(const ::scoped_string& scopedstrSchema, const ::action_context& context)
   {

      __UNREFERENCED_PARAMETER(scopedstrSchema);
      __UNREFERENCED_PARAMETER(context);

      //psystem->appa_load_string_table();
   }


   string application::get_locale_schema_dir()
   {

      return _001Concatenate(get_locale(), "/", get_schema());

   }


   string application::get_locale_schema_dir(const ::scoped_string& scopedstrLocale)
   {

      return _001Concatenate(scopedstrLocale.is_empty() ? get_locale() : ::string(scopedstrLocale), "/", get_schema());

   }


   void application::matter_locator_locale_schema_matter(string_array_base& stra, const string_array_base& straMatterLocator, const ::scoped_string& scopedstrLocale, const ::scoped_string& scopedstrSchema)
   {

      if (scopedstrLocale.is_empty() || scopedstrSchema.is_empty())
      {

         return;

      }

      for (auto& strMatterLocator : straMatterLocator)
      {

         string strLs = path_system()->get_locale_schema_dir(scopedstrLocale, scopedstrSchema);

         stra.add_unique(::file::path(strMatterLocator) / strLs);

      }

   }


   void application::locale_schema_matter(string_array_base& stra, const string_array_base& straMatterLocator, const ::scoped_string& scopedstrLocale, const ::scoped_string& scopedstrSchema)
   {

      if (straMatterLocator.has_elements())
      {

         stra.add_unique(::file::path(straMatterLocator.first()) / path_system()->get_locale_schema_dir("map_base", "map_base"));

      }

      matter_locator_locale_schema_matter(stra, straMatterLocator, scopedstrLocale, scopedstrSchema);

      if (m_bSession)
      {

         auto psession = session();

         auto ptextcontext = psession->text_context();

         for (::i32 i = 0; i < ptextcontext->localeschema()->m_straLocale.get_count(); i++)
         {

            auto strLocale = ptextcontext->localeschema()->m_straLocale[i];

            auto strSchema = ptextcontext->localeschema()->m_straSchema[i];

            matter_locator_locale_schema_matter(stra, straMatterLocator, strLocale, strSchema);

         }

      }

      matter_locator_locale_schema_matter(stra, straMatterLocator, "en", "en");

      matter_locator_locale_schema_matter(stra, straMatterLocator, "_std", "_std");

      if (straMatterLocator.has_elements())
      {

         stra.add_unique(::file::path(straMatterLocator.first()) / path_system()->get_locale_schema_dir("404", "404"));

      }

   }


   ::file::path application::app_time()
   {

      return local_appdata() / "_time";

   }


   ::file::path application::app_time_unique(const ::scoped_string& scopedstrName, const ::scoped_string& scopedstrExtension)
   {

      string strTempDir = app_time();

      if (!string_ends(strTempDir, "\\") && !string_ends(strTempDir, "/"))
      {

         strTempDir += "\\";

      }

      string str;

      ::i8 buf[30];

      for (::i32 i = 0; i < 1000; i++)
      {

         sprintf(buf, "%d", i);

         str = strTempDir;
         str += scopedstrName;
         str += "-";
         str += buf;
         str += ".";
         str += scopedstrExtension;

         if (!file_system()->exists(str))
         {

            return str;

         }

      }

      return "";

   }

   void application::fill_locale_schema(::text::international::locale_schema& localeschema, const ::scoped_string& scopedstrLocale, const ::scoped_string& scopedstrSchema)
   {

      localeschema.m_straLocale.erase_all();
      localeschema.m_straSchema.erase_all();


      string strLocale(scopedstrLocale);
      string strSchema(scopedstrSchema);


      localeschema.m_strLocale = scopedstrLocale;
      localeschema.m_strSchema = scopedstrSchema;


      localeschema.add_locale_variant(strLocale, strSchema);
      localeschema.add_locale_variant(get_locale(), strSchema);
      localeschema.add_locale_variant("std", strSchema);
      localeschema.add_locale_variant("en", strSchema);

      localeschema.destroy();

   }


   void application::fill_locale_schema(::text::international::locale_schema& localeschema)
   {


      localeschema.m_straLocale.erase_all();
      localeschema.m_straSchema.erase_all();


      //localeschema.m_bAddAlternateStyle = true;


      string_array_base straLocale;
      string_array_base straSchema;

      straLocale.add(get_locale());
      straSchema.add(get_schema());


      string_array_base stra;

      stra = payload("locale").as_string_array();

      stra.case_insensitive_erase("_std");

      straLocale.append_unique(payload("locale").as_string_array());

      stra.empty();

      stra = payload("schema").as_string_array();

      stra.case_insensitive_erase("_std");

      straSchema.append_unique(payload("schema").as_string_array());

      localeschema.m_strLocale = straLocale[0];
      localeschema.m_strSchema = straSchema[0];

      for (::collection::index iLocale = 0; iLocale < straLocale.get_count(); iLocale++)
      {

         for (::collection::index iSchema = 0; iSchema < straSchema.get_count(); iSchema++)
         {

            localeschema.add_locale_variant(straLocale[iLocale], straSchema[iSchema]);

         }

      }

      for (::collection::index iSchema = 0; iSchema < straSchema.get_count(); iSchema++)
      {

         localeschema.add_locale_variant(get_locale(), straSchema[iSchema]);

      }

      for (::collection::index iSchema = 0; iSchema < straSchema.get_count(); iSchema++)
      {

         localeschema.add_locale_variant("std", straSchema[iSchema]);

      }


      for (::collection::index iSchema = 0; iSchema < straSchema.get_count(); iSchema++)
      {

         localeschema.add_locale_variant("en", straSchema[iSchema]);

      }

      localeschema.destroy();

   }


   ::enum_id application::key_command(const ::user::e_key & ekey)
   {

      return node()->key_command(ekey);

   }


   void application::on_before_launching()
   {


   }


   //void application::os_native_bergedge_start()
   //{


   //}


   void application::process_init()
   {
      STARTUP_DELAY_TRACE_EVENT("startup: platform::application::process_init: enter");


      STARTUP_DELAY_TRACE_EVENT("startup: platform::application::process_init: before initialize_context()");
      initialize_context();
      STARTUP_DELAY_TRACE_EVENT("startup: platform::application::process_init: after initialize_context()");

      if (m_strAppId.has_character())
      {

         string_array_base stra;

         STARTUP_DELAY_TRACE_EVENT("startup: platform::application::process_init: before stra.explode(\"/\", m_strAppId)");
         stra.explode("/", m_strAppId);
         STARTUP_DELAY_TRACE_EVENT("startup: platform::application::process_init: after stra.explode(\"/\", m_strAppId)");

         m_strRoot = stra[0];

         STARTUP_DELAY_TRACE_EVENT("startup: platform::application::process_init: before m_strDomain = stra.slice(1).implode(\"/\")");
         m_strDomain = stra.slice(1).implode("/");
         STARTUP_DELAY_TRACE_EVENT("startup: platform::application::process_init: after m_strDomain = stra.slice(1).implode(\"/\")");

         STARTUP_DELAY_TRACE_EVENT("startup: platform::application::process_init: before add_matter_locator(this)");
         add_matter_locator(this);
         STARTUP_DELAY_TRACE_EVENT("startup: platform::application::process_init: after add_matter_locator(this)");

      }

      STARTUP_DELAY_TRACE_EVENT("startup: platform::application::process_init: leave");

   }


   void application::init_task()
   {
      
      ::task::init_task();
      //
      //information() << "apex::application::application_pre_run";
      //
      //#ifdef WINDOWS_DESKTOP
      //
      //MSG msg;
      //
      //// Create Windows Message Queue
      //::PeekMessageA(&msg, nullptr, 0, 0xffff, 0);
      //
      //MESSAGE message;
      //
      //copy(message, msg);
      //
      //auto psystem = system();
      //
      //if (!is_system() && is_true("SessionSynchronizedInput"))
      //{
      //
      //::AttachThreadInput(GetCurrentThreadId(), (::u32)psystem->get_itask(), true);
      //
      //}
      //
      //#endif

      ping();

      //try
      //{
      //
      //if (!InitApplication())
      //{
      //
      //return false;
      //
      //}
      //
      //}
      //catch (::exit_exception * pe)
      //{
      //
      //throw pe;
      //
      //}
      //catch (const ::exception * pe)
      //{
      //
      ////thisexc << 1 << m_iErrorCode;
      //
      //::acme::del(pe);
      //
      //return false;
      //
      //}
      //catch (...)
      //{
      //
      ////thisexcall << 1 << m_iErrorCode;
      //
      //return false;
      //
      //}

      ping();

      //::e_status estatus = ::success;

      try
      {

         //estatus =

         process_init();

         //if(!estatus)
         //{
         //
         //return false;
         //
         //}

      }
      catch (::exit_exception* pe)
      {

         throw pe;

      }
      catch (const ::exception* pe)
      {

         ::acme::del(pe);

         //return false;

      }
      catch (...)
      {

         //return false;

      }

      //auto psystem = system();

      //      auto psystem = system();
      //
      //      psystem->install_progress_add_up();

      ping();

      try
      {

         //if (!init_application())
         init_application();
         //{
         //
         //return false;
         //
         //}

      }
      catch (const ::exception& e)
      {

         handle_exception(e);

         auto pmessagebox = createø < ::user_interface::message_box >();
         pmessagebox->initialize_message_box(
            "Application failed to initialize (1).\n\n" + e.m_strMessage,
            m_strAppName,
            ::user::e_message_box_ok,
            e.m_strMessage + "\n" + e.m_strDetails);

         pmessagebox->display(e_display_normal, {});

         pmessagebox->wait_for_dialog_response();

         throw e;

      }
      catch (...)
      {

         auto pmessagebox = createø < ::user_interface::message_box >();
         pmessagebox->initialize_message_box(
            "Application failed to initialize (2). Unknown exception",
            m_strAppName);

         pmessagebox->display(e_display_normal, {});

         pmessagebox->wait_for_dialog_response();

         throw "Unknown exception";

      }

      ping();

      try
      {

         auto psystem = system();

         //if (!is_system() && !is_session())
         {

            if (psystem->is_true("uninstall"))
            {

               do_uninstall();

               //return false;

            }
            else if (psystem->is_true("install"))
            {

               do_install();

               //return false;

            }

         }

      }
      catch (const ::exit_exception& exception)
      {

         throw exception;

      }
      catch (const ::exception& exception)
      {

         auto pmessagebox = createø < ::user_interface::message_box >();
         pmessagebox->initialize_message_box(
            "Application failed to initialize (4). Unknown exception",
            m_strAppName,
            ::user::e_message_box_ok,
            exception.m_strMessage + "\n\n" + exception.get_consolidated_details(this));

         pmessagebox->display(e_display_normal, {});

         pmessagebox->wait_for_dialog_response();

         throw exception;

      }
      catch (...)
      {

         auto pmessagebox = createø < ::user_interface::message_box >();
         pmessagebox->initialize_message_box(
            "Application failed to initialize (4). Unknown exception",
            m_strAppName);

         pmessagebox->display(e_display_normal, {});

         pmessagebox->wait_for_dialog_response();

         throw "Unknown exception";

      }

      init_instance();


      //return true;

   }


   //void application::pre_run()
   //{

   //   //information() << "apex::application::pre_run";

   //   try
   //   {

   //      ping();

   //      application_pre_run();

   //      //{

   //      //   m_bReady = true;

   //      //   return false;

   //      //}

   //      //    if(!check_install())
   //      //    {

   //      //       m_bReady = true;

   //      //       return false;

   //      //    }

   //      //         if(!is_system() && !is_session())
   //      //         {
   //      //
   //      //            if(!is_installed())
   //      //            {
   //      //
   //      //
   //      //            }
   //      //
   //      //         }

   //      //xxdebug_box("pre_run 1 ok", "pre_run 1 ok", ::user::e_message_box_icon_information);

   //      //auto estatus =
   //      on_before_launching();

   //      //if(!estatus)
   //      //{

   //      //   m_bReady = true;

   //      //   return estatus;

   //      //}

   //      ping();

   //      os_native_bergedge_start();
   //      //{

   //      //   m_bReady = true;

   //      //   return false;

   //      //}

   //      //information() << "apex::application::pre_run success";

   //      //return true;

   //   }
   //   catch (const ::exception& e)
   //   {

   //      informationf("application::pre_run exception!!");

   //      handle_exception(e);

   //      throw e;

   //   }
   //   catch (...)
   //   {

   //      information() << "apex::application::pre_run exception.4";

   //      throw ::exception(error_exception);

   //   }

   //   //return false;

   //}


   void application::init_application()
   {
      STARTUP_DELAY_TRACE_EVENT("startup: platform::application::init_application: enter");


      STARTUP_DELAY_TRACE_EVENT("startup: platform::application::init_application: before auto psystem = system()");
      auto psystem = system();
      STARTUP_DELAY_TRACE_EVENT("startup: platform::application::init_application: after auto psystem = system()");

      //information() << "apex::application::init_application";

      STARTUP_DELAY_TRACE_EVENT("startup: platform::application::init_application: before ping()");
      ping();
      STARTUP_DELAY_TRACE_EVENT("startup: platform::application::init_application: after ping()");

      STARTUP_DELAY_TRACE_EVENT("startup: platform::application::init_application: before init1()");
      init1();
      STARTUP_DELAY_TRACE_EVENT("startup: platform::application::init_application: after init1()");

      //if (!init1())
      //{
      //
      ////dappy(::platform::type(this).name() + " : init1 failure : " + as_string(m_iErrorCode));
      //
      //return false;
      //
      //}

      psystem->install_progress_add_up(); // 2

      //xxdebug_box("init1 ok", "init1 ok", ::user::e_message_box_icon_information);

      STARTUP_DELAY_TRACE_EVENT("startup: platform::application::init_application: before ping()");
      ping();
      STARTUP_DELAY_TRACE_EVENT("startup: platform::application::init_application: after ping()");

      STARTUP_DELAY_TRACE_EVENT("startup: platform::application::init_application: before init2()");
      init2();
      STARTUP_DELAY_TRACE_EVENT("startup: platform::application::init_application: after init2()");

      //if (!init2())
      //{
      //
      ////dappy(::platform::type(this).name() + " : init2 failure : " + as_string(m_iErrorCode));
      //
      //return false;
      //
      //}

      psystem->install_progress_add_up(); // 3

      //xxdebug_box("init2 ok", "init2 ok", ::user::e_message_box_icon_information);

      STARTUP_DELAY_TRACE_EVENT("startup: platform::application::init_application: before ping()");
      ping();
      STARTUP_DELAY_TRACE_EVENT("startup: platform::application::init_application: after ping()");

      STARTUP_DELAY_TRACE_EVENT("startup: platform::application::init_application: before init3()");
      init3();
      STARTUP_DELAY_TRACE_EVENT("startup: platform::application::init_application: after init3()");

      //if (!init3())
      //{
      //
      ////dappy(::platform::type(this).name() + " : init3 failure : " + as_string(m_iErrorCode));
      //
      //return false;
      //
      //}

      psystem->install_progress_add_up(); // 4

      //xxdebug_box("init3 ok", "init3 ok", ::user::e_message_box_icon_information);

      STARTUP_DELAY_TRACE_EVENT("startup: platform::application::init_application: before ping()");
      ping();
      STARTUP_DELAY_TRACE_EVENT("startup: platform::application::init_application: after ping()");

      //dappy(::platform::type(this).name() + " : init3 ok : " + as_string(m_iErrorCode));

      //try
      //{

      STARTUP_DELAY_TRACE_EVENT("startup: platform::application::init_application: before init()");
      init();
      STARTUP_DELAY_TRACE_EVENT("startup: platform::application::init_application: after init()");
      //{
      //
      ////dappy(::platform::type(this).name() + " : initialize failure : " + as_string(m_iErrorCode));
      //
      //return false;
      //
      //}
      //
      //}
      //catch (const ::scoped_string & scopedstr)
      //{
      //
      //if (!strcmp(scopedstr, "You have not logged in! Exiting!"))
      //{
      //
      //return false;
      //
      //}
      //
      //return false;

      //}

      psystem->install_progress_add_up(); // 5

      //      m_bAuraInitializeInstanceResult = true;

      //return true;

      STARTUP_DELAY_TRACE_EVENT("startup: platform::application::init_application: leave");

   }


   //void application::pos_run()
   //{

   //   debug() << "::platform::applicationpos_run";

   //   try
   //   {

   //      ping();

   //      application_pos_run();

   //      //xxdebug_box("pre_run 1 ok", "pre_run 1 ok", ::user::e_message_box_icon_information);

   //   }
   //   catch (...)
   //   {

   //      information() << "::platform::applicationpos_run exception.4";

   //   }

   //}


   void application::term_task()
   {

      try
      {

         //if (!is_installing() && !is_unstalling())
         {

            term_instance();

         }

      }
      catch (...)
      {

      }

      try
      {

         term_application();

      }
      catch (...)
      {

      }

      ping();

      try
      {

         process_term();

      }
      catch (...)
      {

      }

      //try
      //{
      //
      //TermApplication();
      //
      //}
      //catch (...)
      //{
      //
      //}

      ::task::term_task();

   }


   void application::term_instance()
   {


   }


   void application::term3()
   {


   }


   void application::term2()
   {


   }


   void application::term1()
   {


   }


   void application::term()
   {


   }

   void application::set_finish()
   {

      ::task::set_finish();

   }




   void application::term_application()
   {

      //try
      //{

      //   close(::apex::e_end_app);

      //}
      //catch (...)
      //{

      //}

      //release_exclusive();

      try
      {

         //try
         //{

         //   m_pinterprocesscommunication.release();

         //}
         //catch (...)
         //{

         //}

         try
         {

            term();

         }
         catch (...)
         {


         }

         try
         {

            term3();

         }
         catch (...)
         {


         }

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


      }
      catch (...)
      {

      }

   }


   void application::process_term()
   {

      auto psession = session();

      if (::is_set(psession))
      {

         psession->post([this]()
            {

               session()->erase_application(this);

            });

      }

      finalize_context();

   }


   void application::do_install()
   {


   }


   void application::do_uninstall()
   {



   }


   void application::on_install()
   {


   }


   void application::on_uninstall()
   {


   }


   ::string_array_base application::get_about_box_lines()
   {

      auto releasetimeforproject = release_time();

      ::string_array_base stra;

      stra.add("#"+m_strAppName);

      stra.add("-#" + m_strAppId);

      stra.add("<br />");

      stra.add("Release Time: " + ::as_string(releasetimeforproject));

      return ::transfer(stra);

   }


   void application::show_about_box(::user::activation_token * puseractivationtoken)
   {

#if defined(__REACTOS__)
      const DWORD aboutStart = ::GetTickCount();
      auto aboutStage = [&](const char *stage)
      {
         informationf("ABOUT stage=%s elapsed_ms=%lu", stage,
            (unsigned long)(::GetTickCount() - aboutStart));
      };
      aboutStage("begin");
#endif
      auto lines = get_about_box_lines();

      for (auto & line : lines)
      {

         auto psimpledialogboxline = create_newø < ::simple_dialog_box_line >();

         psimpledialogboxline->_001Parse(line);

         line = psimpledialogboxline->m_str;

      }

      ::string strMessage;

      strMessage = lines.implode("\n");

      ::string_array straOperatingSystemLines;
      
#if defined(__REACTOS__)
      aboutStage("operating system information begin");
#endif
      straOperatingSystemLines = get_operating_system_information_lines();
#if defined(__REACTOS__)
      aboutStage("operating system information end");
#endif

      ::string strDetails = straOperatingSystemLines.implode("\n");

      strDetails.find_replace("<br />", "\n");
      strDetails.find_replace("-#", "");
      strDetails.find_replace("#", "");

#if defined(__REACTOS__)
      aboutStage("dialog creation begin");
#endif
      auto paboutbox = system()->acme_windowing()->createø < ::user_interface::message_box >();
      paboutbox->initialize_message_box("About\n\n" + strMessage, nullptr, ::user::e_message_box_ok,
         strDetails, {"matter://main/icon.png"});

#if defined(__REACTOS__)
      aboutStage("dialog initialized; icons begin");
#endif
      paboutbox->set_dialog_details_title("Operating System Information ...");

      paboutbox->dialog_details_icon_urls().add(system()->operating_system_icon_url({48, 48}));
      auto strKernelIconUrl = system()->operating_system_kernel_icon_url({32, 32});
      if (strKernelIconUrl.has_character())
         paboutbox->dialog_details_icon_urls().add(strKernelIconUrl);
      paboutbox->dialog_details_icon_urls().add(system()->operating_ambient_icon_url({32, 32}));

      //psequencer->then([this, strPath](auto pconversation)
      //      {

      //   if (pconversation->m_payloadResult == e_dialog_result_yes)
      //   {

      //      save_document(strPath);

      //   }
      //   else
      //   {

      //      cancel_save_document();

      //   }


      //      });

      paboutbox->set_user_activation_token(puseractivationtoken);

#if defined(__REACTOS__)
      aboutStage("display begin");
#endif
      paboutbox->display();
#if defined(__REACTOS__)
      aboutStage("display returned");
#endif




   }


   ::string_array_base application::get_operating_system_information_lines()
   {

      return node()->get_operating_system_information_lines();

   }


   bool application::handle_command(const ::atom& atom, ::user::activation_token * puseractivationtoken)
   {

      if (::command_handler::handle_command(atom, puseractivationtoken))
      {

         return true;

      }

      return false;

   }


   bool application::on_command_final(const ::atom& atom, ::user::activation_token * puseractivationtoken)
   {
      
      if(atom == "show_about_box")
      {
       
         show_about_box(puseractivationtoken);

         return true;
         
      }
      else if(atom == "try_close_application")
      {
       
         _001PostTryCloseApplication();

         return true;
         
      }

      return false;

   }


   void application::add_impact_system(const ::atom& atom, const ::pointer<::user::impact_system>& pimpactsystem)
   {

      throw interface_only();

   }


   ::pointer<::user::impact_system> application::impact_system(const ::atom& atom)
   {

      throw interface_only();

      return {};

   }


   bool application::has_impact_system(const ::atom &atom)
   {

      throw interface_only();

      return false;

   }


   get_file_extension_mime_type* application::get_get_file_extension_mime_type()
   {

      return nullptr;

   }


   void application::pick_browse(const ::function < void(const ::file::path&) >& callback)
   {


   }


   void application::pick_media(const ::scoped_string &scopedstrMediaType)
   {

      __UNREFERENCED_PARAMETER(scopedstrMediaType);

   }


   void application::did_pick_document_at_url(const ::scoped_string & scopedstrUrl)
   {

      auto prequest = create_newø <::request>();

      prequest->m_payloadFile = scopedstrUrl;

      prequest->m_ecommand = ::e_command_file_open;

      this->request(prequest);

   }


   void application::did_pick_document_at_urls(const ::string_array_base& straUrl)
   {

      auto prequest = create_newø <::request>();

      prequest->m_payloadFile = straUrl;

      prequest->m_ecommand = ::e_command_file_open;

      this->request(prequest);

   }


   void application::on_prompt_write_file(::user::controller* pusercontroller)
   {

      file_manager_save_as(pusercontroller);

   }


   void application::file_manager_save_as(::user::controller* pusercontroller)
   {


   }


   bool application::fill_system_menu(::operating_system::a_system_menu* psystemmenu)
   {

      psystemmenu->add_item("About...", "about_box");

      return true;

   }


   void application::on_system_main()
   {

      debug() << "platform::application::on_system_main";

      if (system()->m_bBranchMainThread)
      {

         system()->acme_windowing()->branch_asynchronously();

      }
      else
      {

         system()->acme_windowing()->call_main();

      }

   }


   string application::user_cloud_application_file_setting(const ::scoped_string& scopedstrFileName)
   {

      ::file::path path;

      path = "cloud-app://" / scopedstrFileName;

#ifdef __APPLE__
      // Startup settings must not wait for an iCloud metadata query or a
      // dummy-file upload. Read the local container copy when it is available.
      auto pathResolved = defer_process_path(path);
      if (pathResolved.case_insensitive_begins("icloud://"))
      {
         ::string strName;
         ::string strContainer;
         path_system()->defer_get_icloud_container_path_name(strName, strContainer, pathResolved);
         auto pathContainer = directory_system()->icloud_container2_final(strContainer);
         if (pathContainer.is_empty())
            return {};
         path = pathContainer / strName;
      }
#endif

      ::string str = file()->safe_get_string(path);

      str.trim();

      return str;

   }


   string application::app_roaming_application_file_setting(const ::scoped_string& scopedstrFileName)
   {

      auto path = directory_system()->roaming() / m_strAppId / scopedstrFileName;

      auto str = file()->safe_get_string(path);

      str.trim();

      return str;

   }


   string application::application_file_setting(const ::scoped_string& scopedstrFileName)
   {

      auto str = user_cloud_application_file_setting(scopedstrFileName);

      if (str.is_empty())
      {

         str = app_roaming_application_file_setting(scopedstrFileName);

      }

      return str;

   }


   void application::set_application_file_setting(const ::scoped_string &scopedstrFileName,
                                                  const ::scoped_string &scopedstr)
   {

      {

         ::file::path path;

         path = "cloud-app://" / scopedstrFileName;

         bool bOk = false;

         try
         {

            file()->put_text(path, scopedstr);

            bOk = true;
         }
         catch (...)
         {
         }

         if (bOk)
         {

            return;
         }

      }

      {

         ::file::path path;

         path = appdata() / scopedstrFileName;

         bool bOk = false;

         try
         {

            file()->put_text(path, scopedstr);

            bOk = true;
         }
         catch (...)
         {
         }

         if (bOk)
         {

            return;
         }
      }

      throw ::exception(error_failed, "Couldn't set_application_file_setting");
       
   }


   string application::application_file_setting_by_operating_system(const ::scoped_string& scopedstrFileName)
   {

      ::string strFilename(scopedstrFileName);

      ::string strFilenameWithOperatingSystem;

      strFilenameWithOperatingSystem = OPERATING_SYSTEM_NAME;

      strFilenameWithOperatingSystem += "/";

      strFilenameWithOperatingSystem += scopedstrFileName;

      auto str = user_cloud_application_file_setting(strFilenameWithOperatingSystem);

      if (str.is_empty())
      {

         str = app_roaming_application_file_setting(strFilenameWithOperatingSystem);

      }

      return str;

   }


   void application::set_application_file_setting_by_operating_system(const ::scoped_string &scopedstrFileName,
                                               const ::scoped_string &scopedstr)
   {

      ::string strFilename;

      strFilename = OPERATING_SYSTEM_NAME;

      strFilename += "/";

      strFilename += scopedstrFileName;

      set_application_file_setting(strFilename, scopedstr);

   }


   ::string application::get_http_user_agent()
   {

      ::string strUserAgent;

#if defined(WINDOWS)
      strUserAgent = "Mozilla/5.0 (Windows NT 10.0; Win64; x64; rv:140.0) Gecko/20100101 Firefox/140.0";
#elif defined(MACOS)
      strUserAgent = "Mozilla/5.0 (Macintosh; Intel Mac OS X 15.7; rv:140.0) Gecko/20100101 Firefox/140.0.";
#elif defined(ANDROID)
      strUserAgent = "Mozilla/5.0 (Android 16; Mobile; rv:150.0) Gecko/150.0 Firefox/150.0";
#else

      auto strArch = ::operating_system::machine_architecture();

      strUserAgent= "Mozilla/5.0 (X11; Linux "+strArch+"; rv:140.0) Gecko/20100101 Firefox/140.0";
#endif

      return strUserAgent;

   }


   void application::get_http_user_agent(::property_set & set)
   {

      ::string strUserAgent;

      strUserAgent = get_http_user_agent();

      set["in_headers"]["user-agent"] = strUserAgent;

   }


   void application::on_application_activate()
   {

      auto pacmewindowingwindowing = system()->acme_windowing();

      if (::is_null(pacmewindowingwindowing))
      {

         return;

      }

      pacmewindowingwindowing->on_application_activate();

   }


} // namespace platform


::platform::system * application_system(::platform::application * papplication)
{

   return papplication ? papplication->system() : nullptr;

}


bool application_get_bool(::platform::application * papplication, const_char_pointer pszItem)
{

   return papplication->payload(pszItem).as_bool();

}


CLASS_DECL_ACME void application_send_status(::enum_status estatus, ::particle* pparticle, ::i64 hi, void* p)
{

   system()->application()->application_on_status(estatus, pparticle, hi, p);

}


void application_handle_command(::platform::application * papplication, const_char_pointer pszCommand, ::user::activation_token * puseractivationtoken)
{

   if (!papplication)
   {

      return;

   }

   papplication->on_command_final(pszCommand, puseractivationtoken);
   
}


bool platform_application_is_swap_chain(::platform::application * papplication)
{
   
   if(::is_null(papplication))
   {
      
      return false;
      
   }
   
   bool bSwapChainWindow =papplication->use_gpu_swap_chain();

   return bSwapChainWindow;
   
}


char * øget_resource_name_strdup(int iResource)
{
   
   return strdup(::system()->platform_application()->getResourceName(iResource));
   
}
