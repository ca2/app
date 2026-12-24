#pragma once


#include "window.h"
#include "acme/innate_ui/dialog.h"
#include "berg/user/simple/frame_window.h"


namespace innate_ui_berg
{


   class button;


   class CLASS_DECL_INNATE_UI_BERG berg_dialog_window :
      virtual public ::simple_frame_window
   {
   public:


      dialog * m_pdialogInnate = nullptr;


      berg_dialog_window();
      ~berg_dialog_window() override;


      void install_message_routing(::channel * pchannel) override;
      DECLARE_MESSAGE_HANDLER(on_message_destroy);
      void handle(::topic * ptopic, ::handler_context * phandlercontext) override;
      void on_layout(::draw2d::graphics_pointer & pgraphics) override;


   };


   class CLASS_DECL_INNATE_UI_BERG dialog :
      virtual public ::innate_ui_berg::window,
      virtual public ::innate_ui::dialog
   {
   public:


      ::pointer < berg_dialog_window >       m_pbergdialog;
      ::i32_size                             m_sizeClient;
      ::i32                                  m_iDefaultMargin = 20;
      bool                                   m_bStartCentered = false;
      bool                                   m_bCreated = false;
      ::pointer_array < button >             m_buttona;


      dialog();
      ~dialog() override;


      void create() override;
      void set_dialog_style(::user::enum_dialog edialog) override;
      void destroy_window() override;
      void show() override;
      void hide() override;
      void center() override;
      void set_text(const ::scoped_string & scopedstr) override;
      void adjust_for_client_size(const ::i32_size & size) override;

      void register_button(button * pbutton);
      void handle_topic(::topic * ptopic);
      void on_dialog_window_destroyed();
      ::i32_size compute_client_size();
      ::i32_size compute_frame_size(const ::i32_size & sizeClient);
      void layout_children();
      void _realize_and_show();


   };


} // namespace innate_ui_berg
