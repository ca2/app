#pragma once


#include "berg/_.h"


#if defined(_innate_ui_berg_project)
#define CLASS_DECL_INNATE_UI_BERG  CLASS_DECL_EXPORT
#else
#define CLASS_DECL_INNATE_UI_BERG  CLASS_DECL_IMPORT
#endif


namespace innate_ui_berg
{

   class innate_ui;
   class window;
   class dialog;
   class button;
   class still;
   class icon;

} // namespace innate_ui_berg
