// Created by camilo on 2024-09-13 01:38 <3ThomasBorregaardSorensen!!
#pragma once


#include "acme/innate_ui/_.h"
#include "acme/platform/department.h"


namespace innate_ui
{

   class CLASS_DECL_ACME innate_ui :
      virtual public ::platform::department
   {
   public:


      ::pointer_array < window > m_windowa;

      innate_ui();
      ~innate_ui() override;


      void on_initialize_particle() override;

      virtual void add_top_level_window(window * pwindow);
      void main_post(const ::procedure & procedure) override;
      void main_send(const ::procedure & procedure) override;


      ::pointer<::innate_ui::menu> load_menu_from_resource(::i32 iMenuResourceId);
      ::pointer<::innate_ui::menu> create_menu();


      virtual ::pointer < ::innate_ui::icon > innate_ui_icon(const ::payload & payloadFile, const ::i32_size & size);
      virtual ::pointer<::innate_ui::icon> try_get_application_icon_from_main_window();

   };


} // namespace innate_ui
