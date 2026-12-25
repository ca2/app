#include "platform.h"
#include "button.h"
#include "dialog.h"
#include "icon.h"
#include "innate_ui.h"
#include "menu.h"
#include "still.h"
#include "window.h"


IMPLEMENT_FACTORY(innate_ui_berg)
{

   pfactory->add_factory_item < ::innate_ui_berg::window, ::innate_ui::window >();
   pfactory->add_factory_item < ::innate_ui_berg::dialog, ::innate_ui::dialog >();
   pfactory->add_factory_item < ::innate_ui_berg::button, ::innate_ui::button >();
   pfactory->add_factory_item < ::innate_ui_berg::still, ::innate_ui::still >();
   pfactory->add_factory_item < ::innate_ui_berg::icon, ::innate_ui::icon >();
   pfactory->add_factory_item < ::innate_ui_berg::menu, ::innate_ui::menu >();
   pfactory->add_factory_item < ::innate_ui_berg::innate_ui, ::innate_ui::innate_ui >();

}
