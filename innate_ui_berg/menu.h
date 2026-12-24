#pragma once


#include "acme/innate_ui/menu.h"
#include "acme/platform/application_menu.h"


namespace innate_ui_berg
{


   class CLASS_DECL_INNATE_UI_BERG menu :
      virtual public ::innate_ui::menu
   {
   public:


      ::pointer < ::application_menu >    m_papplicationmenu;
      ::i32                               m_iDefaultCommandId = 0;


      menu();
      ~menu() override;


      void add_item(const ::scoped_string & scopedstr, int iId) override;
      void add_separator() override;
      void set_default_menu_item_command_id(::i32 iDefaultMenuItemCommandId) override;
      void erase_menu_item_by_command_id(::i32 iCommandId) override;
      void track_popup_menu(const ::operating_system::window & operatingsystemwindow, const ::function<void(::i32)> & functionOnActionId) override;


   };


} // namespace innate_ui_berg
