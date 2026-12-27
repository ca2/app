#include "platform.h"
#include "icon.h"
#include "acme/nano/graphics/icon.h"
#include "acme/nano/nano.h"
#include "acme/platform/system.h"


namespace innate_ui_micro
{


   icon::icon()
   {

   }


   icon::~icon()
   {

   }


   void icon::_create()
   {

      if (m_memory.is_empty())
      {

         return;

      }

      system()->nano()->graphics();

      constructø(m_pnanographicsicon);

      m_pnanographicsicon->load_image_file(m_memory);

   }


} // namespace innate_ui_micro
