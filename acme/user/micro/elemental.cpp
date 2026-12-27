//
// // Created from micro::interchange by
// // camilo on 2024-10-05 16:52 <3ThomasBorregaardSorensen!!
// Created by camilo on 31/01/2022 14:32 <3ThomasBorregaardSorensen!!
// renamed interchange from interchange by camilo on
//    2024-09-26 15:37 <3ThomasBorregaardSorensen!!
// 
// // // Merged from (acme)windowing and (acme)windowing_system by
// //   camilo on 2024-10-05 11:07 <3ThomasBorregaardSorensen!!
// //   (acme)windowing_system::windowing_system
// //       ---->windowing::windowing_base
// // //       ---->micro::user
// //   (acme)windowing::window_base
// //       ---->micro::interchange
//
// //// Child merged into elemental on 2024-10-05 05:17 <3ThomasBorregaardSorensen!!
// Created by camilo on 2022-01-21 05:10 PM <3ThomasBorregaardSorensen
//
// // merged from micro::elemental by camilo on 
// 2024-10-05 17:59 Odense Time <3ThomasBorregaardSorensen!!
// Created by camilo on 2024-09-26 22:59 Odense Time <3ThomasBorregaardSorensen!!
//
// micro::elemental Created by camilo on 31/01/2022 22:42 <3ThomasBorregaardSorensen!!
// From micro::elemental merged at ::user::elemental by
//    camilo on 2024-0926 15:04 <3ThomasBorregaardSorensen!!
//
#include "platform.h"
#include "button.h"
#include "acme/platform/scoped_restore.h"
#include "elemental.h"
#include "main_window.h"
#include "user.h"
#include "acme/constant/id.h"
#include "acme/filesystem/filesystem/directory_system.h"
#include "acme/filesystem/filesystem/file_system.h"
#include "acme/handler/topic.h"
#include "acme/nano/graphics/context.h"
#include "acme/nano/nano.h"
#include "acme/user/micro/theme.h"
#include "acme/windowing/window.h"
#include "acme/operating_system/a_system_menu.h"
#include "acme/platform/application.h"
#include "acme/platform/node.h"
//#include "acme/handler/sequence.h"
#include "acme/platform/system.h"
#include "acme/user/user/drag.h"
#include "acme/user/user/mouse.h"
#include "acme/user/user/tool.h"
#include "acme/windowing/windowing.h"
#include "acme/constant/windowing2.h"

namespace micro
{


   elemental::elemental()
   {

      m_bMouseOn = false;


      m_efont = e_font_sans;

   }


   elemental::~elemental()
   {


   }


   ::micro::theme * elemental::micro_theme()
   {

      return system()->micro_user()->micro_theme();

   }


   enum_font elemental::micro_font()
   {

      if (m_efont != e_font_none)
      {

         return m_efont;

      }

      return micro_theme()->m_efont;

   }


   ::micro::main_window * elemental::micro_main_window()
   {

      if (!micro_parent())
      {

         return nullptr;

      }

      return micro_parent()->micro_main_window();

   }


   void elemental::set_keyboard_focus()
   {

      acme_windowing_window()->m_pacmeuserinteractionKeyboardFocus = this;

      acme_windowing_window()->redraw();

   }


   bool elemental::is_keyboard_focusable()
   {

      return false;

   }


   void elemental::set_mouse_capture()
   {

      acme_windowing_window()->m_pacmeuserinteractionMouseCapture = this;

      acme_windowing_window()->set_mouse_capture();

   }


   bool elemental::is_mouse_captured()
   {

      if (!acme_windowing_window())
      {

         throw ::exception(error_wrong_state);

      }

      return acme_windowing_window()->is_mouse_captured();

   }



   bool elemental::has_mouse_capture()
   {

      if (!acme_windowing_window()->has_mouse_capture())
      {

         return false;

      }

      return acme_windowing_window()->m_pacmeuserinteractionMouseCapture == this;

   }


   void elemental::release_mouse_capture()
   {

      if (acme_windowing_window()->m_pacmeuserinteractionMouseCapture == this)
      {

         acme_windowing_window()->m_pacmeuserinteractionMouseCapture.release();

         acme_windowing_window()->release_mouse_capture();

      }

   }


   void elemental::_on_draw(::nano::graphics::context * pnanodevice)
   {

      draw_background(pnanodevice);

      draw_foreground(pnanodevice);

   }


   void elemental::on_window_paint(::nano::graphics::context *pgraphicscontext)
   {

      draw_background(pgraphicscontext);

      draw_foreground(pgraphicscontext);

   }



   void elemental::draw_background(::nano::graphics::context * pgraphicscontext)
   {

      if (m_bBorder)
      {

        information("drawing micro elemental border");

         ::pointer<::nano::graphics::pen> pmicropenBorder;

         if (acme_windowing_window()->is_active_window())
         {

            pmicropenBorder = micro_theme()->m_ppenBorderFocus;

         }
         else
         {

            pmicropenBorder = micro_theme()->m_ppenBorder;

         }

         ::i32_rectangle rectangleX;

         rectangleX = get_client_rectangle();

         information("rX {}", rectangleX);
         
         pgraphicscontext->set_brush( micro_theme()->m_pbrushWindow);
         
         pgraphicscontext->set_pen(pmicropenBorder);

         pgraphicscontext->rectangle(rectangleX);
         
      }
      else
      {

         information("not drawing border");

      }

   }


   void elemental::draw_foreground(::nano::graphics::context * pgraphicscontext)
   {

      on_draw(pgraphicscontext);

      draw_children(pgraphicscontext);

   }


   void elemental::draw_children(::nano::graphics::context * pgraphicscontext)
   {

      if (m_pacmeuserinteractionaChildren)
      {

         ::pointer<::micro::elemental> pelementalHover = acme_windowing_window()->m_pacmeuserinteractionHover;

         for (auto & pchild : *m_pacmeuserinteractionaChildren)
         {

            ::pointer<::micro::elemental> pelemental = pchild;

            if (pchild != pelementalHover)
            {

               draw_child(pgraphicscontext, pelemental);

            }

            //auto r = pelemental->get_rectangle();

            //pgraphicscontext->translate(r.left, r.top);

            //pelemental->draw_background(pgraphicscontext);

            //pelemental->draw_foreground(pgraphicscontext);

            //pgraphicscontext->translate(-r.left, -r.top);

         }

         if (pelementalHover && m_pacmeuserinteractionaChildren->contains(pelementalHover))
         {

            draw_child(pgraphicscontext, pelementalHover);

         }

      }

   }


   void elemental::draw_child(::nano::graphics::context * pgraphicscontext, ::micro::elemental* pelemental)
   {

      auto r = pelemental->get_rectangle();

      pgraphicscontext->translate(r.left, r.top);

      pelemental->draw_background(pgraphicscontext);

      pelemental->draw_foreground(pgraphicscontext);

      pgraphicscontext->translate(-r.left, -r.top);

   }


   void elemental::resize_to_fit()
   {

      auto pcontext = createø<::nano::graphics::context>();

      pcontext->create({400, 300});
      
      pcontext->set_font(micro_theme()->m_pnanographicsfont);

      auto size = pcontext->get_text_extents(m_strText);

      m_rectangle.right = (::i32) (m_rectangle.left + size.cx);

      m_rectangle.bottom = (::i32) (m_rectangle.top + size.cy);

   }


   //      //
   //// Created by camilo on 2024-09-26 18:52 Odense Time <3ThomasBorregaardSorensen!!
   ////
   //// micro::elemental Created by camilo on 31/01/2022 22:42 <3ThomasBorregaardSorensen!!
   //// From micro::elemental merged at ::user::elemental by
   ////    camilo on 2024-0926 15:04 <3ThomasBorregaardSorensen!!
   ////
   //#include "platform.h"
   //#include "drag.h"
   //#include "elemental.h"
   //#include "acme/constant/id.h"
   //#include "acme/handler/topic.h"
   //#include "acme/operating_system/a_system_menu.h"
   //#include "acme/platform/application.h"
   //#include "acme/platform/system.h"
   //#include "acme/windowing/window_base.h"
   //#include "platform/node.h"
   //
   //
   //      namespace user
   //      {


   //elemental::elemental()
   //{

   //   m_bMinimizeBox = true;
   //   m_bMaximizeBox = true;
   //   m_bResizeable = true;
   //   m_bTopMost = false;
   //   m_bStartCentered = false;
   //   m_bArbitraryPositioning = false;

   //}


   /*      elemental::~elemental()
         {


         }*/


         /*bool elemental::is_window_zoomed()
         {

            if (!acme_windowing_window())
            {

               return false;

            }

            bool bIsWindowZoomed = acme_windowing_window()->is_window_zoomed();

            if (!bIsWindowZoomed)
            {

               return false;

            }

            return true;

         }*/


         //void elemental::window_minimize()
         //{

         //   if (!acme_windowing_window())
         //   {

         //      throw ::exception(error_wrong_state);

         //   }

         //   acme_windowing_window()->window_minimize();

         //}


         //void elemental::window_maximize()
         //{

         //   if (!acme_windowing_window())
         //   {

         //      throw ::exception(error_wrong_state);

         //   }

         //   acme_windowing_window()->window_maximize();

         //}


         //void elemental::window_full_screen()
         //{

         //   if (!acme_windowing_window())
         //   {

         //      throw ::exception(error_wrong_state);

         //   }

         //   acme_windowing_window()->window_full_screen();

         //}


         //void elemental::window_restore()
         //{

         //   if (!acme_windowing_window())
         //   {

         //      throw ::exception(error_wrong_state);

         //   }

         //   acme_windowing_window()->window_restore();

         //}


         //void elemental::window_close()
         //{

         //   if (!acme_windowing_window())
         //   {

         //      throw ::exception(error_wrong_state);

         //   }

         //   acme_windowing_window()->window_close();

         //}


         //void elemental::_on_window_simple_action(const_char_pointer pszActionName)
         //{

         //   ::string strActionName(scopedstrActionName);

         //   if (strActionName == "***move")
         //   {

         //      print_line("reaching here?!");
         //      //defer_perform_entire_reposition_process(nullptr);

         //      acme_windowing_window()->set_mouse_capture();
         //      acme_windowing_window()->m_bRepositioningWindowFromCenter = true;

         //   }
         //   else if (strActionName == "***size")
         //   {

         //      print_line("also here");

         //      acme_windowing_window()->set_mouse_capture();
         //      acme_windowing_window()->m_bResizingWindowFromBottomRight = true;

         //      //defer_perform_entire_resizing_process(::experience::e_frame_sizing_top_left, nullptr);

         //   }
         //   else
         //   {

         //      ::acme::user::interaction::_on_window_simple_action(scopedstrActionName);

         //   }

         //}


         //::pointer<::operating_system::a_system_menu> elemental::create_system_menu(bool bContextual)
         //{

         //   auto psystemmenu = allocateø ::operating_system::a_system_menu();

         //   if (m_bMinimizeBox)
         //   {

         //      psystemmenu->add_item("Minimize", "minimize");

         //   }

         //   if (!bContextual || is_window_zoomed())
         //   {

         //      psystemmenu->add_item("Restore", "restore");

         //   }

         //   if (m_bMaximizeBox)
         //   {

         //      if (!bContextual || !is_window_zoomed())
         //      {

         //         psystemmenu->add_item("Maximize", "maximize");

         //      }

         //   }

         //   if (::windowing::get_etoolkit() == ::windowing::e_toolkit_gtk4 ||
         //      ::windowing::get_etoolkit() == ::windowing::e_toolkit_gtk3)
         //   {
         //      psystemmenu->add_item("Drag to Move", "***move");
         //   }
         //   else
         //   {
         //      psystemmenu->add_item("Move", "***move");

         //   }

         //   if (m_bResizeable)
         //   {

         //      if (::windowing::get_etoolkit() == ::windowing::e_toolkit_gtk4 ||
         //         ::windowing::get_etoolkit() == ::windowing::e_toolkit_gtk3)
         //      {
         //         psystemmenu->add_item("Drag to Size", "***size");
         //      }
         //      else
         //      {
         //         psystemmenu->add_item("Size", "***size");

         //      }

         //   }

         //   psystemmenu->add_separator();

         //   psystemmenu->add_item("About...", "about_box");

         //   psystemmenu->add_separator();

         //   psystemmenu->add_item("Close", "close");

         //   return psystemmenu;

         //}


         // void elemental::set_mouse_capture()
         // {

         //    if (!acme_windowing_window())
         //    {

         //       throw ::exception(error_wrong_state);

         //    }

         //    acme_windowing_window()->set_mouse_capture();

         // }


         // bool elemental::is_mouse_captured()
         // {

         //    if (!acme_windowing_window())
         //    {

         //       throw ::exception(error_wrong_state);

         //    }

         //    return acme_windowing_window()->is_mouse_captured();

         // }


         // bool elemental::has_mouse_capture()
         // {

         //    if (!acme_windowing_window())
         //    {

         //       throw ::exception(error_wrong_state);

         //    }

         //    return acme_windowing_window()->has_mouse_capture();

         // }


         // void elemental::release_mouse_capture()
         // {

         //    if (!acme_windowing_window())
         //    {

         //       throw ::exception(error_wrong_state);

         //    }

         //    acme_windowing_window()->release_mouse_capture();

         // }


   void elemental::on_initialize_particle()
   {


   }


   //void elemental::create_window()
   //{

   //   //auto pwindow = acme_windowing_window();

   //   //pwindow->create_window();

   //}


   void elemental::show_interaction()
   {


   }


   void elemental::hide_interaction()
   {


   }


   //void elemental::create()
   //{


   //}


   //void elemental::show_window()
   //{


   //}


   /*      void elemental::hide_window()
         {


         }*/


         //void elemental::message_loop()
         //{


         //}


   void elemental::implementation_message_loop_step()
   {


   }


   //::payload elemental::do_synchronously(const class time & timeWait)
   //{

   //   do_asynchronously();

   //   auto pmanualresethappening = allocateø manual_reset_happening();

   //   if (m_psequencer)
   //   {

   //      m_psequencer->then([pmanualresethappening](auto psequencer)
   //      {

   //      pmanualresethappening->set_happening();

   //      });

   //   }
   //   else
   //   {

   //      auto pwindow = acme_windowing_window();

   //      auto functionCloseExisting = pwindow->m_functionClose;

   //      pwindow->m_functionClose = [pmanualresethappening, functionCloseExisting](auto pinterchange)
   //         {

   //            if (functionCloseExisting)
   //            {

   //               functionCloseExisting(pinterchange);

   //            }

   //            pmanualresethappening->set_happening();

   //         };

   //   }

   //   if (m_payloadResult.is_new())
   //   {

   //      pmanualresethappening->wait();

   //   }

   //   return m_payloadResult;

   //}


   //void elemental::draw(::nano::graphics::context * pgraphicscontext)
   //{


   //}


   void elemental::on_draw(::nano::graphics::context * pgraphicscontext)
   {


   }


   void elemental::on_char(::i32 iChar)
   {

      //if (iChar == '\t' && m_pacmeuserinteractionaChildren.has_element())
      //{

      //   auto iFind = m_pacmeuserinteractionaChildren.find_first(acme_windowing_window()->aaa_m_pacmeuserinteractionKeyboardFocus);

      //   iFind++;

      //   acme_windowing_window()->aaa_m_pacmeuserinteractionKeyboardFocus = m_pacmeuserinteractionaChildren % iFind;

      //   redraw();

      //}
      //else if (acme_windowing_window()->aaa_m_pacmeuserinteractionKeyboardFocus)
      //{

      //   acme_windowing_window()->aaa_m_pacmeuserinteractionKeyboardFocus->on_char(iChar);

      //}

   }





   void elemental::add_child(::micro::elemental * pelementalChild)
   {

      on_add_child(pelementalChild);

   }


   void elemental::add_button(const ::scoped_string & scopedstrText, enum_dialog_result edialogresult, ::i8 chLetter)
   {

      auto pbutton = allocateø::micro::button();

      pbutton->m_strText = scopedstrText;
      pbutton->id() = edialogresult;
      pbutton->m_edialogresult1 = edialogresult;
      pbutton->m_chLetter = chLetter;
      //pbutton->m_bDefault = bDefault;

      add_child(pbutton);

   }


   ::micro::elemental * elemental::get_child_by_id(const ::atom & atom)
   {

      for (auto & pchild : *m_pacmeuserinteractionaChildren)
      {

         ::pointer<::micro::elemental> pelemental = pchild;

         if (pelemental->id() == atom)
         {

            return pelemental;

         }

      }

      return nullptr;

   }


   //::payload elemental::get_result()
   //{

   //   return m_payloadResult;

   //}


   void elemental::fore_on_mouse_move(::user::mouse * pmouse)
   {

      //if (acme_windowing_window()->m_pacmeuserinteractionHover)
      //{

      //   ::pointer<::micro::elemental> pelemental;

      //   pelemental = acme_windowing_window()->m_pacmeuserinteractionHover;

      //   if (pelemental)
      //   {

      //      pelemental->fore_on_mouse_move(pmouse);

      //      if (pmouse->m_bRet)
      //      {

      //         return;

      //      }

      //   }

      //   //return true;

      //}

     /* if (acme_windowing_window()->m_pacmeuserinteractionMouseCapture
         && acme_windowing_window()->m_pacmeuserinteractionMouseCapture != this)
      {

         ::pointer<::micro::elemental> pelemental;

         pelemental = acme_windowing_window()->m_pacmeuserinteractionMouseCapture;

         if (pelemental)
         {

            pelemental->fore_on_mouse_move(pmouse);

            if (pmouse->m_bRet)
            {

               return;

            }

         }

      }*/

      if (drag_on_mouse_move(pmouse))
      {

         return;

      }

      auto pchild = acme_hit_test(pmouse, ::user::e_zorder_front);

      if (pchild)
      {

         pchild->fore_on_mouse_move(pmouse);

         if (pmouse->m_bRet)
         {

            return;

         }

      }
      else
      {

         if (acme_windowing_window()->m_pacmeuserinteractionHover != this)
         {

            if (acme_windowing_window()->m_pacmeuserinteractionHover)
            {

               acme_windowing_window()->m_pacmeuserinteractionHover->on_mouse_leave();

            }

            acme_windowing_window()->m_pacmeuserinteractionHover = this;

            acme_windowing_window()->m_pacmeuserinteractionHover->on_mouse_enter();

         }

      }

   }


   bool elemental::on_window_mouse_move(const i32_point &point, const i32_point &pointAbsolute)
   {


      if (!m_bMouseOn)
      {

         m_bMouseOn = true;
         
#if defined(WINDOWS_DESKTOP)

         auto hwnd = ::as_HWND(this->operating_system_window());

         TRACKMOUSEEVENT trackmouseevent = { sizeof(TRACKMOUSEEVENT) };
         trackmouseevent.dwFlags = TME_LEAVE;
         trackmouseevent.hwndTrack = hwnd;
         ::TrackMouseEvent(&trackmouseevent);
#endif
         
         on_mouse_enter();

      }

      auto pmouse = create_newø < ::user::mouse >();

      pmouse->m_pointHost = point;

      pmouse->m_pointAbsolute = pointAbsolute;

      fore_on_mouse_move(pmouse);

      //::cast < ::micro::elemental > pelemental = m_pacmeuserinteraction;

      //if (pelemental)
      //{

      //   pelemental->fore_on_mouse_move(pmouse);

      //}

      if (!pmouse->m_bRet)
      {


         //if (pelemental)
         //{

         back_on_mouse_move(pmouse);

         //}

      }

      return pmouse->m_bRet;

   }


   void elemental::back_on_mouse_move(::user::mouse * pmouse)
   {
      //
      // if (acme_windowing_window()->m_pacmeuserinteractionMouseCapture
      //    && acme_windowing_window()->m_pacmeuserinteractionMouseCapture != this)
      // {
      //
      //    ::pointer<::micro::elemental> pelemental;
      //
      //    pelemental = acme_windowing_window()->m_pacmeuserinteractionMouseCapture;
      //
      //    if (pelemental)
      //    {
      //
      //       pelemental->back_on_mouse_move(pmouse);
      //
      //       if (pmouse->m_bRet)
      //       {
      //
      //          return;
      //
      //       }
      //
      //    }
      //
      // }

//      if (drag_on_mouse_move(pmouse))
      // {
      //
      //    return;
      //
      // }

      auto pchild = acme_hit_test(pmouse, ::user::e_zorder_back);

      if (pchild)
      {

         pchild->back_on_mouse_move(pmouse);

         if (pmouse->m_bRet)
         {

            return;

         }

      }
      else if (acme_windowing_window()->m_pacmeuserinteractionHover != this)
      {
         auto pprevious = acme_windowing_window()->m_pacmeuserinteractionHover;
         if (pprevious) pprevious->on_mouse_leave();
         acme_windowing_window()->m_pacmeuserinteractionHover = this;
         on_mouse_enter();
      }


      //return false;

   }


   void elemental::fore_on_left_button_down(::user::mouse * pmouse)
   {

      ::cast<elemental> pchild = acme_hit_test(pmouse, ::user::e_zorder_front);

      if (pchild)
      {

         auto pmainwindow = pchild->micro_main_window();

         if (pmainwindow)
         {

            pmainwindow->m_atomLeftButtonDown = pchild->id();
            pmainwindow->redraw();

         }

      }
      else
      {

         auto pmainwindow = micro_main_window();

         if (pmainwindow)
         {

            pmainwindow->m_atomLeftButtonDown = e_dialog_result_none;

         }

      }

      auto pitemClient = stock_item(e_element_client);

      auto pdragClient = drag(pitemClient);

      if (pdragClient && !pchild)
      {

         if (drag_on_button_down(pitemClient, pmouse))
         {

            return;

         }

      }

      if (::is_set(pchild) && pchild->is_keyboard_focusable())
      {

         pchild->set_keyboard_focus();

      }

      //return false;

   }


   void elemental::back_on_left_button_down(::user::mouse * pmouse)
   {

      ::cast<elemental> pchild = acme_hit_test(pmouse, ::user::e_zorder_back);

      if (pchild)
      {

         auto pmainwindow = pchild->micro_main_window();

         if (pmainwindow)
         {

            pmainwindow->m_atomLeftButtonDown = pchild->id();
            pmainwindow->redraw();

         }

      }
      else
      {

         auto pmainwindow = micro_main_window();

         if (pmainwindow)
         {

            pmainwindow->m_atomLeftButtonDown = e_dialog_result_none;

         }

      }

      //   auto pitemClient = tool().defer_item(e_element_client);
      //
      //   auto pdragClient = drag(pitemClient);
      //
      //   if (pdragClient && !pchild)
      //   {
      //
      //      if (drag_on_button_down(pitemClient, pmouse))
      //      {
      //
      //         return;
      //
      //      }
      //
      //   }

      if (::is_set(pchild) && pchild->is_keyboard_focusable())
      {

         pchild->set_keyboard_focus();

      }

   }


   void elemental::fore_on_left_button_up(::user::mouse * pmouse)
   {

      release_mouse_capture();

      if (drag_on_button_up(pmouse))
      {

         return;

      }

      ::cast<elemental> pchild = acme_hit_test(pmouse, ::user::e_zorder_front);

      if (pchild)
      {

         auto pmainwindow = pchild->micro_main_window();

         if (pmainwindow)
         {

            pmainwindow->m_atomLeftButtonUp = pchild->id();

            if (pmainwindow->m_atomLeftButtonUp == pmainwindow->m_atomLeftButtonDown
               && pmainwindow->m_atomLeftButtonUp != e_dialog_result_none)
            {

               pmainwindow->m_atomLeftButtonDown = e_dialog_result_none;
               pmainwindow->redraw();
               pmainwindow->on_click(pmainwindow->m_atomLeftButtonUp, pmouse);

               if (pmouse->m_bRet)
               {

                  return;

               }

            }
            else
            {

#ifdef APPLE_IOS

               pmainwindow->on_context_menu(pmouse);

#endif

            }


         }


      }
      else
      {

         auto pmainwindow = micro_main_window();

         if (pmainwindow)
         {

            pmainwindow->m_atomLeftButtonUp = e_dialog_result_none;

         }

      }


      if (drag_on_button_up(pmouse))
      {

         return;

      }

   }


   void elemental::back_on_left_button_up(::user::mouse * pmouse)
   {
      at_end_of_scope
      {
         auto pmain = micro_main_window();
         if (pmain)
         {
            pmain->m_atomLeftButtonDown = e_dialog_result_none;
            pmain->redraw();
         }
      };


      release_mouse_capture();

      //   if (drag_on_button_up(pmouse))
      //   {
      //
      //      return;
      //
      //   }

      ::cast<elemental> pchild = acme_hit_test(pmouse, ::user::e_zorder_back);

      if (pchild)
      {

         auto pmainwindow = pchild->micro_main_window();

         if (pmainwindow)
         {

            pmainwindow->m_atomLeftButtonUp = pchild->id();

            if (pmainwindow->m_atomLeftButtonUp == pmainwindow->m_atomLeftButtonDown
               && pmainwindow->m_atomLeftButtonUp != e_dialog_result_none)
            {

               pmainwindow->m_atomLeftButtonDown = e_dialog_result_none;
               pmainwindow->redraw();
               pmainwindow->on_click(pmainwindow->m_atomLeftButtonUp, pmouse);

            }
            else
            {

#ifdef APPLE_IOS

               pmainwindow->on_context_menu(pmouse);

#endif

            }


         }


      }
      else
      {

         auto pmainwindow = micro_main_window();

         if (pmainwindow)
         {

            pmainwindow->m_atomLeftButtonUp = e_dialog_result_none;

         }

      }


      //   if (drag_on_button_up(pmouse))
      //   {
      //
      //      return true;
      //
      //   }

         //return false;
   }


   void elemental::fore_on_right_button_down(::user::mouse * pmouse)
   {

      auto pchild = acme_hit_test(pmouse, ::user::e_zorder_front);

      if (pchild)
      {

         auto pmainwindow = micro_main_window();

         if (pmainwindow)
         {

            pmainwindow->m_atomRightButtonDown = pchild->id();

         }

      }
      else
      {

         auto pmainwindow = micro_main_window();

         if (pmainwindow)
         {

            pmainwindow->m_atomRightButtonDown = e_dialog_result_none;

         }

      }


      if (::is_set(pchild) && pchild->is_keyboard_focusable())
      {

         pchild->set_keyboard_focus();

      }

      //return false;

   }


   void elemental::back_on_right_button_down(::user::mouse * pmouse)
   {

      ::cast<elemental> pchild = acme_hit_test(pmouse, ::user::e_zorder_back);

      if (pchild)
      {

         auto pmainwindow = micro_main_window();

         if (pmainwindow)
         {

            pmainwindow->m_atomRightButtonDown = pchild->id();

         }

      }
      else
      {

         auto pmainwindow = micro_main_window();

         if (pmainwindow)
         {

            pmainwindow->m_atomRightButtonDown = e_dialog_result_none;

         }

      }


      if (::is_set(pchild) && pchild->is_keyboard_focusable())
      {

         pchild->set_keyboard_focus();

      }

      //return false;

   }


   void elemental::fore_on_right_button_up(::user::mouse * pmouse)
   {

      information("user::micro::elemental::fore_on_right_button_up");

      release_mouse_capture();

      ::cast<elemental> pchild = acme_hit_test(pmouse, ::user::e_zorder_front);

      if (pchild)
      {

         auto pmainwindow = micro_main_window();

         if (pmainwindow)
         {

            pmainwindow->m_atomRightButtonUp = pchild->id();

         }

      }
      else
      {

         auto pmainwindow = micro_main_window();

         if (pmainwindow)
         {

            pmainwindow->m_atomRightButtonUp = e_dialog_result_none;

         }

      }

      auto pmainwindow = micro_main_window();

      if (pmainwindow)
      {

         if (pmainwindow->m_atomRightButtonUp == pmainwindow->m_atomRightButtonDown)
         {

            pmainwindow->on_right_click(pmainwindow->m_atomRightButtonUp, pmouse);

         }

      }

      //return false;

   }


   void elemental::back_on_right_button_up(::user::mouse * pmouse)
   {

      information("user::micro::elemental::back_on_right_button_up");

      release_mouse_capture();

      ::cast<elemental> pchild = acme_hit_test(pmouse, ::user::e_zorder_back);

      if (pchild)
      {

         auto pmainwindow = micro_main_window();

         if (pmainwindow)
         {

            pmainwindow->m_atomRightButtonUp = pchild->id();

         }

      }
      else
      {

         auto pmainwindow = micro_main_window();

         if (pmainwindow)
         {

            pmainwindow->m_atomRightButtonUp = e_dialog_result_none;

         }

      }

      auto pmainwindow = micro_main_window();

      if (pmainwindow)
      {

         if (pmainwindow->m_atomRightButtonUp == pmainwindow->m_atomRightButtonDown)
         {

            pmainwindow->on_right_click(pmainwindow->m_atomRightButtonUp, pmouse);

         }

      }

      //return false;

   }

   void elemental::on_context_menu(::user::mouse * pmouse)
   {


   }


   void elemental::on_character(::user::key * pkey)
   {



   }


   void elemental::on_key_down(::user::key * pkey)
   {



   }


   void elemental::on_mouse_wheel(::i32 iDelta, const ::i32_point & pointHost)
   {

      (void)iDelta;
      (void)pointHost;

   }


   void elemental::on_key_up(::user::key * pkey)
   {


   }


   void elemental::on_create()
   {
      
      
   }


   void elemental::on_click(const ::payload & payload, ::user::mouse * pmouse)
   {

      //return false;

   }


   void elemental::on_right_click(const ::payload & payload, ::user::mouse * pmouse)
   {

      //return false;

   }


   //bool elemental::is_active()
   //{

   //   return false;

   //}


   //void elemental::set_active()
   //{


   //}


   //void elemental::draw_children(::nano::graphics::context * pgraphicscontext)
   //{


   //}


   //void elemental::delete_drawing_objects()
   //{


   //}


   //bool elemental::get_dark_mode()
   //{

   //   return false;

   //}


   /*       void elemental::create_drawing_objects()
          {


          }*/


          //void elemental::update_drawing_objects()
          //{


          //}


          //::i32_point elemental::origin()
          //{

          //   throw ::exception(error_wrong_state);

          //   return {};

          //}


   ::shift_int elemental::host_to_client()
   {

      return -client_to_host();

   }


   ::shift_int elemental::client_to_host()
   {

      if (is_host_top_level())
      {

         return {};

      }

      auto p = m_rectangle.top_left();

      if (m_pacmeuserinteractionParent
         && !m_pacmeuserinteractionParent->is_host_top_level())
      {

         m_pacmeuserinteractionParent->client_to_host()(p);

      }

      return p;

   }


   ::shift_int elemental::absolute_to_client()
   {

      return -client_to_host();

   }


   ::shift_int elemental::client_to_absolute()
   {

      if (system()->acme_windowing()->get_ewindowing() == ::windowing::e_windowing_wayland)
      {

         return {};

      }

      auto r = get_window_rectangle();

      return r.top_left();

   }


   ::i32_point elemental::origin()
   {
      auto r = get_window_rectangle();

      return r.top_left();

   }


   ::i32_rectangle elemental::get_client_rectangle()
   {

      auto r = get_rectangle();

      information("elemental::get_client_rectangle get_rectangle {}", r);

      r.offset(-r.top_left());

      return r;

   }


   void elemental::set_rectangle(const ::i32_rectangle & rectangle)
   {

      m_rectangle = rectangle;

   }


   ::micro::elemental * elemental::micro_parent()
   {

      return m_pacmeuserinteractionParent.raw_cast<::micro::elemental>();

   }


   ::collection::count elemental::micro_button_count()
   {

      ::collection::count c = 0;
      
      if(m_pacmeuserinteractionaChildren)
      {
         
         for (auto & pinteraction : *m_pacmeuserinteractionaChildren)
         {
            
            auto pbutton = pinteraction.cast<::micro::button>();
            
            if (pbutton)
            {
               
               c++;
               
            }
            
         }
         
      }

      return c;

   }


   ::micro::button * elemental::micro_button_at(::collection::index i)
   {

      ::collection::count c = 0;

      for (auto & pinteraction : *m_pacmeuserinteractionaChildren)
      {

         auto pbutton = pinteraction.cast<::micro::button>();

         if (pbutton)
         {

            if (i == c)
            {

               return pbutton;

            }

            c++;

         }

      }

      return nullptr;

   }


   //::i32_point elemental::try_absolute_mouse_position(const ::i32_point & point)
   //{

   //   auto p = point;

   //   client_to_absolute()(p);

   //   return p;

   //}


   //void elemental::drag_set_mouse_capture()
   //{

   //   set_mouse_capture();

   //}


   //bool elemental::on_drag_start(::i32_point & point, ::item * pitem)
   //{

   //   if (pitem->m_item.m_eelement == e_element_client)
   //   {

   //      auto pdrag = drag(pitem);

   //      if (defer_perform_entire_reposition_process(pdrag->m_pmouse))
   //      {

   //         return false;

   //      }

   //      point = origin();

   //      return true;

   //   }

   //   return false;

   //}


   //::i32_point elemental::drag_mouse_cursor_position(::item * pitem, const ::i32_point & point)
   //{

   //   //auto p = try_absolute_mouse_position(point);

   //   //return p;

   //   return point;

   //}


   //bool elemental::drag_shift(::item * pitem, ::user::mouse * pmouse)
   //{

   //   if (pitem->m_item.m_eelement == e_element_client)
   //   {

   //      auto point = drag_point(pitem, pmouse);

   //      set_position(point);

   //      return true;

   //   }

   //   return false;

   //}


   //bool elemental::drag_hover(::item * pitem)
   //{

   //   if (pitem->m_item.m_eelement == e_element_client)
   //   {

   //      set_cursor(e_cursor_hand);

   //      return true;

   //   }
   //   else if (pitem->m_item.m_eelement == e_element_resize)
   //   {

   //      set_cursor(e_cursor_size_bottom_right);

   //      return true;

   //   }

   //   return false;

   //}


   //void elemental::drag_release_capture()
   //{

   //   release_mouse_capture();

   //}


   //void elemental::drag_set_cursor(::item * pitem)
   //{

   //   auto pdrag = drag(pitem);

   //   set_cursor(pdrag->m_ecursor);

   //}


   /*   ::payload elemental::get_result()
      {

         return {};

      }*/


      //void elemental::on_mouse_move(::user::mouse * pmouse)
      //{


      //}


      //void elemental::on_left_button_down(::user::mouse * pmouse)
      //{


      //}


      //void elemental::on_left_button_up(::user::mouse * pmouse)
      //{


      //}


      //void elemental::on_click(const ::payload & payload, ::user::mouse * pmouse)
      //{


      //}


      //void elemental::on_right_button_down(::user::mouse * pmouse)
      //{


      //}


      //void elemental::on_right_button_up(::user::mouse * pmouse)
      //{


      //}


      //void elemental::on_right_click(const ::payload & payload, ::user::mouse * pmouse)
      //{


      //}


   void elemental::set_position(const ::i32_point & point)
   {

      acme_windowing_window()->set_position(point);

   }


   void elemental::display_temporary_file_with_text(const ::scoped_string & scopedstr)
   {

      string strAppId;

      strAppId = application()->m_strAppId;

      ::file::path pathFolder = directory_system()->home() / "application" / strAppId / "details";

      auto pathDetails = file_system()->time_put_contents(pathFolder, "details", "txt", scopedstr);

      node()->shell_open(pathDetails, "");

   }


   void elemental::destroy()
   {

      //if (m_psequencer)
      //{

      //   m_psequencer->on_sequence();

      //   m_psequencer.release();

      //}

      if (m_pacmeuserinteractionParent)
      {

         if (m_pacmeuserinteractionParent->m_pacmeuserinteractionaChildren)
         {

            m_pacmeuserinteractionParent->m_pacmeuserinteractionaChildren->erase(this);


         }

      }

      ::acme::user::interaction::destroy();
      //::user::drag_client::destroy();
      //::conversation::destroy();

      //system()->erase_signal_handler(this);

   }


   //void elemental::create_interaction(::user::elemental * puserinteractionParent, const ::atom & atom)
   //{

   //   if (!atom.is_empty())
   //   {

   //      id() = atom;

   //   }

   //   ::e_status estatus;

   //   if (!puserinteractionParent)
   //   {

   //      create_host();

   //   }
   //   else
   //   {

   //      create_child(puserinteractionParent);

   //   }

   //}


   //void elemental::create_control(::user::elemental * puserinteractionParent, const ::atom & atom)
   //{

   //   id() = atom;

   //   create_child(puserinteractionParent);

   //}


   //void elemental::on_position_window()
   //{


   //}


   /*void elemental::on_size_window()
   {


   }*/


   void elemental::redraw()
   {

      acme_windowing_window()->redraw();

   }


   //void elemental::get_client_rectangle(::i32_rectangle & rectangle)
   //{


   //}


   i32_rectangle elemental::get_rectangle()
   {

      return m_rectangle;

   }


   bool elemental::on_window_create(::user::window_create_t * pwindowcreate)
   {

      return true;

   }


   void elemental::on_window_position(const ::i32_point & point)
   {

      //information("::acme::user::interaction::on_window_size()");

      m_rectangle.set_top_left(point);


   }


   void elemental::on_window_size(const ::i32_size & size)
   {

      //information("::acme::user::interaction::on_window_size()");

      m_rectangle.set_size(size);


      on_elemental_layout();


   }


   void elemental::on_elemental_layout()
   {


   }

   // void elemental::set_mouse_capture()
   //{

   //   acme_windowing_window()->set_mouse_capture();

   //}


   //bool elemental::has_mouse_capture()
   //{

   //   return acme_windowing_window()->has_mouse_capture();

   //}


   //void elemental::release_mouse_capture()
   //{


   //}


   void elemental::set_cursor(enum_cursor ecursor)
   {


   }


   void elemental::synchronize_composited_micro_window()
   {


   }


   //void elemental::_run_modal_loop()
   //{


   //}


   bool elemental::is_popup_window() const
   {

      return false;

   }


   void elemental::handle(::topic * ptopic, ::handler_context * phandlercontext)
   {

      if (ptopic->id() == id_operating_system_user_color_change)
      {

         redraw();

      }
      else if (ptopic->id() == id_set_application_dark_mode)
      {

         redraw();

      }
      else if (ptopic->id() == id_application_dark_mode_change)
      {

         redraw();

      }

   }


   //void elemental::do_asynchronously()
   //{

   //   ::pointer<::acme::windowing::window> pwindow = acme_windowing_window();

   //   auto procedure = [pwindow]()
   //      {

   //         pwindow->create_window();

   //         pwindow->show_window();

   //      };

   //   if (is_main_thread())
   //   {

   //      procedure();

   //   }
   //   else
   //   {

   //      user_post(procedure);

   //   }

   //}


   //::micro::elemental * elemental::acme_user_interaction()
   //{

   //   return this;

   //}


   //::acme::windowing::window * elemental::acme_windowing_window()
   //{

   //   if (!acme_windowing_window())
   //   {

   //      if (m_pacmeuserinteractionParent)
   //      {

   //         return m_pacmeuserinteractionParent->acme_windowing_window();

   //      }

   //      constructø(acme_windowing_window());

   //   }

   //   return acme_windowing_window();

   //}


   //void elemental::get_text_selection(character_count & iBeg, character_count & iEnd) const
   //{


   //}


   //void elemental::get_text_selection(character_count & iBeg, character_count & iEnd, character_count & iComposingStart, character_count & iComposingEnd) const
   //{


   //}


   //::collection::index elemental::plain_edit_sel_to_column(::draw2d::graphics_pointer & pdraw2dgraphics, character_count iSel)
   //{

   //   return -1;

   //}


   //::collection::index elemental::plain_edit_sel_to_column_x(::draw2d::graphics_pointer & pdraw2dgraphics, character_count iSel, ::i32 & x)
   //{

   //   return -1;

   //}


   //::collection::index elemental::plain_edit_sel_to_line(::draw2d::graphics_pointer & pdraw2dgraphics, character_count iSel)
   //{

   //   return -1;

   //}


   //::collection::index elemental::plain_edit_sel_to_line_x(::draw2d::graphics_pointer & pdraw2dgraphics, character_count iSel, ::i32 & x)
   //{

   //   return -1;

   //}


   //character_count elemental::plain_edit_line_column_to_sel(::draw2d::graphics_pointer & pdraw2dgraphics, ::collection::index iLine, ::collection::index iColumn)
   //{

   //   return -1;

   //}


   //character_count elemental::plain_edit_line_x_to_sel(::draw2d::graphics_pointer & pdraw2dgraphics, ::collection::index iLine, ::i32 x)
   //{

   //   return -1;

   //}


   //::collection::index elemental::plain_edit_char_to_line(::draw2d::graphics_pointer & pdraw2dgraphics, character_count iSel)
   //{

   //   return -1;

   //}


   ::trace_statement & elemental::raw_trace_statement_prefix(::trace_statement & statement) const
   {

      ::string strType = ::platform::type(this).name();

      statement << strType;

      ::string strAtom = id().as_string();

      if (strAtom.has_character() && strAtom != strType)
      {
         statement << "=" << strAtom;
      }

      statement << "  ";

      return statement;

   }


} // namespace micro
