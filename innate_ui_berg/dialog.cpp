#include "platform.h"
#include "button.h"
#include "dialog.h"
#include "innate_ui.h"
#include "still.h"
#include "acme/constant/id.h"
#include "acme/constant/user_message.h"
#include "acme/handler/topic.h"
#include "acme/parallelization/synchronous_lock.h"
#include "acme/platform/application.h"
#include "acme/platform/system.h"
#include "acme/windowing/display.h"
#include "acme/windowing/windowing.h"
#include "berg/user/experience/frame.h"


namespace innate_ui_berg
{


   berg_dialog_window::berg_dialog_window()
   {

      m_bCloseApplicationIfLastVisibleFrame = false;

   }


   berg_dialog_window::~berg_dialog_window()
   {

   }


   void berg_dialog_window::install_message_routing(::channel * pchannel)
   {

      ::simple_frame_window::install_message_routing(pchannel);

      USER_MESSAGE_LINK(::user::e_message_destroy, pchannel, this, &berg_dialog_window::on_message_destroy);

   }


   void berg_dialog_window::on_message_destroy(::message::message * pmessage)
   {

      if (auto * pdialog = m_pdialogInnate)
      {

         m_pdialogInnate = nullptr;

         pdialog->on_dialog_window_destroyed();

      }

   }


   void berg_dialog_window::handle(::topic * ptopic, ::handler_context * phandlercontext)
   {

      if (m_pdialogInnate && ptopic && ptopic->id() == ::id_click)
      {

         m_pdialogInnate->handle_topic(ptopic);

      }

      ::simple_frame_window::handle(ptopic, phandlercontext);

   }


   void berg_dialog_window::on_layout(::draw2d::graphics_pointer & pgraphics)
   {

      ::simple_frame_window::on_layout(pgraphics);

      if (m_pdialogInnate)
      {

         m_pdialogInnate->layout_children();

      }

   }


   dialog::dialog()
   {

   }


   dialog::~dialog()
   {

      if (m_pbergdialog)
      {

         m_pbergdialog->m_pdialogInnate = nullptr;

      }

   }


   void dialog::create()
   {

      // Defer native berg frame creation until show() on a worker thread so we
      // never deadlock main_post() -> user_send() -> main_send().
      system()->innate_ui()->add_top_level_window(this);

   }


   void dialog::set_dialog_style(::user::enum_dialog edialog)
   {

      ::innate_ui::dialog::set_dialog_style(edialog);

      if (m_pbergdialog)
      {

         m_pbergdialog->set_dialog_style(edialog);

      }

   }


   void dialog::destroy_window()
   {

      auto pbergdialog = m_pbergdialog;

      if (pbergdialog)
      {

         m_bCreated = false;

         pbergdialog->post_message(::user::e_message_close);

      }

   }


   void dialog::on_dialog_window_destroyed()
   {

      ::pointer<dialog> hold(this);

      m_bCreated = false;

      m_pbergdialog.release();

      m_puserinteraction.release();

      m_buttona.clear();

      m_childa.clear();

      if (auto psystem = system())
      {

         if (auto pinnateui = psystem->innate_ui())
         {

            _synchronous_lock lock(pinnateui->synchronization());

            pinnateui->m_windowa.erase(this);

         }

      }

   }


   void dialog::show()
   {

      ::pointer<dialog> hold(this);

      application()->fork([hold]()
      {

         hold->_realize_and_show();

      });

   }


   ::i32_size dialog::compute_client_size()
   {

      ::i32 iContentRight = 0;
      ::i32 iContentBottom = 0;

      for (auto & pchild : m_childa)
      {

         if (auto pwindowBerg = dynamic_cast<::innate_ui_berg::window *>(pchild.m_p))
         {

            if (pwindowBerg->m_size.cx > 0 && pwindowBerg->m_size.cy > 0)
            {

               iContentRight = maximum(iContentRight, pwindowBerg->m_point.x + pwindowBerg->m_size.cx);
               iContentBottom = maximum(iContentBottom, pwindowBerg->m_point.y + pwindowBerg->m_size.cy);

            }

         }

      }

      ::i32_size sizeClient = m_sizeClient;

      if (iContentRight > 0)
      {

         sizeClient.cx = maximum(sizeClient.cx, iContentRight + m_iDefaultMargin);

      }

      if (iContentBottom > 0)
      {

         sizeClient.cy = maximum(sizeClient.cy, iContentBottom + m_iDefaultMargin);

      }

      if (sizeClient.cx <= 0 || sizeClient.cy <= 0)
      {

         sizeClient = {520, 280};

      }

      return sizeClient;

   }


   ::i32_size dialog::compute_frame_size(const ::i32_size & sizeClient)
   {

      ::i32 iFrameBorderX = 12;
      ::i32 iFrameBorderY = 44;

      if (m_pbergdialog && m_pbergdialog->m_pframe)
      {

         auto pframe = m_pbergdialog->m_pframe;

         auto rMargin = pframe->m_rectangleMarginNormal;

         iFrameBorderX = maximum(0, rMargin.left + rMargin.right);

         ::i32 iCaptionHeight = pframe->get_caption_height();

         if (iCaptionHeight <= 0)
         {

            iCaptionHeight = 32;

         }

         iFrameBorderY = maximum(0, iCaptionHeight + rMargin.top + rMargin.bottom);

      }

      return {sizeClient.cx + iFrameBorderX, sizeClient.cy + iFrameBorderY};

   }


   void dialog::_realize_and_show()
   {

      if (!m_pbergdialog)
      {

         construct_newø(m_pbergdialog);

         m_pbergdialog->m_pdialogInnate = this;

         m_puserinteraction = m_pbergdialog;

         if (m_edialog != ::user::e_dialog_none)
         {

            m_pbergdialog->set_dialog_style(m_edialog);

         }

         if (m_strText.has_character())
         {

            m_pbergdialog->set_window_text(m_strText);

         }

         auto sizeClient = compute_client_size();
         auto sizeInitialFrame = compute_frame_size(sizeClient);

         m_size = sizeInitialFrame;

         m_pbergdialog->place(::i32_rectangle(m_point, sizeInitialFrame));

         m_pbergdialog->display(e_display_normal);

         m_pbergdialog->set_need_layout();

         m_pbergdialog->create_window(e_parallelization_synchronous);

         m_bCreated = true;

         // Re-apply dialog style and exact frame dimensions now that m_pframe & control box exist.
         if (m_edialog != ::user::e_dialog_none)
         {

            m_pbergdialog->set_dialog_style(m_edialog);

         }

         auto sizeFitted = compute_frame_size(sizeClient);

         if (sizeFitted != m_size)
         {

            m_size = sizeFitted;

            m_pbergdialog->place(::i32_rectangle(m_point, sizeFitted));

         }

         for (auto & pchild : m_childa)
         {

            if (auto pstillBerg = dynamic_cast<::innate_ui_berg::still *>(pchild.m_p))
            {

               pstillBerg->realize_on_dialog(m_pbergdialog);

            }
            else if (auto pbuttonBerg = dynamic_cast<::innate_ui_berg::button *>(pchild.m_p))
            {

               pbuttonBerg->realize_on_dialog(m_pbergdialog);

            }

         }

         m_pbergdialog->add_graphical_output_purpose(m_pbergdialog, ::graphics::e_output_purpose_screen);

      }

      layout_children();

      m_pbergdialog->display(e_display_normal);
      m_pbergdialog->order(e_zorder_top);
      m_pbergdialog->set_need_perform_layout();
      m_pbergdialog->set_need_layout();
      m_pbergdialog->set_need_redraw();
      m_pbergdialog->post_redraw();

   }


   void dialog::hide()
   {

      if (m_pbergdialog)
      {

         m_pbergdialog->display(e_display_hide);

      }

   }


   void dialog::center()
   {

      m_bStartCentered = true;

      auto sizeScreen = system()->acme_windowing()->acme_display()->get_main_screen_size();

      auto sizeTarget = m_size.cx > 0 && m_size.cy > 0 ? m_size : compute_frame_size(compute_client_size());

      if (sizeScreen.cx > 0 && sizeScreen.cy > 0 && sizeTarget.cx > 0 && sizeTarget.cy > 0)
      {

         m_point.x = maximum(0, (sizeScreen.cx - sizeTarget.cx) / 2);
         m_point.y = maximum(0, (sizeScreen.cy - sizeTarget.cy) / 2);

         _sync_placement();

      }

   }


   void dialog::set_text(const ::scoped_string & scopedstr)
   {

      ::innate_ui_berg::window::set_text(scopedstr);

      if (m_pbergdialog)
      {

         m_pbergdialog->set_window_text(m_strText);

      }

   }


   void dialog::adjust_for_client_size(const ::i32_size & size)
   {

      m_sizeClient = size;

      set_size(compute_frame_size(compute_client_size()));

   }


   void dialog::register_button(button * pbutton)
   {

      m_buttona.add(pbutton);

   }


   void dialog::handle_topic(::topic * ptopic)
   {

      for (auto & pbutton : m_buttona)
      {

         if (pbutton && pbutton->m_pbergbutton && ptopic->m_puserelement == pbutton->m_pbergbutton.m_p)
         {

            pbutton->call_on_click();

            ptopic->m_bRet = true;

            return;

         }

      }

   }


   void dialog::layout_children()
   {

      if (!m_pbergdialog)
      {

         return;

      }

      auto rectangleClient = m_pbergdialog->rectangle();

      ::i32_point ptClientOrigin = rectangleClient.top_left();

      if (m_pbergdialog->m_pframe)
      {

         auto pframe = m_pbergdialog->m_pframe;

         auto rMargin = pframe->m_rectangleMarginNormal;

         ptClientOrigin.x = maximum(ptClientOrigin.x, rMargin.left);
         ptClientOrigin.y = maximum(ptClientOrigin.y, pframe->get_caption_height() + rMargin.top);

      }

      for (auto & pchild : m_childa)
      {

         if (auto pwindowBerg = dynamic_cast<::innate_ui_berg::window *>(pchild.m_p))
         {

            if (pwindowBerg->m_puserinteraction && pwindowBerg->m_size.cx > 0 && pwindowBerg->m_size.cy > 0)
            {

               ::i32_point ptOffset = ptClientOrigin + pwindowBerg->m_point;
               pwindowBerg->m_puserinteraction->place(::i32_rectangle(ptOffset, pwindowBerg->m_size));

            }

         }

      }

   }


} // namespace innate_ui_berg
