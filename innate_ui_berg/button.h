#pragma once


#include "window.h"
#include "acme/innate_ui/button.h"
#include "aura/user/user/button.h"


namespace innate_ui_berg
{


   class berg_dialog_window;


   class CLASS_DECL_INNATE_UI_BERG button :
      virtual public ::innate_ui_berg::window,
      virtual public ::innate_ui::button
   {
   public:


      ::pointer < ::user::button >   m_pbergbutton;


      button();
      ~button() override;


      void create_child(::innate_ui::window * pwindowParent) override;
      void realize_on_dialog(berg_dialog_window * pbergdialog);


   };


} // namespace innate_ui_berg
