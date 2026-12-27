#pragma once


#include "window.h"
#include "acme/innate_ui/still.h"
#include "aura/user/user/still.h"


namespace innate_ui_berg
{


   class berg_dialog_window;


   class CLASS_DECL_INNATE_UI_BERG still :
      virtual public ::innate_ui_berg::window,
      virtual public ::innate_ui::still
   {
   public:


      ::pointer < ::user::still >    m_pbergstill;
      ::image::image_pointer         m_pimageIcon;
      bool                           m_bIcon = false;


      still();
      ~still() override;


      void create_child(::innate_ui::window * pwindowParent) override;
      void create_icon_still(::innate_ui::window * pwindowParent) override;
      void realize_on_dialog(berg_dialog_window * pbergdialog);

      void set_icon(::innate_ui::icon * picon) override;
      void set_font_size(::f64 dSizeEm) override;
      void set_font_weight(::i32 iWeight) override;
      void layout() override;

      void _update_font();


   };


} // namespace innate_ui_berg
