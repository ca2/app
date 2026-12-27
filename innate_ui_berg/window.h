#pragma once


#include "acme/innate_ui/window.h"


namespace innate_ui_berg
{


   class CLASS_DECL_INNATE_UI_BERG window :
      virtual public ::innate_ui::window
   {
   public:


      ::pointer < ::user::interaction >   m_puserinteraction;
      ::i32_point                         m_point;
      ::i32_size                          m_size;
      ::string                            m_strText;


      window();
      ~window() override;


      void create() override;
      void create_child(::innate_ui::window * pwindowParent) override;
      void destroy_window() override;

      void show() override;
      void hide() override;
      void center() override;

      void set_text(const ::scoped_string & scopedstr) override;
      void set_position(const ::i32_point & point) override;
      void set_size(const ::i32_size & size) override;

      virtual void _sync_placement();


   };


} // namespace innate_ui_berg
