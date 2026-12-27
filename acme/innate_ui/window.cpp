// Created by camilo on 2024-09-12 22:37 <3ThomasBorregaardSorensen!!
#include "platform.h"
#include "innate_ui.h"
#include "window.h"
#include "acme/platform/application.h"
#include "acme/platform/system.h"
#include "acme/prototype/geometry2d/size.h"


namespace innate_ui
{


   window::window()
   {

      m_pwindowParent = nullptr;

   }


   window::~window()
   {

   }


   void window::create()
   {
   }


   void window::create_child(window * pwindowParent)
   {
   }


   void window::destroy_window()
   {
   }


   void window::show()
   {

   }


   void window::hide()
   {

   }


   void window::show_front(::user::activation_token * puseractivationtoken)
   {

      if (::is_null(puseractivationtoken))
      {

         show();

         return;

      }

      show();

   }


   void window::center()
   {


   }


   void window::set_text(const ::scoped_string & scopedstr)
   {



   }


   void window::fit()
   {



   }


   ::f64 window::get_scale_factor()
   {

      return 1.0;

   }


   void window::set_position(const ::i32_point & point)
   {


   }


   void window::set_size(const ::i32_size & size)
   {


   }


   void window::adjust_for_client_size(const ::i32_size & size)
   {

      set_size(size);

   }


   void window::set_icon(icon * picon)
   {


   }


   void window::set_icon_path(const scoped_string & scopedstr, const i32_size & size)
   {

      auto picon = application()->innate_ui_icon(scopedstr, size);

      set_icon(picon);

   }


   ::innate_ui::innate_ui * window::innate_ui()
   {

      auto psystem = system();

      return psystem->innate_ui();

   }


   void window::main_post(const ::procedure & procedure)
   {

      innate_ui()->main_post(procedure);

   }


   void window::main_send(const ::procedure & procedure)
   {

      innate_ui()->main_send(procedure);

   }


   void window::defer_show_system_menu(::user::mouse * pmouse)
   {


   }


   void window::on_size()
   {



   }


} // namespace innate_ui
