// Created by camilo on 2024-09-13 00:03 <3ThomasBorregaardSorensen!!
#pragma once


#include "window.h"


namespace innate_ui
{


   class CLASS_DECL_ACME dialog :
      virtual public ::innate_ui::window
   {
   public:


      ::user::enum_dialog m_edialog = ::user::e_dialog_none;


      dialog();
      ~dialog() override;


      void create() override;
      virtual void set_dialog_style(::user::enum_dialog edialog);

   };


} // namespace innate_ui
