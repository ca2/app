#pragma once


#include "acme/_.h"


#if defined(_innate_ui_micro_project)
#define CLASS_DECL_INNATE_UI_MICRO  CLASS_DECL_EXPORT
#else
#define CLASS_DECL_INNATE_UI_MICRO  CLASS_DECL_IMPORT
#endif


namespace innate_ui_micro
{

   class innate_ui;
   class window;
   class dialog;
   class button;
   class still;
   class icon;

} // namespace innate_ui_micro
