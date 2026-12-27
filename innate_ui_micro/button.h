#pragma once


#include "window.h"
#include "acme/innate_ui/button.h"
#include "acme/user/micro/button.h"


namespace innate_ui_micro
{


   class CLASS_DECL_INNATE_UI_MICRO button :
      virtual public ::innate_ui_micro::window,
      virtual public ::innate_ui::button
   {
   public:


      ::pointer < ::micro::button >    m_pmicrobutton;


      button();
      ~button() override;


      void create_child(::innate_ui::window * pwindowParent) override;


   };


} // namespace innate_ui_micro
