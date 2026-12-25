#pragma once


#include "acme/innate_ui/icon.h"


namespace innate_ui_micro
{


   class CLASS_DECL_INNATE_UI_MICRO icon :
      virtual public ::innate_ui::icon
   {
   public:


      ::pointer < ::nano::graphics::icon >   m_pnanographicsicon;


      icon();
      ~icon() override;


      void _create() override;


   };


} // namespace innate_ui_micro
