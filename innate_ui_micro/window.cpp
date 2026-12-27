#include "platform.h"
#include "window.h"
#include "acme/user/micro/elemental.h"


namespace innate_ui_micro
{


   window::window()
   {

   }


   window::~window()
   {

   }


   void window::create()
   {

   }


   void window::create_child(::innate_ui::window * pwindowParent)
   {

      m_pwindowParent = pwindowParent;

      if (pwindowParent)
      {

         pwindowParent->m_childa.add(this);

      }

   }


   void window::destroy_window()
   {

      if (m_pelemental)
      {

         m_pelemental->destroy_window();

      }

   }


   void window::show()
   {

   }


   void window::hide()
   {

   }


   void window::center()
   {

   }


   void window::set_text(const ::scoped_string & scopedstr)
   {

      m_strText = scopedstr;

      if (m_pelemental)
      {

         m_pelemental->m_strText = m_strText;

      }

   }


   void window::set_position(const ::i32_point & point)
   {

      m_point = point;

      _sync_rectangle();

   }


   void window::set_size(const ::i32_size & size)
   {

      m_size = size;

      _sync_rectangle();

   }


   void window::_sync_rectangle()
   {

      if (m_pelemental)
      {

         m_pelemental->set_rectangle(::i32_rectangle(m_point, m_size));

      }

   }


} // namespace innate_ui_micro
