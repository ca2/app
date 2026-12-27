#include "platform.h"
#include "button.h"
#include "dialog.h"


namespace innate_ui_berg
{


   button::button()
   {

   }


   button::~button()
   {

   }


   void button::create_child(::innate_ui::window * pwindowParent)
   {

      ::innate_ui_berg::window::create_child(pwindowParent);

      if (auto pdialogParent = dynamic_cast<::innate_ui_berg::dialog *>(pwindowParent))
      {

         pdialogParent->register_button(this);

         if (pdialogParent->m_pbergdialog)
         {

            realize_on_dialog(pdialogParent->m_pbergdialog);

         }

      }

   }


   void button::realize_on_dialog(berg_dialog_window * pbergdialog)
   {

      if (!pbergdialog || m_pbergbutton)
      {

         return;

      }

      construct_newø(m_pbergbutton);

      m_puserinteraction = m_pbergbutton;

      m_pbergbutton->create_child(pbergdialog);

      if (m_strText.has_character())
      {

         m_pbergbutton->set_window_text(m_strText);

      }

      ::pointer<button> holdButton(this);

      m_pbergbutton->m_callbackOnClick =
         [holdButton](::user::interaction *, ::item *, ::user::activation_token *) -> bool
         {

            holdButton->call_on_click();

            return true;

         };

      m_pbergbutton->display(e_display_normal);

   }


} // namespace innate_ui_berg
