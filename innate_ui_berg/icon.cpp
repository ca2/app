#include "platform.h"
#include "icon.h"
#include "acme/filesystem/file/memory_file.h"
#include "aura/graphics/image/context.h"
#include "aura/graphics/image/image.h"


namespace innate_ui_berg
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

      auto pmemoryfile = create_memory_file(m_memory);

      m_pimage = image()->load_image(pmemoryfile);

   }


} // namespace innate_ui_berg
