#include "platform.h"
#include "menu.h"
#include "interaction.h"
#include "acme/constant/id.h"
#include "acme/constant/timer.h"
#include "acme/constant/user_message.h"
#include "acme/handler/topic.h"
#include "acme/parallelization/synchronous_lock.h"
//#include "acme/platform/timer.h"
#include "acme/prototype/geometry2d/_text_stream.h"
#include "acme/nano/nano.h"
#include "acme/user/menu/menu.h"
#include "aqua/xml/document.h"
#include "aqua/xml/xml.h"
#include "aura/graphics/draw2d/draw2d.h"
#include "aura/graphics/image/image.h"
#include "aura/platform/application.h"
#include "aura/message/user.h"
#include "aura/user/user/button.h"
#include "aura/user/user/calc_size.h"
#include "aura/user/menu/command.h"
#include "aura/windowing/windowing.h"
#include "berg/user/menu/item.h"
#include "berg/user/menu/item_ptra.h"
#include "berg/user/user/style.h"
#include "berg/platform/session.h"
#include "berg/user/user/user.h"


#define SWP_NOSIZE          0x0001
#define SWP_NOMOVE          0x0002




namespace user
{


   menu::menu()
   {

      m_econtroltype = e_control_type_menu;

      m_ewindowflag += e_window_flag_arbitrary_positioning;

      m_bCloseButton = true;

      m_bCloseParentOnClose = true;

      m_bScreenHint = false;

      m_bCursorHint = false;
      m_bAutoDelete = true;
      m_bOwnItem = true;
      m_puserinteractionParent = nullptr;
      m_pchannelNotify = nullptr;
      m_pmenuParent = nullptr;
      m_iHoverSubMenu = -1;
      m_bInline = false;
      m_bMenuOk = false;
      m_pmenuitemSub = nullptr;

      m_bEnableDragClient = true;
      m_bDefaultParentMouseMessageHandling = true;

   }


   menu::menu(::menu::item* pmenuitem)
   {

      m_pmenuitem = pmenuitem;

      m_econtroltype = e_control_type_menu;

      m_ewindowflag += e_window_flag_arbitrary_positioning;

      m_bCloseButton = false;

      m_bCloseParentOnClose = true;

      m_bScreenHint = false;
      m_bCursorHint = false;
      m_iHoverSubMenu = -1;
      m_puserinteractionParent = nullptr;
      m_pchannelNotify = nullptr;
      m_pmenuParent = pmenuitem ? pmenuitem->m_pmenu : nullptr;
      m_pmenuitemSub = nullptr;
      //m_psubmenu = nullptr;
      m_bAutoDelete = true;
      m_bOwnItem = false;
      m_bInline = false;
      m_bMenuOk = false;

      m_bEnableDragClient = true;
      m_bDefaultParentMouseMessageHandling = true;

   }


   menu::~menu()
   {

   }


   ::i64 menu::increment_reference_count()
   {

#if REFERENCING_DEBUGGING 

      auto iStep = m_referencingdebugging.m_preferenceitema->m_iStep;

      if (iStep == 111)
      {

         output_debug_string("iStep=111");

      }

#endif

      auto i = ::object::increment_reference_count();

      return i;

   }


   ::i64 menu::decrement_reference_count()
   {

      return ::object::decrement_reference_count();

   }


   void menu::install_message_routing(::channel* pchannel)
   {

      ::user::interaction::install_message_routing(pchannel);

      USER_MESSAGE_LINK(::user::e_message_create, pchannel, this, &menu::on_message_create);
      USER_MESSAGE_LINK(::user::e_message_destroy, pchannel, this, &menu::on_message_destroy);
      USER_MESSAGE_LINK(::user::e_message_non_client_activate, pchannel, this, &menu::_001OnNcActivate);
      USER_MESSAGE_LINK(::user::e_message_non_client_calc_size, pchannel, this, &menu::on_message_non_client_calculate_size);
      USER_MESSAGE_LINK(::user::e_message_enable, pchannel, this, &menu::_001OnEnable);
      USER_MESSAGE_LINK(::user::e_message_show_window, pchannel, this, &menu::on_message_show_window);
      USER_MESSAGE_LINK(::user::e_message_close, pchannel, this, &menu::on_message_close);
      USER_MESSAGE_LINK(::user::e_message_mouse_activate, pchannel, this, &menu::_001OnMouseActivate);
      USER_MESSAGE_LINK(::user::e_message_activate, pchannel, this, &menu::_001OnActivate);
      USER_MESSAGE_LINK(::user::e_message_non_client_create, pchannel, this, &menu::_001OnNcCreate);

   }


   void menu::update_track_flags(const ::menu::e_track_popup& etrackpopup)
   {

      m_etrackpopup = etrackpopup;

   }


   void menu::update_track_cursor(const ::i32_point& pointCursorHint)
   {

      if (pointCursorHint.is_all(I32_MINIMUM))
      {

         return;

      }

      m_bCursorHint = true;

      m_pointCursorHint = pointCursorHint;

   }


   void menu::update_track_rectangle(const ::i32_rectangle& rectangleScreenHint)
   {

      if (rectangleScreenHint.is_all(I32_MINIMUM))
      {

         return;

      }


      m_bScreenHint = true;

      m_rectangleScreenHint = rectangleScreenHint;

   }


   void menu::track_hints(::menu::track_popup* ptrackpopup)
   {

      if (ptrackpopup->m_rectangleScreenHint.is_all(I32_MINIMUM))
      {

         if (ptrackpopup->m_puserinteractionTarget)
         {

            auto rectangleWindow = ptrackpopup->m_puserinteractionTarget->window_rectangle();

            update_track_rectangle(rectangleWindow);

         }

      }
      else
      {

         update_track_rectangle(ptrackpopup->m_rectangleScreenHint);

      }

      update_track_cursor(ptrackpopup->m_pointCursorHint);

      update_track_flags(ptrackpopup->m_etrackpopup);

      if (m_bCursorHint && !is_window())
      {

         set_position(m_pointCursorHint, ::user::e_layout_sketch);

      }

   }


   bool menu::create_menu(const string_array_base& straCommand, const string_array_base& straCommandTitle)
   {

      if (m_pmenuitem.is_null())
      {

         m_pmenuitem = createø <  ::menu::item  >();

      }

      return m_pmenuitem->create_menu(straCommand, straCommandTitle);

   }


   void menu::destroy()
   {

      if (m_pmenuParent != nullptr)
      {

         if (m_pmenuParent->m_pmenuSubMenu == this)
         {

            m_pmenuParent->m_pmenuSubMenu.release();

         }
         else
         {

            informationf("parent has other Topic Submenu");

         }

      }

      if (m_pmenuSubMenu)
      {

         m_pmenuSubMenu->destroy_window();

         m_pmenuSubMenu.release();

      }

      if (m_pmenuitem)
      {

         ::user::interaction* puserinteractionHost = m_pmenuitem->m_puserinteractionHost;

         if (::is_set(puserinteractionHost))
         {

            bool bErased = puserinteractionHost->m_menua.erase(this) > 0;

            if (bErased && m_pmenuitem->m_pmenuitemParent.is_null())
            {

               m_pmenuitem.defer_destroy_and_release();

            }

         }

         auto puserinteractionOwner = owner_interaction();

         if (::is_set(puserinteractionOwner)
            && puserinteractionOwner != puserinteractionHost)
         {

            bool bErased = puserinteractionOwner->m_menua.erase(this);

            if (bErased && m_pmenuitem->m_pmenuitemParent.is_null())
            {

               m_pmenuitem.defer_destroy_and_release();

            }

         }

         if (::is_set(puserinteractionOwner)
            && ::is_set(puserinteractionOwner->get_wnd())
            && puserinteractionOwner->get_wnd() != puserinteractionHost)
         {

            bool bErased = puserinteractionOwner->get_wnd()->m_menua.erase(this);

            if (bErased && m_pmenuitem->m_pmenuitemParent.is_null())
            {

               m_pmenuitem.defer_destroy_and_release();

            }

         }

      }

      m_pchannelNotify.release();

      m_puserinteractionParent.release();

      m_pmenuParent.release();

      m_pitemClose.release();

      m_pmenuSubMenu.release();

      m_pmenuitemSub.release();

      if (m_ptrackpopup)
      {

         m_ptrackpopup->m_pmenuImplementation.release();

         m_ptrackpopup.release();

      }

      m_menua.defer_destroy();

      if (m_ptrackpopup)
      {

         m_ptrackpopup->m_pmenuImplementation.release();

         m_ptrackpopup.release();

      }

      ::menu::menu::destroy();

      ::user::interaction::destroy();

   }


   bool menu::add_menu(::xml::node* pnode)
   {

      if (m_pmenuitem.is_null())
      {

         m_pmenuitem = createø <  ::menu::item  >();

      }

      if (m_pmenuitem.is_null())
      {

         return false;

      }

      m_bCloseButton = pnode->attribute("close_button").is_empty() ||

         (bool)pnode->attribute("close_button").is_true();


      m_pmenuitem->m_pmenu = this;

      if (!m_pmenuitem->load_menu(pnode))

      {

         return false;

      }

      return true;

   }


   bool menu::load_xml_menu(const ::payload& payload)
   {

      system()->_xml();

      auto pxmldocument = create_newø < ::xml::document >();

      try
      {

         pxmldocument->load(payload);

      }
      catch (const ::exception& exception)
      {

         auto pmessagebox = createø < ::user_interface::message_box >();
         pmessagebox->initialize_message_box(exception, __FUNCTION_FILE_LINE__);

         pmessagebox->display(e_display_normal, {});

         return false;

      }

      return add_menu(pxmldocument->root());

   }


   void menu::on_message_show_window(::message::message* pmessage)
   {

      ::pointer<::message::show_window>pshow(pmessage);

      if (pshow->m_bShow)
      {

         informationf("menu::on_message_show_window bShow = %d", pshow->m_bShow);

         //if (m_puserinteractionParent)
         if (::is_null(get_parent()))
         {

            host_post([this]()
               {

                  set_foreground_window(nullptr);

                  host_post([this]()
                     {

                        set_active_window();

                        bring_to_front();

                        order(e_zorder_top_most);

                     });

               });

         }

      }
      else
      {

         informationf("menu::on_message_show_window bShow = %d", pshow->m_bShow);

      }

   }


   void menu::on_message_destroy(::message::message* pmessage)
   {

   }




   ::menu::item* menu::GetSubMenu(::i32 i)
   {

      return get_menu_item()->m_pmenuitema->element_at(i);

   }


   void menu::defer_initialize_user_menu()
   {

      information() << "::user::menu::defer_initialize_user_menu";

      if (!m_pmenuitem)
      {

         return;

      }

      initialize_user_menu();

   }


   void menu::initialize_user_menu()
   {

      information() << "::user::menu::initialize_user_menu";

      auto psystem = system();

      auto pdraw2d = psystem->draw2d();

      auto pdraw2ddomain = draw2d_domain();

      if (!pdraw2ddomain)
      {

         pdraw2ddomain = pdraw2d->main_draw2d_domain();

      }

      auto pdraw2dgraphics = pdraw2d->create_memory_graphics({}, pdraw2ddomain);

      if (m_bCloseButton)
      {

         if (m_pitemClose.is_null())
         {

            m_pitemClose = allocateø::menu::item();

            m_pitemClose->id() = "close_menu";

            m_pitemClose->m_pmenu = this;

            ::pointer<::user::interaction>pinteraction = m_pitemClose->m_puserinteraction;

            pinteraction = create_menu_button(pdraw2dgraphics, m_pitemClose);

            m_pitemClose->m_puserinteraction = pinteraction;

            //if (!m_pitemClose->m_puserinteraction->create_interaction(this, "close_menu"))
            //if (!m_pitemClose->m_puserinteraction->create_child(this))
            m_pitemClose->m_puserinteraction->create_control(this, m_pitemClose->id());
            //{

            //   return false;

            //}

         }

         ::pointer<::user::button>pbutton = m_pitemClose->m_puserinteraction;

         if (pbutton)
         {

            pbutton->set_stock_icon(e_stock_icon_close);

         }
         else
         {

            m_pitemClose->m_puserinteraction->set_window_text("x");

         }

      }

      m_pmenuitem->create_buttons(pdraw2dgraphics, this);
      //{

      //   ASSERT(false);

      //   return;

      //}

      //if(m_procedureOnAfterInitializeUserMenu)
      //{

      //   information() << "m_procedureOnAfterInitializeUserMenu set. gonna call it...";

      //   m_procedureOnAfterInitializeUserMenu();

      //}

      //m_bNeedPerformLayout = true;
      set_need_perform_layout();

   }


   void menu::set_minimum_width(::i32 iWidth)
   {

      m_sizeMinimum.cx = iWidth;

   }


   bool menu::create_menu(::channel* pchannelNotify, ::user::interaction* puiParent)
   {

      if (m_pmenuitem.is_null())
      {

         m_pmenuitem = createø <  ::menu::item  >();

      }

      set_owner(puiParent);

#if defined(UNIVERSAL_WINDOWS)

      ::string strOwnerInteractionType;

      strOwnerInteractionType = ::platform::type(owner_interaction()).name();

      information() << "::user::menu::create_menu parent window type: " << strOwnerInteractionType;

      auto puserinteractionOwner = owner_interaction();

      puserinteractionOwner->m_menua.add(this);

#elif defined(WINDOWS_DESKTOP) || defined(LINUX) || defined(FREEBSD) || defined(MACOS) || defined(__ANDROID__) || defined(APPLE_IOS) || defined(__SUNOS__) || defined(__APPLE__) || defined(__HAIKU__)

      information() << "::user::menu::create_menu parent window: " << (::iptr)owner_window();

      auto puserinteractionTopOwner = get_owner();

      if (::is_null(puserinteractionTopOwner))
      {

         puserinteractionTopOwner = puiParent;

      }

      if (::is_null(puserinteractionTopOwner))
      {

         throw ::exception(error_wrong_state, "Cannot create menu without an owner or parent interaction");

      }

      puserinteractionTopOwner->m_menua.add(this);

#else

      auto puserinteractionTopOwner = get_owner();

      puserinteractionTopOwner->m_menua.add(this);

#endif

      m_pmenuitem->m_puserinteractionHost = get_owner();

      if (::is_null(pchannelNotify))
      {

         pchannelNotify = owner_interaction();

      }

      m_pchannelNotify = pchannelNotify;

      m_pmatterCommandHandler = pchannelNotify;

      //defer_initialize_user_menu();

      if (!is_window())
      {

         //         ::i32 iStyleEx = 0;
         //
         //         if (puiParent == nullptr)
         //         {
         //
         //
         //         }

         set_tool_window();


#if defined(UNIVERSAL_WINDOWS)

         //create_interaction(puiParent);

         create_interaction(puiParent->top_level());

         //if (!create_interaction(puiParent))
         //{

         //   return false;

         //}

#else
         //auto pusersystem = allocateø ::user::system(iStyleEx, nullptr, nullptr, 0, nullptr, pcreate);

         //if (!create_window_ex(pusersystem, puiParent))
         //if (!create_host())

         //create_host(e_parallelization_asynchronous);
         // 

         //throw todo;
         create_window(e_parallelization_asynchronous);



         //{

         //   return false;

         //}

#endif

//         if (pchannelNotify != nullptr)
//         {
//
//            //set_owner(puiNotify);
//
//
//         }

      }
      else
      {

         //         defer_initialize_user_menu();

      }

      //::user::style_context stylecontext;

      return true;

   }


   bool menu::create_inline_menu(::channel* pchannelNotify, ::user::interaction* puiParent)
   {

      m_bMenuOk = false;

      m_bInline = true;

      if (!create_menu(pchannelNotify, puiParent))
      {

         return false;

      }

      defer_initialize_user_menu();

      update_command(m_pmenuitem);

      m_bMenuOk = true;

      //      create_buttons(m_pmenuitem);

      //on_layout(pdraw2dgraphics);

      //auto rectangleX = puiParent->rectangle();

      //place(rectangleX);

      //display();

      display(e_display_normal,
         { ::user::e_activation_set_foreground | ::user::e_activation_for_context_menu });

      set_need_layout();

      set_need_redraw();

      set_timer(::e_timer_command_probe, 333_ms, nullptr);

      return true;

   }


   bool menu::track_popup_menu(::menu::track_popup* ptrackpopup)
   {

      m_procedureaOnAfterCreate.add([this]()
         {

            display(e_display_normal,
               { ::user::e_activation_set_foreground | ::user::e_activation_for_context_menu,
               nullptr });

            order(e_zorder_top_most);

            set_need_perform_layout();

            set_need_layout();

            set_need_redraw();

            post_redraw();

         });

      track_hints(ptrackpopup);

      add_graphical_output_purpose(this, ::graphics::e_output_purpose_screen);

      display(e_display_normal,
         { ::user::e_activation_set_foreground | ::user::e_activation_for_context_menu,
         nullptr });

      if (!create_menu(ptrackpopup->m_pchannelNotify, ptrackpopup->m_puserinteractionTarget))
      {

         return false;

      }

      m_ptrackpopup = ptrackpopup;

      return true;

   }


   bool menu::contains_menu_item(::menu::item* pitem, bool bRecursive) const
   {

      if (m_pmenuitem.is_null())
      {

         return false;

      }

      return m_pmenuitem->contains_menu_item(pitem, bRecursive);

   }


   //void menu::layout_menu(::draw2d::graphics_pointer & pdraw2dgraphics)
   //{

   //   ::i32_point point = m_pointTrack;

   //   if (get_parent() != nullptr)
   //   {

   //      get_parent()->screen_to_client()(m_pointTrack);

   //   }

   //   auto pstyle = get_style(pdraw2dgraphics);

   //   pdraw2dgraphics->set(get_font(pstyle));

   //   auto metrics = pdraw2dgraphics->get_text_metrics();

   //   auto dMaxHeight = metrics.get_line_height();

   //   m_dItemHeight = dMaxHeight;

   //   m_dCheckBoxSize = dMaxHeight;

   //   m_dHeaderHeight = dMaxHeight;

   //   ::pointer<::menu::item>pitem = get_menu_item();

   //   ::pointer<::menu::item_ptra>pmenuitema = pitem->m_pmenuitema;

   //   auto rectangleMargin = get_margin(pstyle);

   //   auto rectangleBorder = get_border(pstyle);

   //   auto rectanglePadding = get_padding(pstyle);

   //   //::i32 iElementPadding = rectanglePadding.left;

   //   ::i32 x = (::i32) (rectangleMargin.left + rectangleBorder.left + rectanglePadding.left);

   //   ::i32 y = (::i32) (rectangleMargin.top + rectangleBorder.top + rectanglePadding.top);

   //   class calc_size calcsize;

   //   calcsize.m_pgraphics = pdraw2dgraphics;

   //   if (m_bCloseButton)
   //   {

   //      m_pitemClose->m_puserinteraction->on_calc_size(&calcsize);

   //      m_pitemClose->m_rectangleUi.left = x;
   //      m_pitemClose->m_rectangleUi.right = x + calcsize.m_size.cx;
   //      m_pitemClose->m_rectangleUi.top = y;
   //      m_pitemClose->m_rectangleUi.bottom = y + calcsize.m_size.cy;

   //      y += calcsize.m_size.cy;

   //   }

   //   ::i32 yClose = y;

   //   m_iaColumnWidth.set_size(1);

   //   m_iaColumnHeight.set_size(1);

   //   m_iaColumnWidth[0] = calcsize.m_size.cx;

   //   m_iaColumnHeight[0] = yClose;

   //   index iColumn = 0;

   //   for (::i32 i = 0; i < pmenuitema->get_size(); i++)
   //   {

   //      string strButtonText = pmenuitema->element_at(i)->m_puserinteraction->get_window_text();

   //      pmenuitema->element_at(i)->m_iColumn = (::i32) iColumn;

   //      pmenuitema->element_at(i)->m_puserinteraction->on_calc_size(&calcsize);

   //      pmenuitema->element_at(i)->m_rectangleUi.left = x;
   //      pmenuitema->element_at(i)->m_rectangleUi.right = x + calcsize.m_size.cx;
   //      pmenuitema->element_at(i)->m_rectangleUi.top = y;
   //      pmenuitema->element_at(i)->m_rectangleUi.bottom = y + calcsize.m_size.cy;

   //      y += calcsize.m_size.cy;

   //      m_iaColumnHeight[0] = y;

   //      if (calcsize.m_size.cx > m_iaColumnWidth[0])
   //      {

   //         m_iaColumnWidth[0] = calcsize.m_size.cx;

   //      }

   //      if (pmenuitema->element_at(i)->m_bBreak)
   //      {

   //         x += m_iaColumnWidth[0];

   //         y = yClose;

   //         iColumn++;

   //         m_iaColumnWidth.add(0);

   //         m_iaColumnHeight.add(yClose);

   //      }

   //   }

   //   m_size.cx = (::i32) (m_iaColumnWidth.get_sum()
   //               + rectangleMargin.left + rectangleMargin.right
   //               + rectangleBorder.left + rectangleBorder.right
   //               + rectanglePadding.left + rectanglePadding.right);

   //   m_size.cy = (::i32) (m_iaColumnHeight.get_maximum_value()
   //               + rectangleMargin.top + rectangleMargin.bottom
   //               + rectangleBorder.top + rectangleBorder.bottom
   //               + rectanglePadding.top + rectanglePadding.bottom);


   //   m_size.cx = maximum(m_sizeMinimum.cx, m_size.cx);

   //   m_size.cy = maximum(m_sizeMinimum.cy, m_size.cy);

   //   ::collection::count iItemCount = pmenuitema->get_size();

   //   ::pointer<::berg::style>pbergstyle = pstyle;

   //   for (::i32 i = 0; i < iItemCount; i++)
   //   {

   //      ::menu::item * pitem = pmenuitema->element_at(i);

   //      pmenuitema->element_at(i)->m_rectangleUi.right = x + m_iaColumnWidth[pitem->m_iColumn];

   //      pbergstyle->prepare_menu(pdraw2dgraphics, pitem);

   //      pitem->m_rectangleUi.right = maximum(pitem->m_rectangleUi.right, pitem->m_rectangleUi.left + m_sizeMinimum.cx);

   //      pitem->m_puserinteraction->place(pitem->m_rectangleUi);

   //      pitem->m_puserinteraction->display();

   //   }

   //   if (pbergstyle && m_bCloseButton)
   //   {

   //      pbergstyle->prepare_menu(pdraw2dgraphics, m_pitemClose);

   //      m_pitemClose->m_puserinteraction->place(m_pitemClose->m_rectangleUi);

   //      m_pitemClose->m_puserinteraction->display();

   //   }

   //   ::i32_rectangle rectangleWindow;

   //   rectangleWindow.left = point.x;
   //   rectangleWindow.top = point.y;
   //   rectangleWindow.right = rectangleWindow.left + m_size.cx;
   //   rectangleWindow.bottom = rectangleWindow.top + m_size.cy;

   //   ::i32_rectangle rectangleMonitor;

   //   auto iMonitor = get_best_monitor(&rectangleMonitor, rectangleWindow);
   //      
   //   if(iMonitor >= 0)
   //   {

   //      rectangleMonitor.deflate(16, 16);

   //      if (rectangleWindow.left < rectangleMonitor.left)
   //      {

   //         rectangleWindow.offset(rectangleMonitor.left - rectangleWindow.left, 0);

   //      }
   //      else if (rectangleWindow.right > rectangleMonitor.right)
   //      {

   //         rectangleWindow.offset(rectangleMonitor.right - rectangleWindow.right, 0);

   //      }

   //      if (rectangleWindow.top < rectangleMonitor.top)
   //      {

   //         rectangleWindow.offset(0, rectangleMonitor.top - rectangleWindow.top);

   //      }
   //      else if (rectangleWindow.bottom > rectangleMonitor.bottom)
   //      {

   //         rectangleWindow.offset(0, rectangleMonitor.bottom - rectangleWindow.bottom);

   //      }

   //   }

   //   order(e_zorder_top_most);

   //   information() << "::user::menu::layout_menu place : " << rectangleWindow;

   //   place(rectangleWindow);

   //   //display(e_display_normal, ::user::e_activation_no_activate);

   //   display(e_display_normal, 
   //      ::user::e_activation_set_foreground |
   //   ::user::e_activation_set_popup);

   //   set_need_redraw();

   //   post_redraw();

   //}


   void menu::_001OnNcDraw(::draw2d::graphics_pointer& pdraw2dgraphics)
   {

      if (this == top_level())
      {

         auto pstyle = get_style(pdraw2dgraphics);

         //information() << "user::frame_window::_001OnNcDraw graphics offset (2) : " << pdraw2dgraphics->get_origin();

   //      ::i32_rectangle rectangleX;
   //
   //      this->rectangle(rectangleX);

         if (pstyle)
         {

            if (pstyle->_001OnDrawMainFrameBackground(pdraw2dgraphics, this))
            {

               //_001DrawThis(pdraw2dgraphics);

               //_001DrawChildren(pdraw2dgraphics);

               //_008CallOnDraw(pdraw2dgraphics);

               return;

            }

         }

      }

      ::user::interaction::_001OnNcDraw(pdraw2dgraphics);

   }


   void menu::_001OnDraw(::draw2d::graphics_pointer& pdraw2dgraphics)
   {

      //auto pstyle = m_puserinteractionOwner->get_style(pdraw2dgraphics);

      ::pointer<::berg::style>pstyle = get_style(pdraw2dgraphics);

      //auto crBackground = get_color(pstyle, e_element_background);

      //if (crBackground.is_translucent())
      //{

      //   ::f64_rectangle rectangleClip;

      //   pdraw2dgraphics->get_clip_box(rectangleClip);

      //   auto rectangleX = this->rectangle();

      //   //pdraw2dgraphics->reset_clip();

      //   //auto pointOffset = pdraw2dgraphics->get_origin();

      //   //::memory_set(pdraw2dgraphics->m_pimage->m_pimage32, 80, pdraw2dgraphics->m_pimage->scan_area_in_bytes());

      //   //pdraw2dgraphics->fill_rectangle(rectangleX, argb(255, 255, 255, 255));

      //}

      ::user::interaction::_001OnDraw(pdraw2dgraphics);

   }




   void menu::on_message_left_button_down(::message::message* pmessage)
   {

      pmessage->previous();

   }


   void menu::defer_close()
   {

      auto ptopic = create_topic(id_context_menu_close);

      route(ptopic);

      if (!m_bInline && !ptopic->m_bRet)
      {

         post_message(::user::e_message_close);

         if (m_pmenuParent)
         {

            m_pmenuParent->defer_close();

         }

      }

      if (m_ptrackpopup)
      {

         if (m_ptrackpopup->m_procedureCompleted)
         {

            m_ptrackpopup->m_procedureCompleted();

         }

         m_ptrackpopup->m_pmenuImplementation.release();

         m_ptrackpopup.release();

      }

   }


   void menu::handle(::topic* ptopic, ::handler_context* phandlercontext)
   {

      //if (ptopic->id() == ::id_click)
      //{

      //   auto puserinteractionTopic = ptopic->user_interaction();

      //   if (m_pitemClose.is_set() && puserinteractionTopic == m_pitemClose->m_puserinteraction)
      //   {

      //      defer_close();

      //   }
      //   else
      //   {

      //      ::pointer<::menu::item>pitem = ptopic->user_interaction()->m_pmenuitem;

      //      on_click(pitem);

      //   }

      //}
      ////      else if (ptopic->id() == ::id_mouse_enter)
      ////      {
      ////
      ////         if (m_pitemClose.is_set()
      ////               && ptopic->user_interaction() != m_pitemClose->m_puserinteraction)
      ////         {
      ////
      ////            if (!m_bInline)
      ////            {
      ////
      ////               if (ptopic->user_interaction()->m_pmenuitem != m_pmenuitemSub)
      ////               {
      ////
      ////                  {
      ////
      ////                     ::pointer<::menu::item>pitem = ptopic->user_interaction()->m_pmenuitem;
      ////
      ////                     if (pitem)
      ////                     {
      ////
      ////                        if (pitem->m_bPopup)
      ////                        {
      ////
      ////                           if (m_psubmenu != nullptr)
      ////                           {
      ////
      ////                              m_psubmenu->start_destroying_window();
      ////
      ////                              m_psubmenu = nullptr;
      ////
      ////                              m_pmenuitemSub = nullptr;
      ////
      ////                           }
      ////
      ////                           m_pmenuitemSub = pitem;
      ////
      ////                           m_psubmenu = allocateø menu(pitem);
      ////
      ////                           m_psubmenu->initialize(this);
      ////
      ////                           m_psubmenu->m_pmenuParent = this;
      ////
      ////                           ::i32_rectangle rectangle;
      ////
      ////                           ptopic->user_interaction()->window_rectangle(rectangle);
      ////
      ////                           m_psubmenu->update_position(rectangle.top_right());
      ////
      ////                           m_psubmenu->track_popup_menu(m_pchannelNotify);
      ////
      ////                        }
      ////                        else
      ////                        {
      ////
      ////                           ::topic topic;
      ////
      ////                           topic.id() = ::id_menu_hover;
      ////
      ////                           topic.id() = pitem->id();
      ////
      ////                           ::user::interaction * puiTarget = get_target_window();
      ////
      ////                           if (puiTarget == nullptr)
      ////                           {
      ////
      ////                              return;
      ////
      ////                           }
      ////
      ////                           return puiTarget->route(&topic);
      ////
      ////                        }
      ////
      ////                     }
      ////
      ////                  }
      ////
      ////               }
      ////
      ////            }
      ////
      ////         }
      ////
      ////         ptopic->m_bRet = true;
      ////
      ////         return;
      ////
      ////      }
      ////      else if (ptopic->id() == ::id_mouse_leave)
      ////      {
      ////         if (ptopic->user_interaction_id() == m_atomTimerMenu)
      ////         {
      ////            kill_timer(e_timer_menu);
      ////            m_atomTimerMenu.is_empty();
      ////         }
      ////
      ////         ptopic->m_bRet = true;
      ////
      ////         return;
      ////
      ////      }

      ::user::interaction::handle(ptopic, phandlercontext);

   }


   bool menu::on_click(::item* pitem, ::user::mouse* pmouse)
   {

      ::pointer<::menu::item>pmenuitem = pitem;

      if (pmenuitem)
      {

         if (m_pitemClose && pmenuitem == m_pitemClose)
         {

            defer_close();

            return true;

         }

         if (pmenuitem->m_bPopup)
         {

            show_sub_menu(pmenuitem);

            return true;

         }
         else
         {

            if (pmenuitem->id().begins("syscommand::"))
            {

               auto pchannelNotify = get_notify_channel();

               if (::is_set(pchannelNotify))
               {

                  //::message::command command(ptopic->user_interaction_id());

                  //puiTarget->_001SendCommand(&command);

                  pchannelNotify->handle_command(pmenuitem->id());

               }

            }
            else
            {

               ::string strId(pmenuitem->id().as_string());

               if (strId.case_insensitive_begins_eat("check://"))
               {

                  if (strId.case_insensitive_begins_eat("application/"))
                  {

                     ::data::check_property checkproperty((::data::property_container*)this->application(), strId);

                     checkproperty.toggle(::e_source_user);

                  }

               }
               else
               {

                  auto pchannelNotify = m_pchannelNotify;

                  atom idCommand = pmenuitem->id();

                  //idCommand = translate_property_id(idCommand);

                  defer_close();

                  // this may be destroyed by ::user::e_message_close above

                  if (::is_set(pchannelNotify))
                  {

                     auto pcommand = __initialize_new::message::command(idCommand, pmouse->user_activation_token());

                     //auto puseritem = user_item(pitem);

                     //command.m_actioncontext = puseritem->M_ac

                     pchannelNotify->_001SendCommand(pcommand);

                     //ptopic->m_bRet = command.m_bRet;

                     if (pcommand->m_bRet)
                     {

                        return true;

                     }

                     return true;

                  }

               }

            }

         }

      }

      return false;

   }


   void menu::show_sub_menu(::menu::item* pmenuitem)
   {

      if (!pmenuitem || !pmenuitem->m_puserinteraction)
      {

         return;

      }

      hide_sub_menu();

      auto pusermenu = allocateø::user::menu(pmenuitem);

      pusermenu->initialize(this);

      pusermenu->m_pmenuParent = this;

      m_pmenuSubMenu = pusermenu;

      ::i32_rectangle rectangle;

      pmenuitem->m_puserinteraction->window_rectangle(rectangle);

      information() << "menu::show_sub_menu item=" << pmenuitem->id().as_string() << " rect=" << rectangle;

      m_pmenuSubMenu->update_track_rectangle(rectangle);

      auto ptrackpopup = allocateø::menu::track_popup(pusermenu,
         pmenuitem->m_puserinteraction,
         m_pchannelNotify,
         mouse_cursor_position(),
         rectangle,
         ::menu::e_track_popup_right);

      // Submenu window creation uses user_send -> main_send; run off the Qt/GTK main thread to avoid deadlocking.
      user_post([pusermenu, ptrackpopup]()
      {
         pusermenu->track_popup_menu(ptrackpopup);
      });

   }


   void menu::hide_sub_menu()
   {

      if (m_pmenuSubMenu)
      {

         m_pmenuSubMenu->m_bCloseParentOnClose = false;

         m_pmenuSubMenu->post_message(::user::e_message_close);

         m_pmenuSubMenu = nullptr;
         //m_pitemSubMenu.release();

      }

   }


   void menu::show_sub_menu_delayed(::menu::item* pmenuitem)
   {

      if (::is_null(pmenuitem))
      {

         hide_sub_menu_delayed();

         return;

      }

      if (pmenuitem == m_pmenuitemShowSubMenu2)
      {

         return;

      }

      if (m_pmenuSubMenu && pmenuitem == m_pmenuSubMenu->m_pmenuitem)
      {

         return;

      }

      m_bHideSubMenu2 = false;

      m_pmenuitemShowSubMenu2 = pmenuitem;

      set_timer(e_timer_menu, 150_ms);

   }


   void menu::hide_sub_menu_delayed()
   {

      m_bHideSubMenu2 = true;

      m_pmenuitemShowSubMenu2 = nullptr;

      set_timer(e_timer_menu, 300_ms);

   }


   void menu::detach_sub_menu()
   {

      if (::is_set(m_pmenuitem))
      {

         m_pmenuitem->release_children_interaction();

         m_pmenuitem.release();

      }

   }



   void menu::operator()(::timer * ptimer)
   {

      ::user::interaction::operator()(ptimer);

      ::pointer<::menu::item>pitemThis = get_menu_item();

      if (pitemThis == nullptr)
      {

         return;

      }

      ::pointer<::menu::item_ptra>pmenuitema = pitemThis->m_pmenuitema;

      if (ptimer->m_etimer == e_timer_menu)
      {

         kill_timer(e_timer_menu);

         ::pointer<::menu::item> pmenuitemShowSubMenu2;
         bool bHideSubMenu2 = false;

         {

            _synchronous_lock synchronouslock(this->synchronization(), DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);

            if (m_pmenuitemShowSubMenu2)
            {

               pmenuitemShowSubMenu2 = m_pmenuitemShowSubMenu2;

               m_pmenuitemShowSubMenu2 = nullptr;

            }
            else if (m_bHideSubMenu2)
            {

               bHideSubMenu2 = true;

               m_bHideSubMenu2 = false;

            }

         }

         if (pmenuitemShowSubMenu2)
         {

            show_sub_menu(pmenuitemShowSubMenu2);

         }
         else if (bHideSubMenu2)
         {

            hide_sub_menu();

         }


         //if (m_pmenuitemClick)
         //{

         //}

//m_atomTimerMenu.is_empty();


            //}
            //if (m_atomTimerMenu.has_character())
            //{

            //   m_atomSubMenu = m_atomTimerMenu;

            //   m_psubmenu = allocateø menu(pmenuitema->find(m_atomTimerMenu));

            //   m_psubmenu->initialize(this);

            //   ::i32_rectangle rectangle;

            //   pmenuitema->find(m_atomTimerMenu)->m_puserinteraction->window_rectangle(rectangle);

            //   m_psubmenu->update_position(rectangle.top_right());

            //   m_psubmenu->track_popup_menu(m_pchannelNotify, this);

            //}

            //m_atomTimerMenu.is_empty();

      }
      else if (ptimer->m_etimer == ::e_timer_command_probe)
      {

         {

            _synchronous_lock synchronouslock(this->synchronization(), DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);

            update_command(m_pmenuitem);

         }

         //if(pmenuitema != nullptr)
         //{
         //   ::message::command commandui(this);
         //   commandui.m_pitema          = pmenuitema;
         //   for(::i32 i = 0; i < pmenuitema->get_size(); i++)
         //   {
         //
         //      commandui.m_iIndex    = i;
         //      commandui.id()        = pmenuitema->element_at(i)->id();
         //      commandui.m_pOther    = pmenuitema->element_at(i)->m_puserinteraction;
         //
         //      ::pointer<::user::interaction>puiTarget = get_target_window();
         //
         //      if(puiTarget != nullptr)
         //      {
         //         /* xxx if(puserinteractionParent->on_command(0,
         //          MAKELONG((::i32)CN_UPDATE_::message::command, ::user::e_message_command+WM_REFLECT_BASE),
         //          &commandui, nullptr))
         //          continue;*/
         //         if(puiTarget->_001SendUpdateCmdUi(&commandui))
         //            continue;
         //      }
         //   }
         //}
      }


   }


   void menu::on_message_create(::message::message* pmessage)
   {

      information() << "::user::menu::on_messsage_create";

      /// descriptor().set_control_type(e_control_type_menu);

      pmessage->previous();


      if (this == top_level())
      {

         m_ewindowflag += e_window_flag_top_level;

      }

      __UNREFERENCED_PARAMETER(pmessage);

      //create_color(color_background, argb(84 + 77, 185, 184, 177));

      //create_translucency(::user::e_translucency_present;

      defer_initialize_user_menu();

   }



   //    void menu::_001OnIdleUpdateCmdUI(::message::message * pmessage)
   //    {
   //       __UNREFERENCED_PARAMETER(pmessage);
   //       //      ::pointer<::user::message>pusermessage(pmessage);

   //       ::pointer<::menu::item>pitemThis = get_item();

   //       ::pointer<::menu::item_ptra>pmenuitema = pitemThis->m_spmenuitema;

   //       if(pmenuitema != nullptr)
   //       {
   //          ::message::command commandui(this);
   //          commandui.m_pitema          = pmenuitema;
   //          for(::i32 i = 0; i < pmenuitema->get_size(); i++)
   //          {

   //             commandui.m_iIndex    = i;
   //             commandui.id()        = pmenuitema->element_at(i)->id();
   //             commandui.m_pOther    = pmenuitema->element_at(i)->m_puserinteraction;

   //             ::pointer<::user::interaction>puserinteractionParent = m_puiNotify;
   //             if(puserinteractionParent != nullptr)
   //             {
   //                /*
   //                 if(puserinteractionParent->on_command(0,
   //                 MAKELONG((::i32)CN_UPDATE_::message::command, ::user::e_message_command+WM_REFLECT_BASE),
   //                 &commandui, nullptr))
   //                 continue;
   //                 */

   //                if(puserinteractionParent->_001SendUpdateCmdUi(&commandui))
   //                   continue;
   //             }

   //          }
   //       }
   //    }


   void menu::_001OnEnable(::message::message* pmessage)
   {
      __UNREFERENCED_PARAMETER(pmessage);
   }


   void menu::_001OnNcCreate(::message::message* pmessage)
   {

      ::pointer<::user::message>pusermessage(pmessage);

      pusermessage->m_bRet = true;

      pusermessage->m_lresult = 1;

   }


   void menu::_001OnNcActivate(::message::message* /*pmessage */)
   {

      //::pointer<::message::nc_activate>pncactivate(pmessage);

//#ifdef WINDOWS_DESKTOP
//
//      if (::IsIconic(get_handle()))
//      {
//
//         pncactivate->m_bRet = false;
//
//      }
//      else
//      {
//
//         pncactivate->m_lresult = false;
//
//         pncactivate->m_bRet = true;
//
//
//      }
//
//#else
//
//      pncactivate->m_lresult = true;
//
//      pncactivate->m_bRet = true;
//
//#endif

   }


   void menu::_001OnActivate(::message::message* pmessage)
   {

      ::pointer<::message::activate>pactivate(pmessage);

      pactivate->m_lresult = 0;

      pactivate->m_bRet = true;

   }


   void menu::_001OnMouseActivate(::message::message* pmessage)
   {

      ::pointer<::message::mouse_activate>pmouseactivate(pmessage);

      pmouseactivate->m_lresult = e_mouse_activate_no_activate;

      pmouseactivate->m_bRet = true;

   }


   i32_size menu::get_window_minimum_size()
   {

      return m_sizeMinimum;

   }


   bool menu::is_menu() const
   {

      return true;

   }


   void menu::on_message_non_client_calculate_size(::message::message* pmessage)
   {

      ///::pointer<::user::message>pusermessage(pmessage);

      pmessage->previous();

      return;

      //if (pusermessage->m_wparam == true)
      //{

      //   pusermessage->m_bRet = true;
      //   pusermessage->set_lresult(0);

      //}
      //else
      //{

      //   ::i32_rectangle * prectangle = (::i32_rectangle *)pusermessage->m_lparam.m_lparam;

      //   prectangle->left = m_pointTrack.x;

      //   prectangle->top = m_pointTrack.y;

      //   prectangle->right = prectangle->left + maximum(::user::interaction::get_window_minimum_size().cx, m_size.cx);

      //   prectangle->bottom = prectangle->left + maximum(::user::interaction::get_window_minimum_size().cy, m_size.cy);

      //   pusermessage->m_bRet = true;
      //   pusermessage->set_lresult(0);

      //}

   }


   void menu::on_message_close(::message::message* pmessage)
   {

      if (!m_bInline)
      {

         hide_sub_menu();

         if (m_bCloseParentOnClose)
         {

            if (m_pmenuParent != nullptr)
            {

               m_pmenuParent->post_message(::user::e_message_close);

            }

         }
         else
         {

            detach_sub_menu();

         }

         //DestroyWindow();
         //set_finish();

         destroy_window();

      }

      pmessage->m_bRet = true;

   }


   bool menu::pre_create_window(::user::system* pusersystem)
   {

      return true;

   }


   ::pointer<::menu::item>menu::get_menu_item()
   {

      return m_pmenuitem;

   }


   //::pointer<::menu::item>menu::get_menu_item(::user::interaction * pinteraction)
   //{

   //   ::pointer<::user::interaction>pbutton = pinteraction;

   //   if (pbutton.is_null())
   //   {

   //      return nullptr;

   //   }

   //   return pbutton->m_pmenuitem;

   //}


   ::channel* menu::get_notify_channel()
   {

      return m_pchannelNotify;

      //auto pchannelNotify = m_pchannelNotify;

      //if (::is_null(pchannelNotify))
      //{

      //   return nullptr;

      //}

      //if (dynamic_cast <::user::frame_interaction *> (puiTarget) == nullptr)
      //{

      //   puiTarget = puiTarget->get_parent_frame();

      //}

      //return puiTarget;

   }


   //      bool menu::has_pending_graphical_update()
   //      {
   //
   //         return ::user::interaction::has_pending_graphical_update();
   //
   //      }



   void menu::update_command(::menu::item* pitemParent)
   {

      if (m_pchannelNotify == nullptr)
      {

         return;

      }

      if (pitemParent == nullptr)
      {

         return;

      }

      if (pitemParent->m_pmenuitema == nullptr)
      {

         return;

      }

      auto pmenucommand = create_newø< ::menu::command>();

      pmenucommand->m_pitema = pitemParent->m_pmenuitema;

      pmenucommand->m_iCount = pitemParent->m_pmenuitema->get_size();

      for (pmenucommand->m_iIndex = 0; pmenucommand->m_iIndex < pmenucommand->m_iCount; pmenucommand->m_iIndex++)
      {

         ::pointer<::menu::item>pitem = pitemParent->m_pmenuitema->element_at(pmenucommand->m_iIndex);

         if (pitem->id().is_empty())
         {

            continue;

         }

         pmenucommand->m_commandtargetptraHandle.clear();

         pmenucommand->set_command_id(pitem->id());

         pmenucommand->m_puiOther = pitem->m_puserinteraction;

         if (m_pchannelNotify.is_null())
         {

            return;

         }

         try
         {

            m_pchannelNotify->_001SendCommandProbe(pmenucommand);

         }
         catch (...)
         {

            return;

         }

      }

      for (pmenucommand->m_iIndex = 0; pmenucommand->m_iIndex < pmenucommand->m_iCount; pmenucommand->m_iIndex++)
      {

         ::pointer<::menu::item>pitem = pitemParent->m_pmenuitema->element_at(pmenucommand->m_iIndex);

         pmenucommand->set_command_id(pitem->id());

         pmenucommand->m_puiOther = pitem->m_puserinteraction;

         if (pitem->m_pmenu != nullptr)
         {

            pitem->m_pmenu->update_command(pitem);

         }

      }
      if (pmenucommand->m_bEnableChanged || pmenucommand->m_bRadioChanged)
      {

         set_need_redraw();

      }

   }


   ::pointer<::user::menu_interaction>menu::create_menu_button(::draw2d::graphics_pointer& pdraw2dgraphics, ::menu::item* pitem)
   {

      //auto pstyle =
      //get->get_style(pdraw2dgraphics);

      ::pointer<::berg::session>psession = session();

      auto puser = user();

      auto pinteraction = puser->create_menu_button(pitem->m_pmenu, pdraw2dgraphics, pitem);

      if (!pinteraction)
      {

         return nullptr;

      }

      //auto estatus = 
      pinteraction->initialize(this);

      //if (!estatus)
      //{

      //   return nullptr;

      //}

      pinteraction->m_pmatterCommandHandler = this;

      pinteraction->add_handler(this);

      return pinteraction;

   }


   // <3ThomasBorregaardSorensen__!! (I need to suck you, back, middle, front .20211031)
   void menu::route_command(::message::command* pcommand, bool bRouteToKeyDescendant)
   {

      if (m_pchannelNotify)
      {

         m_pchannelNotify->route_command(pcommand, bRouteToKeyDescendant);

         if (pcommand->m_bRet)
         {

            return;

         }

      }

      ::user::interaction::route_command(pcommand, bRouteToKeyDescendant);

   }



   // <3ThomasBorregaardSorensen__!! (I need to suck you, back, middle, front)
   void menu::handle_command(const ::atom& atom)
   {

      if (m_pmatterCommandHandler)
      {

         defer_close();

         //auto estatus = 

         m_pmatterCommandHandler->handle_command(atom);

         //if (!estatus)
         //{

         //   return estatus;

         //}

         //return estatus;

      }

      //return ::error_failed;

   }


   void menu::on_perform_top_down_layout(::draw2d::graphics_pointer& pdraw2dgraphics)
   {

      ::pointer<::menu::item>pitem = get_menu_item();

      if (!pitem)
      {

         return;

      }

      ::i32_point pointCursorHint;

      ::i32_rectangle rectangleScreenHint;

      if (get_parent() == nullptr)
      {

         information() << "menu::on_perform_top_down_layout top level menu";

         if (m_bCursorHint)
         {

            pointCursorHint = m_pointCursorHint;

         }
         else
         {

            auto pointCursor = mouse_cursor_position();

            pointCursorHint = pointCursor;

         }

         if (m_bScreenHint)
         {

            rectangleScreenHint = m_rectangleScreenHint;

         }
         else
         {

            auto puserinteractionOwner = owner_interaction();

            if (puserinteractionOwner)
            {

               rectangleScreenHint = puserinteractionOwner->window_rectangle();

            }
            else
            {

               rectangleScreenHint.set_square_with_center(pointCursorHint, 8);

            }

         }

         m_pointTrack = m_rectangleScreenHint.center();

         if (get_parent() != nullptr)
         {

            get_parent()->screen_to_client()(m_pointTrack);

         }

      }
      else
      {

         information() << "menu::on_perform_top_down_layout child menu";

      }

      rectangleScreenHint = m_rectangleScreenHint;

      //auto psystem = system();

      //auto pdraw2d = psystem->draw2d();

      auto ptopowner = top_owner();

      auto pstyle = ptopowner->get_style(pdraw2dgraphics);

      auto pwritetextfont = pstyle->get_font(this, e_element_text);

      pdraw2dgraphics->set(pwritetextfont);

      auto metrics = pdraw2dgraphics->get_text_metrics();

      auto dMaxHeight = metrics.get_line_height();

      m_dItemHeight = dMaxHeight;

      m_dCheckBoxSize = dMaxHeight;

      m_dHeaderHeight = dMaxHeight;

      ::pointer<::menu::item_ptra>pmenuitema = pitem->m_pmenuitema;

      auto rectangleMargin = get_margin(pstyle);

      auto rectangleBorder = get_border(pstyle);

      auto rectanglePadding = get_padding(pstyle);

      //::i32 iElementPadding = rectanglePadding.left;

      ::i32 x = (::i32)(rectangleMargin.left + rectangleBorder.left + rectanglePadding.left);

      ::i32 y = (::i32)(rectangleMargin.top + rectangleBorder.top + rectanglePadding.top);

      //class calc_size calcsize;

      //calcsize.m_pgraphics = pdraw2dgraphics;

      ::i32_size size;

      if (m_bCloseButton && m_pitemClose && m_pitemClose->m_puserinteraction)
      {

         size = m_pitemClose->m_puserinteraction->get_preferred_size(pdraw2dgraphics);

         information() << "close_button size : " << size;

         m_pitemClose->m_rectangleUi.left = x;
         m_pitemClose->m_rectangleUi.right = x + size.cx;
         m_pitemClose->m_rectangleUi.top = y;
         m_pitemClose->m_rectangleUi.bottom = y + size.cy;

         y += size.cy;

      }

      ::i32 yClose = y;

      m_iaColumnWidth.set_size(1);

      m_iaColumnHeight.set_size(1);

      m_iaColumnWidth[0] = size.cx;

      m_iaColumnHeight[0] = yClose;

      ::collection::index iColumn = 0;

      ::i32 iMaximumButtonHeight = 0;

      // Calculate buttons sizes

      for (::i32 i = 0; i < pmenuitema->get_size(); i++)
      {

         auto pmenuitem = pmenuitema->element_at(i);

         if (pmenuitem->is_separator())
         {

            continue;

         }

         auto puserinteraction = pmenuitem->m_puserinteraction;

         if (puserinteraction)
         {

            string strButtonText = puserinteraction->get_window_text();

            size = puserinteraction->get_preferred_size(pdraw2dgraphics);

            information() << "button text and size : \"" << strButtonText << "\", " << size;

            pmenuitem->m_rectangleUi.left = 0;
            pmenuitem->m_rectangleUi.top = 0;
            pmenuitem->m_rectangleUi.set_size(size);

            iMaximumButtonHeight = maximum(iMaximumButtonHeight, size.cy);

         }

      }

      ::i32 iSeparatorHeight = iMaximumButtonHeight / 3;

      ::i32 iRow = 0;

      for (::i32 i = 0; i < pmenuitema->get_size(); i++)
      {

         auto pmenuitem = pmenuitema->element_at(i);

         pmenuitem->m_rectangleUi.move_to(x, y);

         size = pmenuitem->m_rectangleUi.size();

         if (!pmenuitem->m_puserinteraction)
         {

            pmenuitem->m_rectangleUi.set_height(iSeparatorHeight);

            size.cy = iSeparatorHeight;

         }

         pmenuitem->m_iColumn = (::i32)iColumn;

         pmenuitem->m_iRow = iRow;

         y += size.cy;

         if (size.cx > m_iaColumnWidth[iColumn])
         {

            m_iaColumnWidth[iColumn] = size.cx;

         }

         m_iaColumnHeight[iColumn] = y;

         iRow++;

         if (pmenuitema->element_at(i)->m_bBreak)
         {

            x += m_iaColumnWidth[iColumn];

            y = yClose;

            iColumn++;

            iRow = 0;

            m_iaColumnWidth.add(0);

            m_iaColumnHeight.add(yClose);

            iColumn = m_iaColumnWidth.get_upper_bound();

         }

      }

      for (::i32 i = 0; i < pmenuitema->get_size(); i++)
      {

         auto pmenuitem = pmenuitema->element_at(i);

         if (!pmenuitem->m_puserinteraction)
         {

            pmenuitem->m_rectangleUi.set_width(m_iaColumnWidth[pmenuitem->m_iColumn]);

         }

      }

      //::i32_size sizeSeparator;

      //for (::i32 i = 0; i < pmenuitema->get_size(); i++)
      //{

      //   string strButtonText = pmenuitema->element_at(i)->m_puserinteraction->get_window_text();

      //   pmenuitema->element_at(i)->m_iColumn = (::i32)iColumn;

      //   auto puserinteraction = pmenuitema->element_at(i)->m_puserinteraction;

      //   if (puserinteraction)
      //   {

      //      size = pmenuitema->element_at(i)->m_puserinteraction->get_preferred_size(pdraw2dgraphics);

      //      information() << "button text and size : \"" << strButtonText << "\", " << size;

      //      if (sizeSeparator.is_empty())
      //      {

      //         sizeSeparator.cx = 

      //         sizeSeparator.cy = size.cy / 2;

      //      }

      //   }
      //   else
      //   {


      //   }

      //   pmenuitema->element_at(i)->m_rectangleUi.left = x;
      //   pmenuitema->element_at(i)->m_rectangleUi.right = x + size.cx;
      //   pmenuitema->element_at(i)->m_rectangleUi.top = y;
      //   pmenuitema->element_at(i)->m_rectangleUi.bottom = y + size.cy;

      //   y += size.cy;

      //   m_iaColumnHeight[iColumn] = y;

      //   if (size.cx > m_iaColumnWidth[iColumn])
      //   {

      //      m_iaColumnWidth[iColumn] = size.cx;

      //   }

      //   if (pmenuitema->element_at(i)->m_bBreak)
      //   {

      //      x += m_iaColumnWidth[iColumn];

      //      y = yClose;

      //      iColumn++;

      //      m_iaColumnWidth.add(0);

      //      m_iaColumnHeight.add(yClose);

      //      iColumn = m_iaColumnWidth.get_upper_bound();

      //   }

      //}

      m_size.cx = (::i32)(m_iaColumnWidth.get_sum()
         + rectangleMargin.left + rectangleMargin.right
         + rectangleBorder.left + rectangleBorder.right
         + rectanglePadding.left + rectanglePadding.right);

      m_size.cy = (::i32)(m_iaColumnHeight.get_maximum_value()
         + rectangleMargin.top + rectangleMargin.bottom
         + rectangleBorder.top + rectangleBorder.bottom
         + rectanglePadding.top + rectanglePadding.bottom);

      m_size.cx = maximum(m_sizeMinimum.cx, m_size.cx);

      m_size.cy = maximum(m_sizeMinimum.cy, m_size.cy);

      ::collection::count iItemCount = pmenuitema->get_size();

      ::pointer<::berg::style>pbergstyle = pstyle;

      for (::i32 i = 0; i < iItemCount; i++)
      {

         ::menu::item* pitem = pmenuitema->element_at(i);

         pmenuitema->element_at(i)->m_rectangleUi.right =
            pmenuitema->element_at(i)->m_rectangleUi.left + m_iaColumnWidth[pitem->m_iColumn];

         if (pitem->is_separator())
         {

            continue;

         }

         if (pbergstyle)
         {

            pbergstyle->prepare_menu(pdraw2dgraphics, pitem);

         }

         //pitem->m_rectangleUi.right = maximum(pitem->m_rectangleUi.right, pitem->m_rectangleUi.left + m_sizeMinimum.cx);

         pitem->m_puserinteraction->place(pitem->m_rectangleUi);

         pitem->m_puserinteraction->display();

      }

      if (m_bCloseButton && m_pitemClose && m_pitemClose->m_puserinteraction)
      {

         if (pbergstyle)
         {

            pbergstyle->prepare_menu(pdraw2dgraphics, m_pitemClose);

         }

         m_pitemClose->m_puserinteraction->place(m_pitemClose->m_rectangleUi);

         m_pitemClose->m_puserinteraction->display();

      }

      if (get_parent() == nullptr)
      {

         ::i32_rectangle rectangleWorkspace;

         auto rectangleMonitorHint = rectangleScreenHint;

         if (rectangleMonitorHint.is_empty())
         {

            rectangleMonitorHint.set_square_with_center(pointCursorHint, 8);

         }

         auto iWorkspace = get_best_workspace(&rectangleWorkspace, rectangleMonitorHint);

         if (iWorkspace < 0 || rectangleWorkspace.is_empty())
         {

            iWorkspace = get_best_monitor(&rectangleWorkspace, rectangleMonitorHint);

         }

         ::i32_rectangle rectangleBounds = rectangleWorkspace;

         if (iWorkspace >= 0 && rectangleBounds.width() > 32 && rectangleBounds.height() > 32)
         {

            rectangleBounds.deflate(8, 8);

         }

         ::i32_rectangle rectangleWindow;

         rectangleWindow.left = pointCursorHint.x;

         if (m_etrackpopup & ::menu::e_track_popup_outside_target)
         {

            rectangleWindow.top = rectangleScreenHint.bottom;

         }
         else if (m_etrackpopup & ::menu::e_track_popup_right)
         {

            rectangleWindow.left = rectangleScreenHint.right;
            rectangleWindow.top = rectangleScreenHint.top;

         }
         else if (m_etrackpopup & ::menu::e_track_popup_inside_target)
         {

            auto p = pointCursorHint;

            p = (rectangleScreenHint.center() + p) / 2.0;

            rectangleWindow.top = p.y;

         }
         else
         {

            // Keep a small exclusion zone around the click point so the menu
            // opens close to the cursor without covering the clicked area.
            ::i32_rectangle rectangleAvoid;

            if (!rectangleScreenHint.is_empty() && rectangleScreenHint.contains(pointCursorHint))
            {

               rectangleAvoid = rectangleScreenHint;

            }
            else
            {

               rectangleAvoid.set_square_with_center(pointCursorHint, 8);

            }

            rectangleAvoid.inflate(4, 4);

            bool bPreferUp = pointCursorHint.y > rectangleBounds.y_rate(0.75);
            bool bFitsBelow = (rectangleAvoid.bottom + m_size.cy) <= rectangleBounds.bottom;
            bool bFitsAbove = (rectangleAvoid.top - m_size.cy) >= rectangleBounds.top;

            if (bPreferUp)
            {

               if (bFitsAbove)
               {

                  rectangleWindow.top = rectangleAvoid.top - m_size.cy;

               }
               else if (bFitsBelow)
               {

                  rectangleWindow.top = rectangleAvoid.bottom;

               }
               else
               {

                  ::i32 iSpaceAbove = rectangleAvoid.top - rectangleBounds.top;
                  ::i32 iSpaceBelow = rectangleBounds.bottom - rectangleAvoid.bottom;
                  rectangleWindow.top = (iSpaceAbove >= iSpaceBelow)
                     ? (rectangleAvoid.top - m_size.cy)
                     : rectangleAvoid.bottom;

               }

            }
            else
            {

               if (bFitsBelow)
               {

                  rectangleWindow.top = rectangleAvoid.bottom;

               }
               else if (bFitsAbove)
               {

                  rectangleWindow.top = rectangleAvoid.top - m_size.cy;

               }
               else
               {

                  ::i32 iSpaceAbove = rectangleAvoid.top - rectangleBounds.top;
                  ::i32 iSpaceBelow = rectangleBounds.bottom - rectangleAvoid.bottom;
                  rectangleWindow.top = (iSpaceBelow >= iSpaceAbove)
                     ? rectangleAvoid.bottom
                     : (rectangleAvoid.top - m_size.cy);

               }

            }

            bool bPreferLeft = pointCursorHint.x > rectangleBounds.x_rate(0.75);
            bool bFitsRight = (pointCursorHint.x + m_size.cx) <= rectangleBounds.right;
            bool bFitsLeft = (pointCursorHint.x - m_size.cx) >= rectangleBounds.left;

            if (bPreferLeft)
            {

               if (bFitsLeft)
               {

                  rectangleWindow.left = pointCursorHint.x - m_size.cx;

               }
               else if (bFitsRight)
               {

                  rectangleWindow.left = pointCursorHint.x;

               }
               else
               {

                  rectangleWindow.left = rectangleBounds.right - m_size.cx;

               }

            }
            else
            {

               if (bFitsRight)
               {

                  rectangleWindow.left = pointCursorHint.x;

               }
               else if (bFitsLeft)
               {

                  rectangleWindow.left = pointCursorHint.x - m_size.cx;

               }
               else
               {

                  rectangleWindow.left = rectangleBounds.left;

               }

            }

         }

         rectangleWindow.right = rectangleWindow.left + m_size.cx;
         rectangleWindow.bottom = rectangleWindow.top + m_size.cy;

         if (iWorkspace >= 0 && !rectangleBounds.is_empty())
         {

            if (rectangleWindow.right > rectangleBounds.right)
            {

               rectangleWindow.offset(rectangleBounds.right - rectangleWindow.right, 0);

            }

            if (rectangleWindow.left < rectangleBounds.left)
            {

               rectangleWindow.offset(rectangleBounds.left - rectangleWindow.left, 0);

            }

            if (rectangleWindow.bottom > rectangleBounds.bottom)
            {

               rectangleWindow.offset(0, rectangleBounds.bottom - rectangleWindow.bottom);

            }

            if (rectangleWindow.top < rectangleBounds.top)
            {

               rectangleWindow.offset(0, rectangleBounds.top - rectangleWindow.top);

            }

         }

         //order(e_zorder_top_most);

         if (windowing() && !windowing()->has_readily_gettable_absolute_coordinates())
         {

            rectangleWindow.move_to(0, 0);

         }

         information() << "::user::menu::layout_menu place : " << rectangleWindow;

         place(rectangleWindow, ::user::e_layout_layout, pdraw2dgraphics);

         auto & p2_1 = m_layout.m_statea[0].m_point2;
         (void) p2_1;
         auto & p2 = m_layout.m_statea[1].m_point2;
         (void) p2;

         information() << "::user::menu::layout_menu place : " << rectangleWindow;

         //display(e_display_normal, ::user::e_activation_no_activate);


      }
      else
      {

         set_size(m_size, ::user::e_layout_layout, pdraw2dgraphics);

      }

      m_bMenuOk = true;

   }


   //   bool menu::create_buttons(::draw2d::graphics_pointer & pdraw2dgraphics)
   //   {
   //
   //      ::user::style_pointer pstyle;
   //
   //      for (::i32 iItem = 0; iItem < m_pmenuitem->m_pmenuitema->get_size(); iItem++)
   //      {
   //
   //         auto pitem = m_pmenuitem->m_pmenuitema->element_at(iItem);
   //         
   //         if (!pitem)
   //         {
   //
   //            continue;
   //
   //         }
   //
   //         if (pitem->is_separator())
   //         {
   //
   //            continue;
   //
   //         }
   //
   //         ::pointer<::user::interaction>pinteraction = pitem->m_puserinteraction;
   //
   //         if (pinteraction.is_null())
   //         {
   //
   //            pinteraction = create_menu_button(pdraw2dgraphics, pitem);
   //
   //         }
   //
   //         if (pinteraction.is_null())
   //         {
   //
   //            return false;
   //
   //         }
   //
   //         if (pinteraction->is_window())
   //         {
   //
   //            pinteraction->start_destroying_window();
   //
   //         }
   //
   //         pinteraction->create_control(this, pitem->id());
   //
   //         //if (!pinteraction->create_control(pmenu, pitem->id()))
   //         //{
   //
   //         //   return false;
   //
   //         //}
   //
   //         pinteraction->m_pmenuitem = pitem;
   //
   //         if (!pinteraction->is_window())
   //         {
   //
   //            return false;
   //
   //         }
   //
   //         //pitem->m_pmenu = this;
   //
   //         pinteraction->set_window_text(pitem->m_strTitle);
   //
   //         if(m_bInline)
   //         {
   //
   //            if(pitem->m_pmenu)
   //            
   //            create_buttons(pdraw2dgraphics);
   //
   //         }
   //
   //         pitem->m_puserinteraction = pinteraction;
   //
   //      }
   //
   //      return true;
   //
   //   }


} // namespace user

