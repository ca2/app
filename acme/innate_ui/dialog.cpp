// Created by camilo on 2024-09-13 00:05 <3ThomasBorregaardSorensen!!
#include "platform.h"
#include "dialog.h"


namespace innate_ui
{


   dialog::dialog()
   {


   }


   dialog::~dialog()
   {

   }


   void dialog::create()
   {

      ::innate_ui::window::create();

   }


   void dialog::set_dialog_style(::user::enum_dialog edialog)
   {

      m_edialog = edialog;

   }


} // namespace innate_ui
