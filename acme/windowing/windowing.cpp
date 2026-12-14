// Split/separation of concerns from micro to
// acme::windowing by camilo on 2024-10-05 18:06 <3ThomasBorregaardSorensen!!
// Created by camilo on 2022-11-19 03:54 <3ThomasBorregaardSorensen!!
//
// // Merged from user to
//     windowing to nano_use by camilo on 2024-10-05 11:12 <3ThomasBorregaardSorensen!!
//                   //
// Created by camilo on 2024-05-26 21:50 <3ThomasBorregaardSorensen!!
// // Merged from user to
//     windowing by camilo on 2024-10-05 10:36 <3ThomasBorregaardSorensen!!
#include "platform.h"
#include "display.h"
//#include "user.h"
#include "acme/user/user/interaction.h"
#include "window.h"
#include "windowing.h"
//#include "windowing_gtk4/windowing.h"
#include "acme/constant/id.h"
#include "acme/constant/windowing2.h"
#include "acme/exception/interface_only.h"
#include "acme/graphics/image/pixmap.h"
#include "acme/handler/request.h"
#include "acme/handler/topic.h"
#include "acme/parallelization/synchronous_lock.h"
#include "acme/platform/application.h"
#include "acme/platform/department.h"
#include "acme/platform/node.h"
#include "acme/platform/system.h"


namespace acme
{


   namespace windowing
   {


      windowing::windowing()
      {

         m_bRunMainLoop = true;
         m_ewindowing = ::windowing::e_windowing_none;
         m_ewindowingbias = ::windowing::e_bias_unknown;
         m_bDarkModeSystemStarted = false;

      }


      windowing::~windowing()
      {
      }


      //::pointer < ::subparticle > windowing::nano()->message_box(const ::scoped_string & scopedstrMessage, const ::scoped_string & scopedstrTitle, const ::user::e_message_box& emessagebox, const ::scoped_string & scopedstrDetails)
      //{

      //   auto psequencer = node()->nano()->message_box(strMessage, strTitle, emessagebox, strDetails);

      //   return psequencer;

      //}


      //::pointer < ::subparticle > windowing::nano()->message_console(const ::scoped_string & scopedstrMessage, const ::scoped_string & scopedstrTitle, const ::user::e_message_box& emessagebox, const ::scoped_string & scopedstrDetails)
      //{

      //   auto psequencer = node()->nano()->message_console(strMessage, strTitle, emessagebox, strDetails);

      //   return psequencer;

      //}

      //::pointer < ::subparticle > windowing::message_box(const ::scoped_string & scopedstrMessage, const ::scoped_string & scopedstrTitle,
      //                                                       const ::user::e_message_box & emessagebox,
      //                                                       const ::scoped_string & scopedstrDetails, ::nano::graphics::icon * picon)
      //{
      //   auto pnode = node();

      //   auto psequencer = pnode->create_message_box_sequencer(strMessage, strTitle, emessagebox, strDetails, picon);

      //   return psequencer;
      //}


      //::pointer < ::subparticle > windowing::exception_message_box(
      //    const ::exception & exception, const ::scoped_string & scopedstrMessageParam, const ::scoped_string & scopedstrTitleParam,
      //    const ::user::e_message_box & emessagebox, const ::scoped_string & scopedstrDetailsParam, ::nano::graphics::icon * picon)
      //{
      //   string strExceptionDetails = exception.get_consolidated_details(this);

      //   string strMessage(strMessageParam);

      //   if (strMessage.is_empty())
      //   {
      //      strMessage = exception.get_message();
      //   }

      //   string strTitle(strTitleParam);

      //   if (strTitle.is_empty())
      //   {
      //      strTitle = exception.get_title();
      //   }

      //   string strDetails(strDetailsParam);

      //   if (strExceptionDetails.has_character())
      //   {
      //      if (strDetails.has_character())
      //      {
      //         strDetails += "\n";
      //      }

      //      strDetails += strExceptionDetails;
      //   }

      //   auto psequencer = node()->create_message_box_sequencer(
      //       strMessage,
      //       strTitle,
      //       emessagebox,
      //       strDetails,
      //       picon);

      //   return psequencer;
      //}


      //::pointer < ::subparticle > windowing::message_console(const ::scoped_string & scopedstrMessage, const ::scoped_string & scopedstrTitle,
      //                                                           const ::user::e_message_box & emessagebox,
      //                                                           const ::scoped_string & scopedstrDetails, ::nano::graphics::icon * picon)
      //{
      //   auto psequencer = node()->create_message_sequencer(strMessage, strTitle, emessagebox, strDetails, picon);

      //   return psequencer;
      //}


      //::pointer < ::subparticle > windowing::exception_message_console(
      //    const ::exception & exception, const ::scoped_string & scopedstrMessage, const ::scoped_string & scopedstrTitle,
      //    const ::user::e_message_box & emessagebox, const ::scoped_string & scopedstrDetails, ::nano::graphics::icon * picon)
      //{
      //   string strExceptionDetails = exception.get_consolidated_details(this);

      //   auto psequencer = node()->create_message_sequencer(strMessage, strTitle, emessagebox,
      //                                                      strDetails + "\n" + strExceptionDetails, picon);

      //   return psequencer;
      //}


   ::particle * windowing::defer_initialize_host_window(const ::i32_rectangle* lpcrect)
      {

         return nullptr;

      }


      void windowing::_will_finish_launching()
      {

         //system()->defer_post_initial_request();

      }

      void windowing::_did_finish_launching()
      {

         //system()->defer_post_initial_request();
         
         //on_activate();
         //m_papplication->post_request(nullptr);

      }


      void windowing::set_clipboard_text(const_char_pointer psz)
      {


      }


      ::acme::windowing::window* windowing::get_application_host_window()
      {

         return nullptr;

      }


      ::pointer<::acme::windowing::window> windowing::get_new_window()
      {


         return {};

      }



      void windowing::add_window(::acme::windowing::window* pwindow)
      {


         //::synchronous_lock synchronouslock(this->synchronization());
         //
         //m_windowmap[pwindow->operating_system_window()] = pwindow;
      }
      //      ::windowing::window* new_window(::windowing::window* pimpl) override;
      //
      void windowing::erase_window(::acme::windowing::window* pwindow)
      {



      }


      //::acme::windowing::window *windowing::window_from_HWND(void *pHWND)
      //{

      //   throw ::interface_only();

      //   return nullptr;

      //}


      void windowing::each_window(const ::function < void(::acme::windowing::window*) > & function)
      {

         throw ::interface_only();
       
      }


      // ::acme::windowing::window* windowing::window(::acme::windowing::window * pacmewindowingwindow)
      // {
      //
      //
      //    return nullptr;
      //
      // }


      void windowing::_message_handler(void* p)
      {


      }


      ::acme::windowing::window* windowing::get_keyboard_focus(::thread* pthread)
      {

         return nullptr;

      }


      ::acme::windowing::window* windowing::get_mouse_capture(::thread* pthread)
      {

         return m_pacmewindowingwindowMouseCapture;

      }


      bool windowing::defer_release_mouse_capture(::thread* pthread, ::acme::windowing::window* pwindow)
      {

         return false;

      }

   
      void windowing::hide_application()
      {
         
         
      }

      //void windowing::clear_keyboard_focus(::user::element * pelementGainingFocusIfAny)
      //{
      //
      //
      //
      //}


      void windowing::handle(::topic * ptopic, ::handler_context * phandlercontext)
      {
         if (ptopic->id() == id_set_application_dark_mode)
         {

            each_window([ptopic, phandlercontext](auto& pacmewindowingwindow)
            {
               if (::is_set(pacmewindowingwindow))
               {
                  pacmewindowingwindow->handle(ptopic, phandlercontext);
               }
               });   

            //for (auto& pair: m_windowmap)
            //{

            //   auto pacmewindowingwindow = pair.element2(); 

            //   if (::is_set(pacmewindowingwindow))
            //   {
            //   
            //      pacmewindowingwindow->handle(ptopic, phandlercontext);

            //   }

            //}

         }

      }


      void windowing::process_messages()
      {


      }


      bool windowing::init_threads()
      {

         return true;

      }


      void windowing::__task_suffix()
      {

         //windowing_post_quit();

      }


      void windowing::show(::particle_pointer pparticle)
      {


      }


      // // Merged from user to
      //     windowing to nano_use by camilo on 2024-10-05 11:12 <3ThomasBorregaardSorensen!!
      //                   //
      // Created by camilo on 2024-05-26 21:50 <3ThomasBorregaardSorensen!!
      // // Merged from user to
      //     windowing by camilo on 2024-10-05 10:36 <3ThomasBorregaardSorensen!!
      //
      //
      ////
      //#include "platform.h"
      ////#include "user.h"
      //#include "acme/constant/id.h"
      //#include "acme/exception/interface_only.h"
      //#include "acme/parallelization/synchronous_lock.h"
      //#include "acme/handler/topic.h"
      //#include "acme/nano/nano.h"
      //#include "acme/user/micro/display.h"
      //#include "acme/user/micro/user.h"
      ////#include "acme/windowing/window_base.h"
      //#include "platform/system.h"


      //namespace windowing
      //{


      /*  windowing::user()
       {


       }


       windowing::~user()
       {


       }*/


      void windowing::on_initialize_particle()
      {

         defer_create_synchronization();

         ::platform::department::on_initialize_particle();

         ::task::on_initialize_particle();

         initialize_windowing();

      }


      void windowing::destroy()
      {

         m_pacmedisplay.defer_destroy_and_release();

         //m_callbackOnApplicationActivate.release();

         //m_windowmap.clear();

         ::platform::department::destroy();

      }


      ::acme::windowing::display* windowing::acme_display()
      {

         if (!m_pacmedisplay)
         {

            system()->do_windowing_factory();

            defer_constructø(m_pacmedisplay);

            m_pacmedisplay->open_display();

         }

         return m_pacmedisplay;

      }


      void windowing::windowing_application_on_system_start()
      {


      }


      void windowing::post_after_windowing_ready(const ::procedure & procedure)
      {

         // Preserve current behavior for backends that are already ready.
         procedure();

      }


      // void windowing::on_start_windowing_application()
      // {
      //
      //    system()->post_aaa_application_start();
      //    system()->defer_post_aaa_application_start_file_open_request();
      //    system()->post_aaa_application_started();
      //
      // }
   
   
      ::acme::windowing::window * windowing::acme_windowing_window(const ::operating_system::window & operatingsystemwindow)
      {

         throw ::interface_only();

         return nullptr;
       
         //::synchronous_lock synchronouslock(this->synchronization());
         //
         //auto & pacmewindowingwindow = m_windowmap[operatingsystemwindow];
         //
         //return pacmewindowingwindow;
         
      }


      ::acme::windowing::window * windowing::acme_windowing_window(const ::lparam& lparam)
      {

         auto operatingsystemwindow = operating_system_window(lparam);  

         auto pacmewindowingwindow = acme_windowing_window(operatingsystemwindow);  

         return pacmewindowingwindow;

      }


      ::operating_system::window windowing::operating_system_window(const ::wparam & wparam)
      {
         
         throw ::interface_only();
         
         return {};
         
      }
   
   
      ::operating_system::window windowing::operating_system_window(const ::lparam & lparam)
      {
      
         throw ::interface_only();
         
         return {};

      }


      ::windowing::windowing* windowing::windowing_windowing()
      {

         return nullptr;

      }


      // ::e_status windowing::defer_initialize_windowing()
      // {
      //
      //    return ::success;
      //
      // }


      void windowing::initialize_windowing()
      {

         //return ::success;

      }


      void windowing::hook_operating_ambient_theme_change_callbacks()
      {


      }


      void windowing::on_hold_operating_ambient_application()
      {


      }


      void windowing::on_unhold_operating_ambient_application()
      {


      }


      void windowing::on_prepare_application()
      {


         // if (!estatus)
         //{

         //   return estatus;

         //}

         // estatus =

         // constructø(m_pdisplay);

         // if (!estatus)
         //{

         //   return estatus;

         //}

         // estatus =

         // m_pdisplay->initialize_display(this);

         // if (!estatus)
         //{

         //   return estatus;

         //}

         // bool bCreateSessionWindow = initialize_system_interaction();
         //
         // if (!bCreateSessionWindow)
         // {
         //
         //    warning() << "Could not create session window";
         //
         // }

         // #if 000

         // initialize_system_interaction();


         // #endif

         // return estatus;

         // if (!system()->m_bSystemLoadedFromALibrary)
         // {
         //
         //    system()->defer_start_system();
         //    // system()->post_application_start();
         //    //   system()->defer_post_application_start_file_open_request();
         //    //  system()->post_application_started();
         // }

         if (!m_bIsOperatingAmbientApplicationHeld)
         {

            on_hold_operating_ambient_application();

            m_bIsOperatingAmbientApplicationHeld = true;

            //g_application_hold(G_APPLICATION(m_pgtkapplication));

         }

         if (!m_bDarkModeSystemStarted)
         {

            m_bDarkModeSystemStarted = true;

            hook_operating_ambient_theme_change_callbacks();

            fetch_system_background_color();

            fetch_dark_mode();

//            auto prequestDefaultStart = create_newø<::request>();
//
//            prequestDefaultStart->m_ecommand = e_command_default_start;
//
//            m_papplication->pofst_request(prequestDefaultStart);

         }

      }


      void windowing::finalize_windowing()
      {


      }


      void windowing::on_create_window_object(::acme::user::interaction* puserinteraction)
      {

         puserinteraction->defer_constructø(puserinteraction->m_pacmewindowingwindow);

      }


      //      void * windowing::get_display()
      //      {
      //
      //         return nullptr;
      //
      //      }


      ::windowing::enum_bias windowing::calculate_windowing_bias()
      {

         return ::windowing::e_bias_none;

      }


      void windowing::move_to_trash(const ::file::path & path)
      {

         throw ::interface_only();

      }


      string windowing::get_version()
      {

         return {};

      }


      int windowing::open_file_descriptor(const ::file::path & path, ::file::e_open eopen)
      {

         return -1;

      }


      void windowing::main_send(const ::procedure& procedure)
      {

         user_send(procedure);

      }


      void windowing::main_post(const ::procedure& procedure)
      {

         user_post(procedure);

      }


      void windowing::display_error_trap_push(::i32 i)
      {


      }


      void windowing::display_error_trap_pop_ignored(::i32 i)
      {


      }


      //      void * windowing::fetch_windowing_sydisplay()
      //      {
      //
      //         return nullptr;
      //
      //      }


      //void windowing::process_messages()
      //{

      //   system()->acme_windowing()->process_messages();

      //   // #ifdef HAS_WAYLAND
      //   //         if(psystem->m_ewindowing == ::windowing::e_windowing_wayland)
      //   //         {
      //   //
      //   //             ::wayland::acme::windowing::process_messages();
      //   //
      //   //         }
      //   //         else
      //   // #endif
      //   //             if(psystem->m_ewindowing == ::windowing::e_windowing_xcb)
      //   //             {
      //   //
      //   //                 ::xcb::micro::process_messages();
      //   //
      //   //             }
      //   //             else
      //   //             {
      //   //
      //   //                 ::x11::micro::process_messages();
      //   //
      //   //             }


      //}


      //void windowing::windowing_application_on_start()
      //{


      //   //system()->post_application_start();

      //   system()->defer_post_application_start_file_open_request();

      //   system()->post_application_started();


      //}


      // void windowing::post_start_application_request_and_process_command_line_options()
      // {
      //
      //    auto prequest = create_newø<::request>();
      //
      //    prequest->m_strAppId = system()->m_papplication->m_strAppId;
      //
      //    prequest->m_ecommand = e_command_start_application;
      //
      //    system()->post_request(prequest);
      //
      //    system()->m_papplication->process_command_line_options();
      //
      // }


      void windowing::run()
      {
         // system()->prepare_application();

         // m_papplication->prepare_application();

         //__task_init();


         // init_task();

         // set_current_handles();

         //::set_main_thread();

         //post_start_application_request_and_process_command_line_options();

         //auto papplication = m_papplication;

         //post_after_windowing_ready([papplication]()
         //{

         //   papplication->post_request(nullptr);

         //});

         // run();


         // on_activate();


         // system()->defer_post_application_start_file_open_request


         // system()->defer_post_initial_request();

         //            ::string strAppId = m_papplication->m_strAppId;
         //
         // session()->get_application(strAppId, true);

         // m_papplication->postø() << [this]()
         //    {

         //      m_papplication->m_bReadyToAttendRequests = true;

         //   });

         run_main_loop();

         // while (true)
         //{

         //   if (!_process_windowing_messages())
         //   {

         //      break;

         //   }

         //}

         if (system()->m_pmanualresethappeningPlatformSystemFinished)
         {

            printf_line("acme::windowing::windowing::run waiting for platform::system task to finish");

            system()->m_pmanualresethappeningPlatformSystemFinished->_wait(2.5_min);

            //delete m_pmanualresethappeningReadyToExit;

            //m_pmanualresethappeningReadyToExit = nullptr;

         }

         information() << "windowing_win32::windowing::windowing::run ending!!";

      }


      void windowing::windowing_post_quit()
      {


      }


      ::color::color windowing::get_system_color(enum_system_color esystemcolor)
      {

         throw ::interface_only();

         return argb(0, 0, 0, 0);

      }


      ::color::color windowing::get_operating_system_background_color()
      {

         return ::color::white;

      }


      void windowing::fetch_dark_mode()
      {

         auto color = get_operating_system_background_color();

         on_system_dark_mode_change(color.get_luminance() <= 0.5, color);

      }


      void windowing::on_system_dark_mode_change(bool bDarkMode, const ::color::color& colorBackground)
      {

         if (colorBackground != ::color::transparent)
         {

            system()->set_background_color(colorBackground);

         }
         else
         {

            system()->set_dark_mode(bDarkMode);

         }

         auto ptopic = allocateø ::topic(id_application_dark_mode_change);

         each_window([ptopic](auto& pacmewindowingwindow)
         {
            if (::is_set(pacmewindowingwindow))
            {
               pacmewindowingwindow->handle(ptopic, nullptr);

               pacmewindowingwindow->set_need_redraw();

               pacmewindowingwindow->post_redraw();
            }
            });
         //for (auto& pair: m_windowmap)
         //{

         //   auto pacmewindowingwindow = pair.element2();

         //   if (::is_set(pacmewindowingwindow))
         //   {

         //      pacmewindowingwindow->handle(ptopic, nullptr);

         //      pacmewindowingwindow->set_need_redraw();

         //      pacmewindowingwindow->post_redraw();

         //   }

         //}

      }


      bool windowing::dark_mode()
      {

         return false;

      }


      class ::time windowing::dark_mode_time() const
      {

         return m_timeDarkMode;

      }


      void windowing::set_dark_mode_time(const class ::time& time)
      {

         m_timeDarkMode = time;

      }


      void windowing::set_dark_mode(bool bDarkMode)
      {


      }


      void windowing::fetch_system_background_color()
      {


      }


      ::color::color windowing::reinterpreted_background_color()
      {

         if (dark_mode())
         {

            return ::color::black;

         }

         return ::color::white;

      }


      void windowing::_do_tasks()
      {

         _synchronous_lock synchronouslock(this->synchronization(), DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);

         //auto interchangea = m_windowa;

         //synchronouslock.unlock();

         //if (::micro::window_implementation::nanowindowimplementationa().has_element())
         //{

         each_window([](auto& pacmewindowingwindow)
         {
            if (::is_set(pacmewindowingwindow))
            {
               pacmewindowingwindow->window_message_loop_step();
            }
            });      

         //for (auto& pair: m_windowmap)
         //{

         //   auto pacmewindowingwindow = pair.element2();   

         //   if (::is_set(pacmewindowingwindow))
         //   {
         //      
         //      pacmewindowingwindow->window_message_loop_step();

         //   }

         //}

      }


      void windowing::application_handle(::i64 l, void* p)
      {


      }


      ::pixmap_pointer windowing::get_pixmap_from_file(const ::block & block)
      {

         return {};

      }


      ::windowing::enum_windowing windowing::calculate_ewindowing()
      {

         return ::windowing::e_windowing_none;

      }


      ::windowing::enum_windowing windowing::get_ewindowing()
      {

         if (m_ewindowing == ::windowing::e_windowing_none)
         {

            m_ewindowing = calculate_ewindowing();

         }

         return m_ewindowing;

      }


      bool windowing::shell_open(const ::file::path& path)
      {
         return false;
      }


      //void windowing::update_nano_user_theme()
      //{


      //}


      //::micro::theme * windowing::nano_user_theme()
      //{


      //   if (!m_pnanousertheme)
      //   {

      //      update_nano_user_theme();

      //   }

      //   return m_pnanousertheme;

      //}


      // bool windowing::defer_realize(::pointer<::reified<::message_box>>& preifiedMessageBox, ::message_box* p)
      // {
      //
      //    return false;
      //
      // }


      bool windowing::has_resizing()
      {

         return true;

      }


      // bool windowing::is_dark_mode_through_theming()
      // {
      //
      //    return false;
      //
      // }


      ::pointer < ::user::activation_token > windowing::get_user_activation_token()
      {

         return {};

      }




#ifdef WINDOWS_DESKTOP


      windows::window_class windowing::_custom_window_class(const scoped_string &scopedstrClassName, void *pHICON_Big,
                                                            void *pHICON_Small)
      {

         throw ::interface_only();

         return {};

      }


      ::windows::window_class windowing::_default_window_class()
      {

         throw ::interface_only();

         return {};

      }


      ::windows::window_class windowing::_acme_nano_window_class()
      {

         throw ::interface_only();

         return {};

      }


      ::windows::window_class windowing::_com_host_window_class()
      {

         throw ::interface_only();

         return {};

      }

#endif

//      void windowing::enable_wallpaper_change_notification()
//      {
//
//
//      }
//
//
//      bool windowing::set_wallpaper(::collection::index iScreen, const ::scoped_string & scopedstrLocalImagePath, ::acme::windowing::display * pwindowingdisplay)
//      {
//
//         throw interface_only();
//
//         //return pnode->set_wallpaper(iScreen, strLocalImagePath);
//
//         return false;
//
//      }
//
//
//      string windowing::get_wallpaper(::collection::index iScreen, ::acme::windowing::display * pwindowingdisplay)
//      {
//
//         return "";
//
//      }

      ::f64 windowing::get_default_screen_dpi()
      {

         // just a guess lol :D
         return 96.0;

      }


      ::f32 windowing::default_screen_points_to_pixels(::f32 fPoints)
      {

         return (::f32)(fPoints * (get_default_screen_dpi() / 72.0));

      }


      // void windowing::on_application_activate()
      // {
      //
      //    ::information() << "::acme::windowing::windowing::on_application_activate";
      //
      //    if (m_callbackOnApplicationActivate)
      //    {
      //
      //       m_callbackOnApplicationActivate();
      //
      //       return;
      //
      //    }
      //
      //    //system()->defer_post_initial_request();
      //
      //    //system()->post_aaa_application_start();
      //    //system()->defer_post_aaa_application_start_file_open_request();
      //    //system()->post_aaa_application_started();
      //
      //    //windowing_application_on_start();
      //
      //    on_activate();
      //
      // }


      void windowing::run_loop2(::task* ptask)
      {

         run_loop1(ptask);

      }

      
      void windowing::on_application_activate()
      {


         
      }

   
//   void windowing::on_user_command(::uptr u, ::user_interface::enum_notification enotification, ::uptr uControl)
//   
//   {
//      
//      
//      
//   }


   } // namespace windowing


} // namespace acme


namespace windowing
{

   ::string get_user_toolkit_id()
   {

#if defined(__HAIKU__)
      return "haiku";
#else
      return ::as_string(get_etoolkit());
#endif

   }


} // namespace windowing


#include "acme/constant/user_interface.h"

//void ns_on_user_command(::uptr u, ::user_interface::enum_notification enotification, ::uptr uControl)
//{
//   
//   ::wparam wparam;
//   
//   wparam = make_u32(uControl, enotification);
//   
//   ::system()->acme_windowing()->on_user_command(u,enotification, wparam);
//}
