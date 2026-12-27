#include "platform.h"
#include "window.h"
#include "aura/user/user/interaction.h"


namespace innate_ui_berg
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

      if (m_puserinteraction)
      {

         m_puserinteraction->destroy_window();

      }

   }


   void window::show()
   {

      if (m_puserinteraction)
      {

         m_puserinteraction->display(e_display_normal);
         m_puserinteraction->set_need_layout();
         m_puserinteraction->set_need_redraw();
         m_puserinteraction->post_redraw();

      }

   }


   void window::hide()
   {

      if (m_puserinteraction)
      {

         m_puserinteraction->display(e_display_hide);

      }

   }


   void window::center()
   {

   }


   void window::set_text(const ::scoped_string & scopedstr)
   {

      m_strText = scopedstr;

      if (m_puserinteraction)
      {

         m_puserinteraction->set_window_text(m_strText);

      }

   }


   void window::set_position(const ::i32_point & point)
   {

      m_point = point;

      _sync_placement();

   }


   void window::set_size(const ::i32_size & size)
   {

      m_size = size;

      _sync_placement();

   }


   void window::_sync_placement()
   {

      if (m_puserinteraction && m_size.cx > 0 && m_size.cy > 0)
      {

         m_puserinteraction->place(::i32_rectangle(m_point, m_size));
         m_puserinteraction->set_need_layout();
         m_puserinteraction->set_need_redraw();

      }

   }


} // namespace innate_ui_berg
