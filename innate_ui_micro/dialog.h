#pragma once


#include "window.h"
#include "acme/innate_ui/dialog.h"
#include "acme/user/micro/dialog.h"


namespace innate_ui_micro
{


   class button;


   class CLASS_DECL_INNATE_UI_MICRO micro_dialog_window :
      virtual public ::micro::dialog
   {
   public:


      ::innate_ui_micro::dialog * m_pdialogInnate = nullptr;


      micro_dialog_window();
      ~micro_dialog_window() override;


      void on_before_create_window(::acme::windowing::window * pacmewindowingwindow) override;
      void on_click(const ::payload & payload, ::user::mouse * pmouse) override;
      void on_window_close() override;


   };


   class CLASS_DECL_INNATE_UI_MICRO dialog :
      virtual public ::innate_ui_micro::window,
      virtual public ::innate_ui::dialog
   {
   public:


      ::pointer < micro_dialog_window >      m_pmicrodialog;
      bool                                   m_bStartCentered = false;
      bool                                   m_bNativeWindowCreated = false;
      ::i32                                  m_iNextButtonId = 1000;
      ::pointer_array < button >             m_buttona;


      dialog();
      ~dialog() override;


      void create() override;
      void destroy_window() override;
      void show() override;
      void hide() override;
      void center() override;
      void set_text(const ::scoped_string & scopedstr) override;
      void adjust_for_client_size(const ::i32_size & size) override;

      ::atom register_button(button * pbutton);
      void handle_button_click(const ::payload & payload);


   };


} // namespace innate_ui_micro
