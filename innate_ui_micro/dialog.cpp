#include "platform.h"
#include "button.h"
#include "dialog.h"
#include "innate_ui.h"
#include "acme/nano/nano.h"
#include "acme/platform/system.h"
#include "acme/user/user/mouse.h"
#include "acme/windowing/display.h"
#include "acme/windowing/window.h"
#include "acme/windowing/windowing.h"


namespace innate_ui_micro
{


   micro_dialog_window::micro_dialog_window()
   {

      m_bMinimizeBox = false;
      m_bMaximizeBox = false;
      m_bResizeable = false;

   }


   micro_dialog_window::~micro_dialog_window()
   {

   }


   void micro_dialog_window::on_before_create_window(::acme::windowing::window * pacmewindowingwindow)
   {

      ::micro::dialog::on_before_create_window(pacmewindowingwindow);

      m_bMinimizeBox = false;
      m_bMaximizeBox = false;
      m_bResizeable = false;

      if (m_pdialogInnate)
      {

         m_bStartCentered = m_pdialogInnate->m_bStartCentered;

      }

      auto r = m_rectangle;

      if (r.width() <= 0 || r.height() <= 0)
      {

         r = ::i32_rectangle(100, 100, 520, 300);
         m_rectangle = r;

      }

      pacmewindowingwindow->m_pointWindow = r.origin();
      pacmewindowingwindow->m_sizeWindow = r.size();

   }


   void micro_dialog_window::on_click(const ::payload & payload, ::user::mouse * pmouse)
   {

      if (m_pdialogInnate)
      {

         m_pdialogInnate->handle_button_click(payload);

      }

      if (pmouse)
      {

         pmouse->m_bRet = true;

      }

   }


   void micro_dialog_window::on_window_close()
   {

      destroy_window();

   }


   dialog::dialog()
   {

   }


   dialog::~dialog()
   {

      if (m_pmicrodialog)
      {

         m_pmicrodialog->m_pdialogInnate = nullptr;

      }

   }


   void dialog::create()
   {

      system()->nano()->graphics();

      construct_newø(m_pmicrodialog);

      m_pmicrodialog->m_pdialogInnate = this;

      m_pelemental = m_pmicrodialog;

      system()->innate_ui()->add_top_level_window(this);

   }


   void dialog::destroy_window()
   {

      if (m_pmicrodialog)
      {

         m_pmicrodialog->destroy_window();

         m_bNativeWindowCreated = false;

      }

   }


   void dialog::show()
   {

      if (!m_pmicrodialog)
      {

         return;

      }

      if (!m_bNativeWindowCreated)
      {

         m_bNativeWindowCreated = true;

         m_pmicrodialog->create_window(e_parallelization_synchronous);

      }

      m_pmicrodialog->display(m_bStartCentered ? e_display_center : e_display_normal, {});

      if (m_pmicrodialog->m_pacmewindowingwindow)
      {

         m_pmicrodialog->m_pacmewindowingwindow->redraw();

      }

   }


   void dialog::hide()
   {

      if (m_pmicrodialog)
      {

         m_pmicrodialog->hide_interaction();

      }

   }


   void dialog::center()
   {

      m_bStartCentered = true;

      if (m_pmicrodialog)
      {

         m_pmicrodialog->m_bStartCentered = true;

         auto sizeScreen = system()->acme_windowing()->acme_display()->get_main_screen_size();

         if (sizeScreen.cx > 0 && sizeScreen.cy > 0 && m_size.cx > 0 && m_size.cy > 0)
         {

            m_point.x = maximum(0, (sizeScreen.cx - m_size.cx) / 2);
            m_point.y = maximum(0, (sizeScreen.cy - m_size.cy) / 2);

            _sync_rectangle();

         }

      }

   }


   void dialog::set_text(const ::scoped_string & scopedstr)
   {

      ::innate_ui_micro::window::set_text(scopedstr);

      if (m_pmicrodialog)
      {

         m_pmicrodialog->m_strText = m_strText;

      }

   }


   void dialog::adjust_for_client_size(const ::i32_size & size)
   {

      set_size(size);

      if (m_bNativeWindowCreated && m_pmicrodialog && m_pmicrodialog->m_pacmewindowingwindow)
      {

         m_pmicrodialog->m_pacmewindowingwindow->set_size(size);

      }

   }


   ::atom dialog::register_button(button * pbutton)
   {

      ::atom atomId = "innate_ui_micro_btn_" + ::as_string(m_iNextButtonId++);

      m_buttona.add(pbutton);

      return atomId;

   }


   void dialog::handle_button_click(const ::payload & payload)
   {

      auto atomClicked = payload.as_atom();

      for (auto & pbutton : m_buttona)
      {

         if (pbutton && pbutton->m_pmicrobutton && pbutton->m_pmicrobutton->id() == atomClicked)
         {

            pbutton->call_on_click();

            return;

         }

      }

   }


} // namespace innate_ui_micro
