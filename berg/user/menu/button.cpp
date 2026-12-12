#include "platform.h"
#include "button.h"
#include "menu.h"
#include "aura/user/user/calc_size.h"
#include "acme/constant/user_message.h"
#include "acme/constant/timer.h"
#include "aura/graphics/draw2d/graphics.h"
#include "aura/graphics/draw2d/graphics_pointer.h"
#include "aura/graphics/draw2d/brush.h"
#include "aura/graphics/draw2d/pen.h"
#include "aura/graphics/image/list.h"
#include "berg/user/menu/item.h"
#include "berg/user/user/style.h"
#include "berg/platform/session.h"
#include "berg/user/user/user.h"
#include "berg/user/menu/central.h"
#include "aura/message/user.h"


namespace user
{


   menu_button::menu_button()
   {

      m_econtroltype = e_control_type_menu_button;
      //m_erectMargin = rect_menu_item_margin;
      //m_erectBorder = rect_menu_item_border;
      //m_erectPadding = rect_menu_item_padding;
      //m_eintTextAlign = i32_menu_item_draw_text_flags;

      m_enonclient.erase(::user::e_non_client_focus_rect);


   }


   menu_button::~menu_button()
   {

   }



   ::i64 menu_button::increment_reference_count()
   {

      return ::object::increment_reference_count();

   }


   ::i64 menu_button::decrement_reference_count()
   {

      return ::object::decrement_reference_count();

   }


   void menu_button::destroy()
   {

      ::user::menu_interaction::destroy();
      ::user::button::destroy();

   }


   void menu_button::initialize_menu_interaction(::menu::item* pitem)
   {

      //auto estatus = 
      
      button::initialize(pitem);

      //if (!estatus)
      //{

      //   return estatus;

      //}

      m_pmenuitem = pitem;

      //return estatus;

   }


   void menu_button::install_message_routing(::channel * pchannel)
   {

      ::user::button::install_message_routing(pchannel);

      USER_MESSAGE_LINK(::user::e_message_create, pchannel, this, &menu_button::on_message_create);
      USER_MESSAGE_LINK(::user::e_message_mouse_move, pchannel, this, &menu_button::on_message_mouse_move);

   }


   //bool menu_button::create_interaction(::user::interaction *pparent, const ::atom & atom)
   //{

   //   if (!button::create_interaction(pparent, atom))
   //   {

   //      return false;

   //   }

   //   return true;

   //}


   void menu_button::_001OnDrawDefault(::draw2d::graphics_pointer & pdraw2dgraphics)
   {

      auto rectangleX = this->rectangle();
      
      if(rectangleX.is_empty())
      {
       
         return;
         
      }

      if (id() == "separator")
      {

         _001OnButtonDrawBackground(pdraw2dgraphics);

         //pdraw2dgraphics->set_alpha_mode(::draw2d::e_alpha_mode_blend);

         //pdraw2dgraphics->fill_rectangle(rectangleX, _001GetButtonBackgroundColor());

         //auto pdraw2dpen = createø < ::draw2d::pen > ();

         //pdraw2dpen->create_solid(1.0, _001GetColor(color_button_text));

         //pdraw2dgraphics->set(pdraw2dpen);

         //pdraw2dgraphics->set_current_point(rectangleX.left + rectangleX.width() / 8, (rectangleX.top + rectangleX.bottom) / 2);

         ///pdraw2dgraphics->line_to(rectangleX.right - rectangleX.width() / 8, (rectangleX.top + rectangleX.bottom) / 2);

         return;

      }

      button::_001OnDraw(pdraw2dgraphics);

      if (m_pmenuitem != nullptr && m_pmenuitem->is_popup())
      {

         auto pdraw2dbrush = createø < ::draw2d::brush > ();

         pdraw2dbrush->create_solid(argb(255, 0, 0, 0));

         auto pdraw2dpen = createø < ::draw2d::pen > ();

         pdraw2dpen->create_solid(1, rgb(0, 0, 0));
         pdraw2dgraphics->set(pdraw2dpen);
         pdraw2dgraphics->set(pdraw2dbrush);
         ::i32_rectangle rectanglePopupArrow;
         rectanglePopupArrow.left = rectangleX.right - 9;
         rectanglePopupArrow.right = rectangleX.right - 4;
         rectanglePopupArrow.top = ((rectangleX.top + rectangleX.bottom) / 2) - 4;
         rectanglePopupArrow.bottom = ((rectangleX.top + rectangleX.bottom) / 2) + 4;
         f64_point_array pointa;
         pointa.add(i32_point(rectanglePopupArrow.left, rectanglePopupArrow.bottom));
         pointa.add(i32_point(rectanglePopupArrow.right, (rectanglePopupArrow.bottom + rectanglePopupArrow.top) / 2));
         pointa.add(i32_point(rectanglePopupArrow.left, rectanglePopupArrow.top));
         pointa.add(i32_point(rectanglePopupArrow.left, rectanglePopupArrow.bottom));
         pdraw2dgraphics->polygon(pointa);
      }

      _001DrawCheck(pdraw2dgraphics);

   }


   ::color::color menu_button::_001GetButtonBackgroundColor()
   {

      auto colorBackground = ::user::button::_001GetButtonBackgroundColor();

      colorBackground.m_u8Opacity = 200;

      return colorBackground;

   }


   void menu_button::_001OnDraw(::draw2d::graphics_pointer & pdraw2dgraphics)
   {

      ::pointer<::berg::style>pbergstyle = get_style(pdraw2dgraphics);

      if (pbergstyle)
      {

         if (pbergstyle->_001OnDrawMenuInteraction(pdraw2dgraphics, this))
         {

            return;

         }

      }

      _001OnDrawDefault(pdraw2dgraphics);

   }


   void menu_button::on_layout(::draw2d::graphics_pointer & pdraw2dgraphics)
   {
      
      ::user::button::on_layout(pdraw2dgraphics);

//      if (m_puserstyle == nullptr)
//      {
//
//         if (m_pmenuitem != nullptr)
//         {
//
//            ::pointer<::user::menu>pinteraction = m_pmenuitem->m_pmenuitem;
//
//            if (pinteraction.is_set() && pinteraction->m_puserinteractionParent != nullptr)
//            {
//
//               m_puserstyle = pinteraction->m_puserinteractionParent;
//
//            }
//
//         }
//
//      }

   }

   void menu_button::_001OnNcDraw(::draw2d::graphics_pointer & pdraw2dgraphics)
   {

      //if (id() != "separator")
      {

         ::user::button::_001OnNcDraw(pdraw2dgraphics);

      }

   }


   void menu_button::_001DrawCheck(::draw2d::graphics_pointer & pdraw2dgraphics)
   {

      ::u32 uImage = 0xffffffffu;

      if(m_pmenuitem != nullptr)
      {

         auto puser = user();

         if (puser)
         {

            auto pmenu = puser->menu();

            if (pmenu)
            {

               uImage = pmenu->command_image(m_pmenuitem->id());

            }

         }

      }

      if(uImage != 0xffffffffu)
      {

         ::i32_rectangle rectangleImage = m_rectangleCheckBox;
         ::i32_rectangle rectangleImageBorder = rectangleImage;
         rectangleImageBorder.inflate(2, 2);
         ::image::image_list::info ii;
         ::image::image_list_pointer  pimagelist;

         

         auto puser = user();

         if (puser)
         {

            auto pmenu = puser->menu();

            if (pmenu)
            {

               if (!is_window_enabled())
               {

                  pimagelist = pmenu->MenuV033GetImageListHueLight();

               }
               else
               {

                  pimagelist = pmenu->MenuV033GetImageList();

               }

            }

         }

         if (pimagelist)
         {

            pimagelist->get_image_info(uImage, &ii);

            ::i32_rectangle & rectangleImageInfo(ii.m_rectangle);
            rectangleImage.offset(1, 1);
            rectangleImage.top = rectangleImage.bottom - rectangleImageInfo.height();
            rectangleImage.right = rectangleImage.left + rectangleImageInfo.width();

            if (echeck() == ::e_check_checked)
            {

               pdraw2dgraphics->fill_rectangle(rectangleImageBorder, rgb(127, 127, 127));

               //

               auto pstyle = get_style(pdraw2dgraphics);

               auto colorDarkShadow = pstyle->get_color(this, ::e_element_dark_shadow);

               auto colorHilite = pstyle->get_color(this, ::e_element_hilite);

               pdraw2dgraphics->draw_inset_3d_rectangle(rectangleImageBorder, colorDarkShadow, colorHilite, 1.0);

            }

            pimagelist->draw(pdraw2dgraphics, uImage, rectangleImage.top_left(), 0);

         }

      }
      else
      {

         auto pstyle = get_style(pdraw2dgraphics);

         if (pstyle)
         {

            pstyle->draw_check(this, echeck(), m_rectangleCheckBox, pdraw2dgraphics);

         }

      }

   }


   void menu_button::on_message_create(::message::message * pmessage)
   {

      //descriptor().set_control_type(e_control_type_menu_button);

      pmessage->previous();

      ::string strId(id());

      if (strId.case_insensitive_begins_eat("application://"))
      {

         ::data::check_property checkproperty((::data::property_container *)this->application(), strId);

         set_check_property(checkproperty);

      }


   }


   void menu_button::on_message_mouse_move(::message::message * pmessage)
   {

      auto pmouse = pmessage->m_union.m_pmouse;

      pmouse->previous();

      if (m_pmenuitem)
      {

         ::menu::item * pmenuitemPopup = nullptr;

         if (m_pmenuitem->m_bPopup)
         {

            pmenuitemPopup = m_pmenuitem;

         }

         if (!m_pmenuitem->m_pmenu->m_pmenuSubMenu
            || m_pmenuitem->m_pmenu->m_pmenuSubMenu->m_pmenuitem != m_pmenuitem)
         {

            if (::is_set(pmenuitemPopup))
            {

               m_pmenuitem->m_pmenu->show_sub_menu_delayed(pmenuitemPopup);

            }
            else
            {

               m_pmenuitem->m_pmenu->hide_sub_menu_delayed();

            }

         }

      }

   }


   bool menu_button::keyboard_focus_is_focusable()
   {

      return false;

   }


   ::f64_size menu_button::get_preferred_size(::draw2d::graphics_pointer & pdraw2dgraphics)
   {

      auto size = button::get_preferred_size(pdraw2dgraphics);

//      if (m_estockicon != e_stock_icon_none)
//      {
//
//         pcalcsize->m_size.cx = 24;
//
//         pcalcsize->m_size.cy = 24;
//
//
//         return;
//
//      }
//
//      auto pstyle = get_style(pcalcsize->m_pgraphics);
//
//      pcalcsize->m_pgraphics->set_font(this, ::e_element_none);
//
//      string strButtonText;
//
//      strButtonText = get_window_text();
//
//      bool bSeparator = false;
//
//      if (strButtonText.is_empty())
//      {
//
//         strButtonText = "separator";
//
//         bSeparator = true;
//
//      }
//
//      auto size = pcalcsize->m_pgraphics->get_text_extent(strButtonText);
//
//      if (bSeparator)
//      {
//
//         size.cy /= 2;
//
//      }
//
//      auto rectangleMargin = get_margin(pstyle);
//
//      auto rectangleBorder = get_border(pstyle);
//
//      auto rectanglePadding = get_padding(pstyle);
//
//      size.cx += rectangleMargin.left + rectangleBorder.left + rectanglePadding.left;
//
//      size.cx += rectangleMargin.right;435
//
//      size.cx += m_pmenuitem->m_pmenu->m_dCheckBoxSize;
//
//      size.cx += rectanglePadding.left;

      if (m_pmenuitem && m_pmenuitem->is_popup())
      {

         auto pstyle = get_style(pdraw2dgraphics);

         auto rectanglePadding = get_padding(pstyle);

         size.cx += rectanglePadding.left;

         if (m_pmenuitem->m_pmenu)
         {

            size.cx += m_pmenuitem->m_pmenu->m_dCheckBoxSize;

         }

      }

//      size.cx += rectangleMargin.right + rectangleBorder.right + rectanglePadding.right;
//
//      size.cy += rectangleMargin.top + rectangleBorder.top + rectanglePadding.top;
//
//      size.cy += rectangleMargin.bottom + rectangleBorder.bottom + rectanglePadding.bottom;
//
//      pcalcsize->m_size = size;

      return size;

   }


   bool menu_button::on_click(::item * pitem, ::user::mouse * pmouse)
   {

      if (get_parent()->on_click(m_pmenuitem, pmouse))
      {

         return true;

      }

      return false;

   }


} // namespace user



