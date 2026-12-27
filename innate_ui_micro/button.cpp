#include "platform.h"
#include "button.h"
#include "dialog.h"


namespace innate_ui_micro
{


   button::button()
   {

   }


   button::~button()
   {

   }


   void button::create_child(::innate_ui::window * pwindowParent)
   {

      ::innate_ui_micro::window::create_child(pwindowParent);

      construct_newø(m_pmicrobutton);

      m_pelemental = m_pmicrobutton;

      if (auto pdialogParent = dynamic_cast<::innate_ui_micro::dialog *>(pwindowParent))
      {

         m_pmicrobutton->id() = pdialogParent->register_button(this);

         if (pdialogParent->m_pmicrodialog)
         {

            pdialogParent->m_pmicrodialog->add_child(m_pmicrobutton);

         }

      }

   }


} // namespace innate_ui_micro
