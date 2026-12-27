#pragma once


#include "acme/innate_ui/innate_ui.h"


namespace innate_ui_berg
{


   class CLASS_DECL_INNATE_UI_BERG innate_ui :
      virtual public ::innate_ui::innate_ui
   {
   public:


      innate_ui();
      ~innate_ui() override;


      void on_initialize_particle() override;


   };


} // namespace innate_ui_berg
