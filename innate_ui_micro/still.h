#pragma once


#include "window.h"
#include "acme/innate_ui/still.h"
#include "acme/user/micro/still.h"


namespace innate_ui_micro
{


   class CLASS_DECL_INNATE_UI_MICRO micro_still_elemental :
      virtual public ::micro::still
   {
   public:


      ::f64                                  m_dFontSizeEm = 1.0;
      ::i32                                  m_iFontWeight = 400;
      ::pointer < ::nano::graphics::font >   m_pfontCustom;


      micro_still_elemental();
      ~micro_still_elemental() override;


      void on_draw(::nano::graphics::context * pgraphicscontext) override;
      ::pointer < ::nano::graphics::font > get_effective_font();


   };


   class CLASS_DECL_INNATE_UI_MICRO still :
      virtual public ::innate_ui_micro::window,
      virtual public ::innate_ui::still
   {
   public:


      ::pointer < micro_still_elemental >    m_pmicrostill;
      bool                                   m_bIcon = false;


      still();
      ~still() override;


      void create_child(::innate_ui::window * pwindowParent) override;
      void create_icon_still(::innate_ui::window * pwindowParent) override;

      void set_icon(::innate_ui::icon * picon) override;
      void set_font_size(::f64 dSizeEm) override;
      void set_font_weight(::i32 iWeight) override;
      void layout() override;


   };


} // namespace innate_ui_micro
