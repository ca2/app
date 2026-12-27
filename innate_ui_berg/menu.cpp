#include "platform.h"
#include "menu.h"
#include "apex/message/channel.h"
#include "acme/platform/application.h"
#include "apex/message/command.h"
#include "aura/user/menu/track_popup.h"
#include "aura/user/user/interaction.h"
#include "berg/platform/application.h"
#include <cstdlib>


namespace innate_ui_berg
{


   class menu_command_channel :
      virtual public ::channel
   {
   public:

      ::function<void(::i32)> m_functionOnActionId;

      void route_command(::message::command * pcommand, bool bRouteToKeyDescendant = false) override
      {

         if (pcommand && m_functionOnActionId)
         {

            ::string strId = pcommand->command_id().as_string();

            if (strId.begins_eat("innate_ui_berg_menu::"))
            {

               ::i32 iId = atoi(strId.c_str());

               m_functionOnActionId(iId);

               pcommand->m_bRet = true;

               return;

            }

         }

         ::channel::route_command(pcommand, bRouteToKeyDescendant);

      }

   };


   menu::menu()
   {

   }


   menu::~menu()
   {

   }


   void menu::add_item(const ::scoped_string & scopedstr, int iId)
   {

      if (!m_papplicationmenu)
      {

         construct_newø(m_papplicationmenu);

         m_papplicationmenu->m_bPopup = true;
         m_papplicationmenu->m_strName = "Menu";

      }

      m_papplicationmenu->add_item(false, scopedstr, "innate_ui_berg_menu::" + ::as_string(iId));

   }


   void menu::add_separator()
   {

      if (!m_papplicationmenu)
      {

         construct_newø(m_papplicationmenu);

         m_papplicationmenu->m_bPopup = true;
         m_papplicationmenu->m_strName = "Menu";

      }

      m_papplicationmenu->add_separator();

   }


   void menu::set_default_menu_item_command_id(::i32 iDefaultMenuItemCommandId)
   {

      m_iDefaultCommandId = iDefaultMenuItemCommandId;

   }


   void menu::erase_menu_item_by_command_id(::i32 iCommandId)
   {

      if (!m_papplicationmenu)
      {

         return;

      }

      ::atom atomTarget("innate_ui_berg_menu::" + ::as_string(iCommandId));

      for (::collection::index i = m_papplicationmenu->get_upper_bound(); i >= 0; --i)
      {

         auto & pitem = m_papplicationmenu->element_at(i);

         if (pitem && pitem->m_atomMenu == atomTarget)
         {

            m_papplicationmenu->erase_at(i);

         }

      }

   }


   void menu::track_popup_menu(const ::operating_system::window & operatingsystemwindow, const ::function<void(::i32)> & functionOnActionId)
   {

      if (!m_papplicationmenu || m_papplicationmenu->is_empty())
      {

         return;

      }

      ::cast<::berg::application> pbergapp = application();

      if (!pbergapp)
      {

         return;

      }

      ::pointer<::user::interaction> ptarget;

      if (auto pacmeMain = pbergapp->main_acme_user_interaction())
      {

         ptarget = pacmeMain;

      }

      if (!ptarget)
      {

         return;

      }

      auto pchannel = create_newø<menu_command_channel>();

      pchannel->m_functionOnActionId = functionOnActionId;

      auto ptrackpopup = allocateø ::menu::track_popup(
         m_papplicationmenu,
         ptarget,
         pchannel);

      ptrackpopup->track({});

   }


} // namespace innate_ui_berg
