#include "platform.h"
#include "button.h"
#include "dialog.h"
#include "icon.h"
#include "innate_ui.h"
#include "still.h"
#include "window.h"


IMPLEMENT_FACTORY(innate_ui_micro)
{

   pfactory->add_factory_item < ::innate_ui_micro::window, ::innate_ui::window >();
   pfactory->add_factory_item < ::innate_ui_micro::dialog, ::innate_ui::dialog >();
   pfactory->add_factory_item < ::innate_ui_micro::button, ::innate_ui::button >();
   pfactory->add_factory_item < ::innate_ui_micro::still, ::innate_ui::still >();
   pfactory->add_factory_item < ::innate_ui_micro::icon, ::innate_ui::icon >();
   pfactory->add_factory_item < ::innate_ui_micro::innate_ui, ::innate_ui::innate_ui >();

}
