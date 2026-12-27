#pragma once


#include "acme/innate_ui/icon.h"


namespace innate_ui_berg
{


   class CLASS_DECL_INNATE_UI_BERG icon :
      virtual public ::innate_ui::icon
   {
   public:


      icon();
      ~icon() override;


      void _create() override;


   };


} // namespace innate_ui_berg
