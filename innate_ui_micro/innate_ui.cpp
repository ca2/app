#include "platform.h"
#include "innate_ui.h"
#include "acme/nano/nano.h"
#include "acme/platform/system.h"


namespace innate_ui_micro
{


   innate_ui::innate_ui()
   {

   }


   innate_ui::~innate_ui()
   {

   }


   void innate_ui::on_initialize_particle()
   {

      ::innate_ui::innate_ui::on_initialize_particle();

      system()->nano()->graphics();

   }


} // namespace innate_ui_micro
