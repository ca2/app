#include "platform.h"
#include "button.h"
#include "style.h"
#include "acme/constant/id.h"
#include "acme/constant/user_message.h"
#include "acme/constant/user_key.h"
#include "acme/handler/item.h" 
#include "acme/handler/topic.h"
#include "acme/platform/application.h"
#include "aura/graphics/draw2d/graphics.h"
#include "aura/graphics/draw2d/graphics_pointer.h"
#include "aura/graphics/draw2d/draw2d.h"
#include "aura/graphics/draw2d/pen.h"
#include "aura/graphics/draw2d/stock_icon.h"
#include "aura/graphics/image/image.h"
#include "aura/graphics/image/drawing.h"
#include "aura/graphics/image/list.h"
#include "aura/graphics/image/context.h"
#include "aura/windowing/windowing.h"
#include "aura/user/appearance/appearance.h"
#include "aura/message/user.h"


namespace user
{


   button::button()
   {

      user_button_construct();

   }


   button::button(const ::scoped_string & scopedstrName, const ::atom & atom)
   {

      user_button_construct();

      m_strWindowText2 = scopedstrName;

      id() = atom;

   }


   button::~button()
   {

   }


   void button::user_button_construct()
   {

      m_bDefaultClickHandling = true;
      
      m_econtroltype = e_control_type_button;

      //m_bMouseHoverOnCapture = true;

      m_bMouseHoverOnCapture = false;

      m_estockicon = e_stock_icon_none;

      m_ebuttonstyle = e_button_style_none;

      m_pdraw2dbitmap = nullptr;

      m_plist = nullptr;

      m_iClick = 0;



   }


   ::subparticle_pointer button::clone()
   {

      auto pcheckbox = platform_application()->create_newø < ::user::button >();

      return pcheckbox;

   }


   ::write_text::font_pointer button::get_font(style * pstyle, const ::e_element & eelement, const ::user::e_state & estate)
   {

      if (m_pwritetextfont)
      {

         return m_pwritetextfont;

      }

      if (pstyle)
      {

         if (pstyle->m_pfontButton)
         {

            return pstyle->m_pfontButton;

         }

         if (pstyle->m_pwritetextfontUserStyle)
         {

            return pstyle->m_pwritetextfontUserStyle;

         }

      }

      return nullptr;

   }


   enum_translucency button::get_translucency(style * pstyle)
   {

      if (pstyle)
      {

         if (pstyle->m_etranslucencyButton != e_translucency_undefined)
         {

            return pstyle->m_etranslucencyButton;

         }

      }

      return e_translucency_undefined;

   }



   void button::install_message_routing(::channel * pchannel)
   {

      ::user::interaction::install_message_routing(pchannel);

      USER_MESSAGE_LINK(::user::e_message_create    , pchannel, this, &button::on_message_create);
      USER_MESSAGE_LINK(::user::e_message_left_button_double_click, pchannel, this, &button::on_message_left_button_double_click);
      USER_MESSAGE_LINK(::user::e_message_key_down  , pchannel, this, &button::on_message_key_down);

      //install_click_default_mouse_handling(pchannel);
      
   }


   void button::_001OnDraw(::draw2d::graphics_pointer & pdraw2dgraphics)
   {

      pdraw2dgraphics->set_alpha_mode(::draw2d::e_alpha_mode_blend);

      if (m_ebuttonstyle == e_button_style_push || m_ebuttonstyle == e_button_style_push_group)
      {

         _001OnButtonDrawPush(pdraw2dgraphics);

         _001OnButtonDrawImageAndText(pdraw2dgraphics, false);

      }
      else if (m_ebuttonstyle == e_button_style_list)
      {

         _001OnButtonDrawList(pdraw2dgraphics);

         _001OnButtonDrawImageAndText(pdraw2dgraphics, false);

      }
      else if (m_ebuttonstyle == e_button_style_image)
      {

         _001OnButtonDrawBitmap(pdraw2dgraphics);

      }
      else if (m_ebuttonstyle == e_button_style_image_and_text)
      {

         _001OnButtonDrawImageAndText(pdraw2dgraphics, true);

      }
      else
      {

         _001OnButtonDrawNormal(pdraw2dgraphics);

      }

   }


   ::user::interaction_metrics button::get_fitting_size(::draw2d::graphics_pointer & pdraw2dgraphics)
   {

      if (pdraw2dgraphics.is_null())
      {

         auto psystem = system();

         auto pdraw2d = psystem->draw2d();

         pdraw2dgraphics = pdraw2d->create_memory_graphics({}, draw2d_domain());

      }

      pdraw2dgraphics->set_font(this, ::e_element_none);

      string strText(get_window_text());

      auto size = pdraw2dgraphics->get_text_extent(strText);

      auto textmetric = pdraw2dgraphics->get_text_metrics();

      return { size, textmetric.get_line_height() };

   }


   ::f64_size button::get_preferred_size(::draw2d::graphics_pointer & pdraw2dgraphics)
   {

      if (m_ebuttonstyle == e_button_style_simple)
      {

         return get_adjusted_fitting_size(pdraw2dgraphics);

      }
      else if (m_ebuttonstyle == e_button_style_image)
      {

         ::i32_size sizeTotal = m_pdraw2dbitmap->m_pimage->size();

         return sizeTotal;

      }
      else if (m_estockicon != e_stock_icon_none)
      {

         return {24., 24.};

      }
      else
      {

         auto interactionmetrics = get_fitting_size(pdraw2dgraphics);

         auto size = interactionmetrics.m_sizeText;

         size.cx += interactionmetrics.line_height() * 2.;

         size.cy += interactionmetrics.line_height() * 1.25;

         return size;

      }

   }


   void button::on_check_changed(::data::check_change & change)
   {

      auto pappearance = get_appearance();

      if (pappearance)
      {

         pappearance->call_check(change.payload().as_echeck());

      }

      set_need_redraw();

      post_redraw();

   }


   //void button::set_check(const ::e_check & echeck, const ::action_context & context)
   //{

   //   if (echeck != this->get_echeck())
   //   {

   //      check::set_check(echeck, context);

   //      auto pappearance = get_appearance();

   //      if (pappearance)
   //      {

   //         pappearance->call_check(echeck);

   //      }

   //      set_need_redraw();

   //      post_redraw();

   //   }

   //}


   void button::on_message_create(::message::message * pmessage)
   {

      __UNREFERENCED_PARAMETER(pmessage);

      if (m_ebuttonstyle == e_button_style_none)
      {

         set_button_style(e_button_style_normal);

      }

      //m_linkedpropertyCheck = fetch_property(id(), true);

   }


   void button::on_message_left_button_double_click(::message::message * pmessage)
   {
   
      pmessage->m_bRet = true;

   }


   void button::on_set_window_text()
   {

      ::user::interaction::on_set_window_text();

      if (m_bAutoResize)
      {

         m_bNeedAutoResizePerformLayout = true;

      }

   }


   bool button::on_perform_layout(::draw2d::graphics_pointer & pdraw2dgraphics)
   {

      if (m_bNeedAutoResizePerformLayout)
      {

         const_char_pointer pszWndTxt = get_window_text().c_str();

         m_bNeedAutoResizePerformLayout = false;

         ::i32_size sizeControl;

         if (m_sizeFixed.is_empty())
            sizeControl = get_preferred_size(pdraw2dgraphics);
         else
            sizeControl = m_sizeFixed;

         //::i32_rectangle rectangle;
         //rectangle.left = (::i32)(rectangleX.left + (rectangleX.width() - sizeFitting.cx) / 2);
         //rectangle.top = (::i32)(rectangleX.top + (rectangleX.height() - sizeFitting.cy) / 2);
         //rectangle.right = (::i32)(rectangle.left + sizeFitting.cx);
         //rectangle.bottom = (::i32)(rectangle.top + sizeFitting.cy);
         //if (rectangle != m_rectangleText)
         //{
         //   m_rectangleText = rectangle;
            
         set_size(ceil(sizeControl), ::user::e_layout_layout, pdraw2dgraphics);

         return true;

         //}

      }

      return false;

   }


   void button::_002OnDraw(::draw2d::graphics_pointer & pdraw2dgraphics)
   {

      auto rectangleX = this->rectangle();

      ::color::color crBk;

      if (!is_window_enabled())
      {

         // Disabled Background
         crBk = argb(255, 127, 127, 127);

      }
      else if (is_left_button_pressed() || echeck() == ::e_check_checked)
      {

         // Pressed Background
         crBk = argb(255, 127, 127, 127);

      }
      else if (m_pitemHover && m_pitemHover->is_set())
      {

         // Hover Background
         crBk = argb(255, 80, 80, 80);

      }
      else
      {

         crBk = argb(255, 255, 255, 255);

      }

      auto pstyle = get_style(pdraw2dgraphics);

      auto psystem = system();

      if (get_translucency(pstyle) >= e_translucency_present)
      {

         pdraw2dgraphics->fill_rectangle(rectangleX, ::color::color(crBk) & 127_opacity);

      }
      else
      {

         pdraw2dgraphics->fill_rectangle(rectangleX, crBk);

      }

      ::color::color crBorder;

      if (!is_window_enabled())
      {

         crBorder = argb(255, 127, 127, 127);

      }
      else if (is_left_button_pressed() || echeck() == ::e_check_checked)
      {

         crBorder = argb(255, 255, 255, 255);

      }
      else if (::is_set(m_pitemHover))
      {

         crBorder = argb(255, 100, 100, 200);

      }
      else
      {

         crBorder = argb(255, 10, 10, 100);

      }

      //if (_001GetFlag(flag_border))
      {

         pdraw2dgraphics->draw_inset_rectangle(rectangleX, crBorder, 1.0);

      }

      //      pdraw2dgraphics->SetBkMode(TRANSPARENT);

      rectangleX.left += 3;
      rectangleX.top += 3;

      ::i32_rectangle rectangleText;

      string strText(get_window_text());

      pdraw2dgraphics->set_font(this, ::e_element_none);

      auto interactionmetrics = get_fitting_size(pdraw2dgraphics);

      rectangleText.left = (::i32)(rectangleX.left + (rectangleX.width() - interactionmetrics.width()) / 2);

      rectangleText.top = (::i32)(rectangleX.top + (rectangleX.height() - interactionmetrics.height()) / 2);

      rectangleText.right = (::i32)(rectangleText.left + interactionmetrics.width());

      rectangleText.bottom = (::i32)(rectangleText.top + interactionmetrics.height());

      //::i32_rectangle rectangleText = m_rectangleText;
      //      string str = utf8_to_unicode(str);
      if (m_pdraw2dbitmap->m_pimage->is_set())
      {
         if (m_pdraw2dbitmap->m_pimage->width() > 0 && m_pdraw2dbitmap->m_pimage->height() > 0)
         {
            ::i32_rectangle rectangleDib;
            rectangleDib = rectangleText;
            rectangleDib.bottom = minimum(rectangleText.top + m_pdraw2dbitmap->m_pimage->width(), rectangleText.bottom);
            rectangleDib.right = minimum(rectangleText.left + m_pdraw2dbitmap->m_pimage->height(), rectangleText.right);
            //m_pimage->to(pdraw2dgraphics, rectangleDib);

            {

               ::image::image_source imagesource(m_pdraw2dbitmap->m_pimage);

               auto rectangle = rectangleDib;

               ::image::image_drawing_options imagedrawingoptions(rectangle);

               ::image::image_drawing imagedrawing(imagedrawingoptions, imagesource);

               pdraw2dgraphics->draw(imagedrawing);

            }

            rectangleText.left += m_pdraw2dbitmap->m_pimage->width();

         }

      }

      auto pbrushText = createø < ::draw2d::brush > ();

      pdraw2dgraphics->set(pbrushText);

      pdraw2dgraphics->draw_text(strText, rectangleText, e_align_top_left);

   }


   bool button::keyboard_focus_is_focusable()
   {

      return is_window_enabled() && is_window_visible(::user::e_layout_sketch) && !windowing()->is_sandboxed();

   }


   void button::on_message_key_down(::message::message * pmessage)
   {

      auto pkey = pmessage->m_union.m_pkey;

      auto ekey = pkey->m_ekey;

      if (ekey == ::user::e_key_return || ekey == ::user::e_key_space)
      {

         if (!is_window_enabled()) return;

         auto ptopic = create_topic(::id_click);

         ptopic->m_puserelement = this;

         ptopic->m_actioncontext.m_pmessage = pkey;

         ptopic->m_actioncontext.add(e_source_user);

         route(ptopic);

         pmessage->m_bRet = ptopic->m_bRet || on_action();

         if (pmessage->m_bRet)
         {

            pkey->m_lresult = 1;

         }

      }

   }


   void button::on_message_key_up(::message::message * pmessage)
   {

      if (m_ebuttonstyle == e_button_style_push)
      {

         auto pkey = pmessage->m_union.m_pkey;

         if (pkey->m_ekey == ::user::e_key_space)
         {

            toggle_check(::e_source_user);

         }

      }
      else if (m_ebuttonstyle == e_button_style_push_group)
      {

         auto pkey = pmessage->m_union.m_pkey;

         if (pkey->m_ekey == ::user::e_key_space)
         {

            toggle_check(::e_source_user);

         }

      }

   }


   ::color::color button::_001GetButtonBackgroundColor()
   {

      ::color::color crBackground;

      if (!is_window_enabled())
      {

         crBackground = argb(255, 180, 180, 180);

      }
      else if (is_left_button_pressed() || echeck() == ::e_check_checked)
      {

         crBackground = argb(255, 240, 240, 240);

      }
      else if (::is_set(m_pitemHover))
      {

         crBackground = argb(255, 240, 240, 240);

      }
      else
      {

         crBackground = argb(255, 240, 240, 240);

      }

      return crBackground;

   }


   void button::handle(::topic * ptopic, ::handler_context * phandlercontext)
   {

      interaction::handle(ptopic, phandlercontext);

   }


   void button::_001OnNcDraw(::draw2d::graphics_pointer & pdraw2dgraphics)
   {


      _001OnButtonDrawBackground(pdraw2dgraphics);

      ::i32_rectangle rectangleX(this->size());

      auto pstyle = get_style(pdraw2dgraphics);

      auto colorBackground = get_color(pstyle, ::e_element_background, get_state());

      //auto & linkedpropertyCheck = m_linkedpropertyCheck;

      // ::string strType = ::platform::type(this).name();
      //
      // if (strType.contains("experience"))
      // {
      //
      //    information("experience");
      //
      // }

      auto echeck = this->echeck();

      if(echeck == ::e_check_checked)
      {
         
         if(windowing()->is_sandboxed())
         {

            ::i32_rectangle rectanglePush(rectangleX);
            
            rectanglePush.inflate(2);

            ::color::color colorBack(colorBackground);

            colorBack.hls_rate(0.0, -0.2, 0.0);

            rectanglePush.deflate(0, 0, 1, 1);

            ::color::color colorTopLeft(colorBack);

            ::color::color colorBottomRight(colorBack);

            colorTopLeft = argb(1.0, 0.2, 0.5, 0.8);

            colorBottomRight = argb(1.0, 0.2, 0.5, 0.8);

            pdraw2dgraphics->set_alpha_mode(::draw2d::e_alpha_mode_blend);

            pdraw2dgraphics->draw_inset_3d_rectangle(rectanglePush, colorTopLeft, colorBottomRight, 1.0);

            rectanglePush.deflate(1, 1, 0, 1);

            pdraw2dgraphics->fill_rectangle(rectanglePush, colorBack);

         }
         
      }

   }


   void button::_001OnButtonDrawBackground(::draw2d::graphics_pointer & pdraw2dgraphics)
   {

      ::i32_rectangle rectangleX(this->size());

      auto pstyle = get_style(pdraw2dgraphics);

      auto colorBackground = get_color(pstyle, ::e_element_background, get_state());

      //::color::color crBackground = _001GetButtonBackgroundColor();

      //auto & linkedpropertyCheck = m_linkedpropertyCheck;

      auto echeck = this->echeck();

      if(echeck == ::e_check_checked)
      {
         
         if(windowing()->is_sandboxed())
         {
            

            
         }
         else
         {
            
            ::i32_rectangle rectanglePush(rectangleX);

            ::color::color colorBack(colorBackground);

            colorBack.hls_rate(0.0, -0.2, 0.0);

            rectanglePush.deflate(0, 0, 1, 1);

            ::color::color colorTopLeft(colorBack);

            ::color::color colorBottomRight(colorBack);

            colorTopLeft.hls_rate(0.0, -0.65, 0.0);

            colorBottomRight.hls_rate(0.0, 0.75, 0.0);

            pdraw2dgraphics->set_alpha_mode(::draw2d::e_alpha_mode_blend);

            pdraw2dgraphics->draw_inset_3d_rectangle(rectanglePush, colorTopLeft, colorBottomRight, 1.0);

            rectanglePush.deflate(1, 1);

            pdraw2dgraphics->draw_inset_3d_rectangle(rectanglePush, colorTopLeft, colorBottomRight, 1.0);

            rectanglePush.deflate(1, 1);

            pdraw2dgraphics->draw_inset_3d_rectangle(rectanglePush, colorTopLeft, colorBottomRight, 1.0);

            rectanglePush.deflate(1, 1, 0, 1);

            pdraw2dgraphics->fill_rectangle(rectanglePush, colorBack);
               
         }

      }
      else
      {

         if (colorBackground.non_transparent())
         {

            pdraw2dgraphics->set_alpha_mode(::draw2d::e_alpha_mode_blend);

            pdraw2dgraphics->fill_rectangle(rectangleX, colorBackground);

         }

      }

   }


   void button::_001OnButtonDrawTextLayer(::draw2d::graphics_pointer & pdraw2dgraphics, ::i32_rectangle & rectText)
   {

      ::i32_rectangle rectangleText(rectText);

      if (m_estockicon == e_stock_icon_none)
      {

         auto strWindowText = get_window_text();

         //get_window_text(strText);

         if (strWindowText.has_character())
         {

            auto pstyle = get_style(pdraw2dgraphics);

            auto estate = get_state();

            ::color::color colorText = get_color(pstyle, e_element_text, estate);

            pdraw2dgraphics->set_solid_color(colorText);

            ::e_align ealign;

            if (m_ebuttonstyle == e_button_style_image_and_text)
            {

               if (m_ealignText)
               {

                  ealign = m_ealignText;

               }
               else
               {

                  ealign = e_align_top_left;

               }

            }
            else
            {

               if (m_ealignText)
               {

                  ealign = m_ealignText;

               }
               else
               {

                  ealign = e_align_center;

               }
            }

            pdraw2dgraphics->set_alpha_mode(::draw2d::e_alpha_mode_blend);

            string strText(strWindowText);

            strText.replace_with("", "\r");

            strText.replace_with("", "\n");

            auto sizeText = pdraw2dgraphics->get_text_extent(strText);

            auto textmetric = pdraw2dgraphics->get_text_metrics();

            auto dLineHeight = textmetric.get_line_height();

            ::f64 x;

            if (ealign & e_align_right)
            {

               x = rectangleText.right - sizeText.cx;

            }
            else if (ealign & e_align_horizontal_center)
            {

               x = rectangleText.left + (rectangleText.width() - sizeText.cx) / 2.;

            }
            else
            {

               x = rectangleText.left;

            }

            ::f64 y;

            if (ealign & e_align_bottom)
            {

               y = rectangleText.bottom - dLineHeight;

            }
            else if (ealign & e_align_vertical_center)
            {

               y = rectangleText.top + (rectangleText.height() - dLineHeight) / 2.;

            }
            else
            {

               y = rectangleText.top;

            }

            pdraw2dgraphics->_005DrawText(strText, x, y);

         }

      }
      else
      {

         auto pstyle = get_style(pdraw2dgraphics);

         ::color::color colorText = get_color(pstyle, e_element_text, get_state());

         pdraw2dgraphics->set_solid_color(colorText);

         auto pdraw2dpen = createø < ::draw2d::pen > ();

         pdraw2dpen->create_solid(1.0, colorText);

         pdraw2dgraphics->set(pdraw2dpen);

         ::i32_rectangle rectangleIcon(rectangleText);

         rectangleIcon.deflate(rectangleIcon.width() / 16, rectangleIcon.height() / 16);
         
         defer_construct_newø(m_pstockicon);
         
         m_pstockicon->m_estockiconNew = m_estockicon;

         pdraw2dgraphics->draw(rectangleIcon, m_pstockicon);

      }

   }


   void button::_001OnButtonDrawNormal(::draw2d::graphics_pointer & pdraw2dgraphics)
   {

      ::i32_rectangle rectangleX(this->size());

      pdraw2dgraphics->set_font(this, ::e_element_none);

      ::i32_rectangle rectangleMargin(2, 2, 2, 2);

      ::i32_rectangle rectangleBorder(2, 2, 2, 2);

      rectangleX.deflate(rectangleMargin);

      rectangleX.deflate(rectangleBorder);

      //if(m_ebuttonstyle != e_button_style_stock_icon)
      //{

         //_001OnButtonDrawBackground(pdraw2dgraphics);

      //}

//      if(m_pitemHover)
//      {
//
//         pdraw2dgraphics->fill_rectangle(::i32_rectangle(0, 0, 20, 20), argb(255, 255, 0, 0));
//
//      }

      ::i32_rectangle rectanglePadding(4, 4, 4,4);

      rectangleX.deflate(rectanglePadding);

      _001OnButtonDrawTextLayer(pdraw2dgraphics, rectangleX);

   }


   void button::_001OnButtonDrawBitmap(::draw2d::graphics_pointer & pdraw2dgraphics)
   {

      _001OnButtonDrawBackground(pdraw2dgraphics);

      if (!m_pdraw2dbitmap->m_pimage)
      {

         return;

      }

      ASSERT(m_pdraw2dbitmap->m_pimage); // required

      // use the main bitmap for up, the selected bitmap for down
      ::image::image_pointer pimage = m_pdraw2dbitmap->m_pimage;

      //

      if(echeck() == ::e_check_checked && m_pdraw2dbitmap->m_pimageSel.ok())
         pimage = m_pdraw2dbitmap->m_pimageSel;
      else if(::is_set(m_pitemHover) && is_window_enabled() && m_pdraw2dbitmap->m_pimageHover.ok())
         pimage = m_pdraw2dbitmap->m_pimageHover;
      else if(m_pdraw2dbitmap->m_pimageFocus.ok() && has_keyboard_focus())
         pimage = m_pdraw2dbitmap->m_pimageFocus;   // third image for focused
      else if(!is_window_enabled() && m_pdraw2dbitmap->m_pimageDisabled.ok())
         pimage = m_pdraw2dbitmap->m_pimageDisabled;   // last image for disabled

      auto rectangleX = this->rectangle();

      //::i32_rectangle rectangleMargin(4, 4, 4, 4);

      //::i32_rectangle rectangleBorder(2, 2,2 ,2);

      //rectangleX.deflate(rectangleMargin);

      //rectangleX.deflate(rectangleBorder);

      //::i32_rectangle rectanglePadding(4, 4,4,4);

      //rectangleX.deflate(rectanglePadding);

      if (pimage->area() > 0 && rectangleX.area() > 0)
      {

         ::i32_rectangle rectangleAspect;

         rectangleAspect.left = 0;

         rectangleAspect.top = 0;

         ::f64 dW = (::f64) rectangleX.width() / (::f64)pimage->width();

         ::f64 dH = (::f64) rectangleX.height() / (::f64) pimage->height();

         ::f64 dMin = minimum(minimum(dW, dH), 1.0);

         rectangleAspect.right = (::i32) (pimage->width() * dMin);

         rectangleAspect.bottom = (::i32) (pimage->height() * dMin);

         rectangleAspect.Align(e_align_center, rectangleX);

         pdraw2dgraphics->set_interpolation_mode(::draw2d::e_interpolation_mode_high_quality_bicubic);

         pdraw2dgraphics->set_alpha_mode(::draw2d::e_alpha_mode_blend);

         {

            ::image::image_source imagesource(pimage, ::i32_rectangle(pimage->get_size()));

            ::f64_rectangle rectangle(rectangleAspect);

            ::image::image_drawing_options imagedrawingoptions(rectangle);

            ::image::image_drawing imagedrawing(imagedrawingoptions, imagesource);

            pdraw2dgraphics->draw(imagedrawing);

         }

      }

   }


   void button::_001OnButtonDrawImageAndText(::draw2d::graphics_pointer & pdraw2dgraphics, bool bDecoration)
   {

      if (bDecoration)
      {

         _001OnButtonDrawBackground(pdraw2dgraphics);

      }

      auto rectangleX = this->rectangle();

      ::i32_rectangle rectanglePadded(rectangleX);

      ::i32 iPadding = 4;

      rectanglePadded.deflate(iPadding, iPadding);

      ::i32_rectangle rectangleAspect(rectanglePadded);

      if (m_pdraw2dbitmap)
      {
         if (m_pdraw2dbitmap->m_pimage)
         {

            ASSERT(m_pdraw2dbitmap->m_pimage); // required

            // use the main bitmap for up, the selected bitmap for down
            ::image::image_pointer pimage = m_pdraw2dbitmap->m_pimage;

            //

            if (echeck() == ::e_check_checked && m_pdraw2dbitmap->m_pimageSel.ok())
               pimage = m_pdraw2dbitmap->m_pimageSel;
            else if (::is_set(m_pitemHover) && is_window_enabled() && m_pdraw2dbitmap->m_pimageHover.ok())
               pimage = m_pdraw2dbitmap->m_pimageHover;
            else if (m_pdraw2dbitmap->m_pimageFocus.ok() && has_keyboard_focus())
               pimage = m_pdraw2dbitmap->m_pimageFocus;   // third image for focused
            else if (!is_window_enabled() && m_pdraw2dbitmap->m_pimageDisabled.ok())
               pimage = m_pdraw2dbitmap->m_pimageDisabled;   // last image for disabled

            if (pimage->area() > 0 && rectangleX.area() > 0)
            {

               rectangleAspect.left = 0;

               rectangleAspect.top = 0;

               ::f64 dW = (::f64)rectanglePadded.width() / (::f64)pimage->width();

               ::f64 dH = (::f64)rectanglePadded.height() / (::f64)pimage->height();

               ::f64 dMin = minimum(minimum(dW, dH), 1.0);

               rectangleAspect.right = (::i32)(pimage->width() * dMin);

               rectangleAspect.bottom = (::i32)(pimage->height() * dMin);

               rectangleAspect.Align(e_align_bottom_left, rectanglePadded);

               pdraw2dgraphics->set_interpolation_mode(::draw2d::e_interpolation_mode_high_quality_bicubic);

               pdraw2dgraphics->set_alpha_mode(::draw2d::e_alpha_mode_blend);

               {

                  ::image::image_source imagesource(pimage, ::i32_rectangle(pimage->get_size()));

                  ::f64_rectangle rectangle(rectangleAspect);

                  ::image::image_drawing_options imagedrawingoptions(rectangle);

                  ::image::image_drawing imagedrawing(imagedrawingoptions, imagesource);

                  pdraw2dgraphics->draw(imagedrawing);

               }

               rectangleAspect.left = rectangleAspect.right + iPadding;
               rectangleAspect.right = rectanglePadded.right;
               rectangleAspect.top = rectanglePadded.top;
               rectangleAspect.bottom = rectanglePadded.bottom;

            }

         }

      }

      _001OnButtonDrawTextLayer(pdraw2dgraphics, rectangleAspect);

   }


   void button::_001OnButtonDrawPush(::draw2d::graphics_pointer & pdraw2dgraphics)
   {

      auto pstyle = get_style(pdraw2dgraphics);

      auto rectangleX = this->rectangle();

      auto color = get_color(pstyle, e_element_background);

      status < ::color::color > color32;

      if(echeck() == ::e_check_checked)
      {

         color.hls_rate(0.0,- 0.2,- 0.3);

      }

      if(::is_set(m_pitemHover))
      {

         color.hls_rate(0.0,0.2,0.0);

      }

      color32 = color;

      ::color::color colorExt1TL;
      ::color::color colorExt2TL;
      ::color::color colorExt1BR;
      ::color::color colorExt2BR;

      colorExt1TL = color32;
      colorExt2TL = color32;
      colorExt1BR = color32;
      colorExt2BR = color32;

      if(echeck() == ::e_check_checked)
      {

         colorExt1TL.hls_rate(0.0,- 0.5,0.0);
         colorExt2TL.hls_rate(0.0,- 0.2,0.0);
         colorExt2BR.hls_rate(0.0,0.2,0.0);
         colorExt1BR.hls_rate(0.0,0.85,0.0);

      }
      else
      {

         colorExt1TL.hls_rate(0.0,0.85,0.0);
         colorExt2TL.hls_rate(0.0,0.2,0.0);
         colorExt2BR.hls_rate(0.0,- 0.2,0.0);
         colorExt1BR.hls_rate(0.0,- 0.5,0.0);

      }

      auto psystem = system();

      ::i32_rectangle rectangle = rectangleX;
      pdraw2dgraphics->color_blend_3dRect(rectangle,colorExt1TL,215,colorExt1BR,215);
      rectangle.deflate(1,1,1,1);
      pdraw2dgraphics->color_blend_3dRect(rectangle,colorExt1TL,210,colorExt1BR,210);
      rectangle.deflate(1,1,1,1);
      pdraw2dgraphics->color_blend_3dRect(rectangle,colorExt2TL,205,colorExt2BR,205);
      rectangle.deflate(1,1,1,1);
      pdraw2dgraphics->color_blend_3dRect(rectangle,colorExt2TL,200,colorExt2BR,200);
      rectangle.deflate(1,1,1,1);
      pdraw2dgraphics->fill_rectangle(rectangle,color32 & ::opacity(200));
      rectangle.deflate(1,1,1,1);

      ::i32 x1 = rectangle.left;
      ::i32 x2 = x1 + rectangle.width() / 3;

      rectangle.left = x1;
      rectangle.right = x2;
      rectangle.bottom = rectangle.top + 5;

      auto pdraw2dpen = createø < ::draw2d::pen > ();

      pdraw2dpen->create_solid(1, colorExt1TL);

      pdraw2dgraphics->set(pdraw2dpen);

      pdraw2dgraphics->color_blend_3dRect(rectangle,colorExt1TL,220,colorExt1BR,220);


   }


   void button::set_button_style(enum_button_style ebuttonstyle)
   {

      if (m_ebuttonstyle == ebuttonstyle)
      {

         return;

      }

      on_exit_button_style(m_ebuttonstyle);

      m_ebuttonstyle = ebuttonstyle;

      on_enter_button_style(ebuttonstyle);

   }


   void button::on_enter_button_style(enum_button_style ebuttonstyle)
   {

      if(ebuttonstyle == e_button_style_image || ebuttonstyle == e_button_style_image_and_text)
      {

         m_pdraw2dbitmap = create_newø < ::user::button::bitmap>();

      }
      else if(ebuttonstyle == e_button_style_list)
      {

         m_plist = create_newø < ::user::button::list_base>();

         //m_plist->m_pimagelistNormal         = nullptr;
         //m_plist->m_pimagelistItemHover      = nullptr;
         //m_plist->m_pimagelistSubItemHover   = nullptr;

      }
      else if(ebuttonstyle == e_button_style_push || ebuttonstyle == e_button_style_push_group)
      {

         //set_timer(16384,100_ms);

         USER_MESSAGE_LINK(::user::e_message_key_up, this, this, &button::on_message_key_up);

      }


   }


   void button::on_exit_button_style(enum_button_style ebuttonstyle)
   {

      if(ebuttonstyle == e_button_style_image|| ebuttonstyle == e_button_style_image_and_text)
      {

         m_pdraw2dbitmap.release();

      }
      else if(ebuttonstyle == e_button_style_list)
      {

         m_plist.release();

      }
      else if(ebuttonstyle == e_button_style_push || ebuttonstyle == e_button_style_push_group)
      {

         //kill_timer(16384);

      }

   }


   bool button::LoadBitmaps(::payload payload,::payload varSel,::payload varFocus,::payload varDisabled,::payload varHover)
   {

      if (m_ebuttonstyle != e_button_style_image &&
            m_ebuttonstyle != e_button_style_image_and_text)
      {

         set_button_style(e_button_style_image);

      }

      if(!payload.is_empty())
      {

         m_pdraw2dbitmap->m_pimage = image()->get_image(payload);

      }

      if(!varSel.is_empty())
      {

         m_pdraw2dbitmap->m_pimageSel = image()->get_image(varSel);

      }


      if(!varFocus.is_empty())
      {

         m_pdraw2dbitmap->m_pimageFocus = image()->get_image(varFocus);

      }


      if(!varDisabled.is_empty())
      {
         
         m_pdraw2dbitmap->m_pimageDisabled = image()->get_image(varDisabled);

      }


      if(!varHover.is_empty())
      {

         m_pdraw2dbitmap->m_pimageHover = image()->get_image(varHover);

      }

      return m_pdraw2dbitmap->m_pimage->is_set() && m_pdraw2dbitmap->m_pimage->area() > 0;

   }


   void button::pre_translate_message(::message::message * pmessage)
   {

      // Relay happenings from this button to the tool tip tool handler
      BaseToolTipRelayEvent(pmessage);

      return ::user::interaction::pre_translate_message(pmessage);

   }


   void button::BaseToolTipGetRect(::i32_rectangle & rectangle)
   {

      // use window client i32_rectangle as the tool i32_rectangle
      rectangle = this->rectangle();

   }


   ::i32 button::BaseToolTipGetIndex()
   {

      // use window dialog control atom as the index
      return GetDlgCtrlId().as_i32();
   }


   void button::_001OnButtonDrawList(::draw2d::graphics_pointer & pdraw2dgraphics)
   {
      ::i32_rectangle rectangleX;
      bool bItemHover;
      bool bSubItemHover;

      ::aura::draw_context * pdrawcontext = pdraw2dgraphics->::aura::simple_chain < ::aura::draw_context >::get_last();

      if(pdrawcontext != nullptr)
      {

         bItemHover     = pdrawcontext->m_bListItemHover;

         bSubItemHover  = pdrawcontext->m_bListSubItemHover;

      }
      else
      {

         if (get_form() != nullptr)
         {

            return;

         }

         bItemHover     = ::is_set(m_pitemHover);

         bSubItemHover  = bItemHover;

      }

      rectangleX = this->rectangle();

      ::i32_point point = rectangleX.top_left();

      point += ::i32_size(1, 1);

      if(bSubItemHover)
      {
         pdraw2dgraphics->draw_inset_3d_rectangle(
         rectangleX,
         rgb(255,255,255),
         rgb(155,155,105),
            1.0);

         if(m_plist->m_pimagelistSubItemHover != nullptr)
         {
            m_plist->m_pimagelistSubItemHover->draw(
            pdraw2dgraphics,
            m_plist->m_iImageSubItemHover,
            point,
            0);
         }
         else if(m_plist->m_pimagelistItemHover != nullptr)
         {
            m_plist->m_pimagelistItemHover->draw(
            pdraw2dgraphics,
            m_plist->m_iImageItemHover,
            point,
            0);
         }
         else if(m_plist->m_pimagelistNormal != nullptr)
         {
            m_plist->m_pimagelistNormal->draw(
            pdraw2dgraphics,
            m_plist->m_iImageNormal,
            point,
            0);
         }
      }
      else if(bItemHover)
      {
         if(m_plist->m_pimagelistItemHover != nullptr)
         {
            m_plist->m_pimagelistItemHover->draw(
            pdraw2dgraphics,
            m_plist->m_iImageItemHover,
            point,
            0);
         }
         else if(m_plist->m_pimagelistSubItemHover != nullptr)
         {
            m_plist->m_pimagelistSubItemHover->draw(
            pdraw2dgraphics,
            m_plist->m_iImageSubItemHover,
            point,
            0);
         }
         else if(m_plist->m_pimagelistNormal != nullptr)
         {
            m_plist->m_pimagelistNormal->draw(
            pdraw2dgraphics,
            m_plist->m_iImageNormal,
            point,
            0);
         }
      }
      else
      {
         if(m_plist->m_pimagelistNormal != nullptr)
         {
            m_plist->m_pimagelistNormal->draw(
            pdraw2dgraphics,
            m_plist->m_iImageNormal,
            point,
            0);
         }
         else if(m_plist->m_pimagelistItemHover != nullptr)
         {
            
            m_plist->m_pimagelistItemHover->draw(
            pdraw2dgraphics,
            
               m_plist->m_iImageItemHover,
            point,
            0);

         }
         else if(m_plist->m_pimagelistSubItemHover != nullptr)
         {
            
            m_plist->m_pimagelistSubItemHover->draw(
            pdraw2dgraphics,
            m_plist->m_iImageSubItemHover,
            point,
            0);

         }

      }

   }


   void button::BaseToolTipRelayEvent(class ::message::message *)
   {

   }


   bool button::is_custom_draw()
   {

      return m_ebuttonstyle == e_button_style_list;

   }


   void button::set_stock_icon(enum_stock_icon estockicon)
   {

      m_estockicon = estockicon;

   }


   enum_stock_icon button::get_stock_icon()
   {

      return m_estockicon;

   }


   bool button::on_click_generation(::item * pitem, ::user::mouse * pmouse)
   {

      if (m_ebuttonstyle == e_button_style_push)
      {

         toggle_check(::e_source_user);

      }
      else if (m_ebuttonstyle == e_button_style_push_group)
      {

         set_check(::e_check_checked, ::e_source_user);

      }

      return ::user::interaction::on_click_generation(pitem, pmouse);

   }


//   bool button::on_click(::item * pitem)
//   {
//
//
//      return ::user::interaction::on_click(pitem);
//
//   }


} // namespace user



