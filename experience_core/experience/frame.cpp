#include "platform.h"
#include "frame.h"
#include "aura/graphics/draw2d/domain.h"
#include "aura/graphics/draw2d/draw2d.h"
#include "aura/graphics/draw2d/pen.h"
#include "aura/graphics/image/context.h"
#include "aura/graphics/image/drawing.h"
#include "aura/graphics/image/source.h"
#include "aura/graphics/image/icon.h"
#include "aura/graphics/image/image.h"
#include "aura/graphics/image/imaging.h"
#include "aura/user/user/redraw.h"
#include "aura/windowing/windowing.h"
#include "berg/user/experience/control_box.h"
#include "berg/user/experience/frame_window.h"
#include "berg/user/experience/size_manager.h"


namespace experience_core
{


   frame::frame()
   {

      m_pointWindowIcon.x = 5;

      m_sizeIcon.cx = 32;

      m_sizeIcon.cy = 32;

      m_colorCaptionText = argb(255, 0, 0, 0);

      //m_rectangleX.set(0, 0, 0, 0);

   }


   frame::~frame()
   {

   }


   void frame::on_initialize_experience_frame()
   {

      constructø(m_ppenText1);
      constructø(m_ppenFace1);
      constructø(m_ppenHilight1);
      constructø(m_ppenShadow1);
      constructø(m_ppenDkShadow1);


      /*               auto estyle = translate_style(m_strStyle);

            set_style(estyle)*/;

   }


   string frame::get_default_user_style() const
   {

      return "TranslucidWarmLiteGray";

   }


   void frame::on_perform_top_down_layout(::draw2d::graphics_pointer & pdraw2dgraphics)
   {

      ::experience::frame::on_perform_top_down_layout(pdraw2dgraphics);

      auto pointBottomRight = m_pframewindow->const_layout().layout().raw_rectangle().bottom_right();

      auto pointLastBottomRight = m_pframewindow->const_layout().window().raw_rectangle().bottom_right();

      auto fDensity = pdraw2dgraphics->draw2d_domain()->get_density();

      if (pointBottomRight != pointLastBottomRight)
      {

         auto pointInnerBottomRight = pointBottomRight - ::i32_size(9 * fDensity, 9 * fDensity);

         auto pointInnerLastBottomRight = pointLastBottomRight - ::i32_size(9 * fDensity, 9 * fDensity);

         auto pointMinimumInnerBottomRight = pointInnerBottomRight.minimum(pointInnerLastBottomRight);

         ::i32_rectangle rectangleLeft;

         rectangleLeft.left = 0;
         rectangleLeft.right = pointBottomRight.x;
         rectangleLeft.top = 0;
         rectangleLeft.bottom = 7 * fDensity;

         pdraw2dgraphics->user_redraw()->set_need_redraw(rectangleLeft);

         ::i32_rectangle rectangleTop;

         rectangleTop.left = 0;
         rectangleTop.right = 7 * fDensity;
         rectangleTop.top = 0;
         rectangleTop.bottom = pointBottomRight.y;

         pdraw2dgraphics->user_redraw()->set_need_redraw(rectangleTop);

         ::i32_rectangle rectangleRight;

         rectangleRight.left = pointMinimumInnerBottomRight.x;
         rectangleRight.right = pointBottomRight.x;
         rectangleRight.top = 0;
         rectangleRight.bottom = pointBottomRight.y;

         rectangleRight.normalize();

         pdraw2dgraphics->user_redraw()->set_need_redraw(rectangleRight);

         ::i32_rectangle rectangleBottom;

         rectangleBottom.left = 0;
         rectangleBottom.right = pointBottomRight.x;
         rectangleBottom.top = pointMinimumInnerBottomRight.y;
         rectangleBottom.bottom = pointBottomRight.y;

         rectangleBottom.normalize();

         pdraw2dgraphics->user_redraw()->set_need_redraw(rectangleBottom);

      }

   }

   void frame::OnMove(::pointer<::user::interaction>pframewindow)
   {

      __UNREFERENCED_PARAMETER(pframewindow);

   }


   void frame::Glass(::draw2d::graphics_pointer & pdraw2dgraphics, const ::i32_rectangle & rectangleParam)
   {

      auto pframewindow = m_pframewindow;

      auto psystem = system();

      auto pimaging = psystem->imaging();

      ::i32_rectangle rectangleX(rectangleParam);

      ::i32_rectangle rectangleInflate;

      if (rectangleX.is_empty())
      {

         return;

      }


      ::i32 iInflate = 5; // raio 2 pixels + centro 1 pixel

      rectangleInflate = rectangleX;

      rectangleInflate.inflate(iInflate, iInflate);

      ::i32_rectangle rectangleScreen;

      pframewindow->best_monitor(&rectangleScreen);

      ::image::image_pointer pimage1;

      ::image::image_pointer pimage2;

      pimage1 = image()->create_image({ rectangleX.width() + iInflate * 2,  rectangleX.height() + iInflate * 2 }, pframewindow->draw2d_domain());

      pimage2 = image()->create_image({ rectangleX.width() + iInflate * 2,  rectangleX.height() + iInflate * 2 }, pframewindow->draw2d_domain());

      ::i32_rectangle rectangleWindow = rectangleX;

      pframewindow->client_to_screen()(rectangleWindow);

      ::i32_point pointInflate(iInflate, iInflate);

      auto point = rectangleX.top_left();

      point -= pointInflate;

      //bool b;

      {

         ::f64_rectangle rectangleSource(point, pimage1->get_size());

         ::image::image_source imagesource(pdraw2dgraphics, rectangleSource);

         ::f64_rectangle rectangleTarget(pimage1->get_size());

         ::image::image_drawing_options imagedrawingoptions(rectangleTarget);

         ::image::image_drawing imagedrawing(imagedrawingoptions, imagesource);

         //b = 

         auto pdraw2dgraphicsImage2 = pimage2->acquire_graphics();

         pdraw2dgraphicsImage2->draw(imagedrawing);

      }

      //b =

      auto ppixmapImage2 = pimage2->map();

      pimaging->blur(ppixmapImage2, 2);

      {

         ::f64_rectangle rectangleSource(pointInflate, rectangleX.size());

         ::image::image_source imagesource(pimage2, rectangleSource);

         ::f64_rectangle rectangleTarget(rectangleX);

         ::image::image_drawing_options imagedrawingoptions(rectangleTarget);

         ::image::image_drawing imagedrawing(imagedrawingoptions, imagesource);

         pdraw2dgraphics->draw(imagedrawing);

      }

   }


   status < ::color::color > frame::get_border_main_body_color()
   {

      return rgb(63, 150, 106);

   }


   void frame::ColorGlass(::draw2d::graphics_pointer & pdraw2dgraphics, const ::i32_rectangle & rectangle, const ::color::color & color32, ::u8 bAlpha)
   {

      pdraw2dgraphics->fill_rectangle(rectangle, color32 & ::opacity(bAlpha));

   }


   //void frame::set_user_style(::user::enum_style estyle)
   //{

   //   m_pframewindow->m_estyle = estyle;

   //   if (get_control_box().is_null())
   //   {

   //      return;

   //   }

   //   on_style_change();

   //}


   //frame::e_style frame::translate_style(const ::scoped_string & scopedstrStyle)
   //{

   //   string strStyle(scopedstrStyle);

   //   if(strStyle == "TranslucidLightBlue")
   //   {

   //      return StyleTranslucidLightBlue;

   //   }
   //   else if (strStyle == "TranslucidLightGreen")
   //   {

   //      return StyleTranslucidLightGreen;

   //   }
   //   else if (strStyle == "TranslucidWarmGray")
   //   {

   //      return StyleTranslucidWarmGray;

   //   }
   //   else if (strStyle == "TranslucidWarmLiteGray")
   //   {

   //      return StyleTranslucidWarmLiteGray;

   //   }
   //   else if(strStyle == "DarkWarmBlue")
   //   {

   //      return StyleDarkWarmBlue;

   //   }
   //   else if(strStyle == "WarmGray")
   //   {

   //      return StyleTranslucidWarmGray;

   //   }
   //   else if(strStyle == "BlueRedPurple")
   //   {

   //      return StyleBlueRedPurple;

   //   }
   //   else if(strStyle == "RedOrange")
   //   {

   //      return StyleRedOrange;

   //   }
   //   else if(strStyle == "LightBlue")
   //   {

   //      return StyleLightBlue;

   //   }
   //   else if (strStyle == "BlackBorder")
   //   {

   //      return StyleBlackBorder;

   //   }
   //   else if (strStyle == "LightGreen")
   //   {

   //      return StyleLightGreen;

   //   }
   //   else if (strStyle == "EveningSun")
   //   {

   //      return StyleEveningSun;

   //   }
   //   else if (strStyle == "BlackPiano")
   //   {

   //      return StyleBlackPiano;

   //   }
   //   else
   //   {

   //      return StyleLightBlue;

   //   }

   //}



   bool frame::get_element_rectangle(::i32_rectangle & rectangle, const ::e_element & eelement)
   {

      switch (eelement.m_eenum)
      {
      case e_element_top_left_icon:
      {

         auto pdrawicon = m_pframewindow->get_draw_icon();

         if (m_pframewindow == nullptr || pdrawicon == nullptr)
         {

            return false;

         }

         auto fDensity = m_pframewindow->draw2d_domain()->get_density();

         rectangle.left = m_pointWindowIcon.x;
         rectangle.top = m_pointWindowIcon.y;
         rectangle.right = rectangle.left + m_sizeIcon.cx * fDensity;
         rectangle.bottom = rectangle.top + m_sizeIcon.cy * fDensity;

         //rectangle.right = rectangle.left + pdrawicon->get_size().cx;
         //rectangle.bottom = rectangle.top + pdrawicon->get_size().cy;

         return true;

      }

      case e_element_move_grip_minimal:

         if (m_pframewindow == nullptr || m_pframewindow->const_layout().design().display() != ::e_display_minimal)
         {

            return false;

         }

         //rectangle.left = m_pointMoveGripMinimal.x + 2;
         //rectangle.top = m_pointMoveGripMinimal.y + 2;
         rectangle.right = rectangle.left + m_iCaptionHeight - 4;
         rectangle.bottom = rectangle.top + m_iCaptionHeight - 4;

         return true;

      default:
         break;
      }
      return false;

   }


   //   ::experience::enum_frame frame::experience_frame_hit_test(const ::i32_point &point, ::user::e_zorder ezorder)
   //   {
   //
   //      return ::experience::frame::experience_frame_hit_test(point, ezorder);
   ////               ::i32_rectangle rectangle;
   ////               for(const ::e_element & eelement = (enum_element)(::e_element_none + 1);
   ////                     eelement < ElementEnd;
   ////                     eelement++)
   ////               {
   ////                  get_element_rectangle(rectangle, eelement);
   ////                  if(rectangle.contains(point))
   ////                  {
   ////                     eelementParam = eelement;
   ////                     return true;
   ////                  }
   ////               }
   ////               return false;
   //   }
   //

   void frame::set_moveable_border_color(const ::color::color & colorMoveableBorder)
   {

      m_colorMoveableBorder = colorMoveableBorder;

      ::color::color color;

      color = colorMoveableBorder;
      color.hls_rate(0.0, 0.5, 0.0);
      m_colorMoveableBorderHilight = color;
      m_colorMoveableBorderHilight.m_u8Opacity = 255;

      color = colorMoveableBorder;
      color.hls_rate(0.0, -0.3, 0.0);
      m_colorMoveableBorderShadow = color;
      m_colorMoveableBorderShadow.m_u8Opacity = 255;

      color = colorMoveableBorder;
      color.hls_rate(8.0, -0.8, 0.0);
      m_colorMoveableBorderDkShadow = color;
      m_colorMoveableBorderDkShadow.m_u8Opacity = 255;

      m_colorCaptionTextBk = m_colorMoveableBorderShadow;

   }


   void frame::set_button_color_schema_001(const ::color::color & colorMoveableBorder)
   {

      //               defer_create_user_schema(schema_button);

      //               ::color::color crBase = crMoveableBorder;
      //
      //               color ca;
      //
      //               ca.set_rgb(crBase);
      //               ca.hls_rate(0.0, -0.49, -0.49);
      //               create_color(color_border, ca.get_rgb() | (0xff << 24));
      //
      //               ca.set_rgb(crBase);
      //               ca.hls_rate(0.0, -0.11, -0.11);
      //               create_color(color_background, ca.get_rgb() | (0xff << 24));
      //
      //               ca.set_rgb(crBase);
      //               ca.hls_rate(0.0, -0.49, -0.49);
      //               create_color(color_text_normal, ca.get_rgb() | (0xff << 24));
      //
      //
      //
      //
      //               ca.set_rgb(crBase);
      //               ca.hls_rate(0.0, -0.45, 0.11);
      //               create_color(color_border_hover, ca.get_rgb() | (0xff << 24));
      //
      //               ca.set_rgb(crBase);
      //               ca.hls_rate(0.0, 0.33, 0.0);
      //               create_color(color_background_hover,ca.get_rgb() | (0xff << 24));
      //
      //               ca.set_rgb(crBase);
      //               ca.hls_rate(0.0, -0.55, 0.11);
      //               create_color(color_text_hover, ca.get_rgb() | (0xff << 24));

   }


   void frame::set_frame_color_system_default_001(::draw2d::graphics_pointer & pdraw2dgraphics)
   {

      auto pframewindow = m_pframewindow;

      //auto psystem = system();

      //auto pdraw2d = psystem->draw2d();

      //auto pdraw2dgraphics = pdraw2d->create_memory_graphics(m_pframewindow);

      auto pstyle = pframewindow->get_style();

      m_ppenText1->create_solid(1, pframewindow->get_color(pstyle, ::e_element_button_text));
      m_ppenFace1->create_solid(1, pframewindow->get_color(pstyle, ::e_element_button_background));
      m_ppenHilight1->create_solid(1, pframewindow->get_color(pstyle, ::e_element_button_hilite));
      m_ppenShadow1->create_solid(1, pframewindow->get_color(pstyle, ::e_element_button_shadow));
      m_ppenDkShadow1->create_solid(1, pframewindow->get_color(pstyle, ::e_element_button_dark_shadow));
      m_colorDkShadow = pframewindow->get_color(pstyle, ::e_element_button_dark_shadow);
      m_colorFrameBorder = argb(255, 0, 0, 0);

   }


   void frame::on_style_change_001_and_002(::draw2d::graphics_pointer & pdraw2dgraphics)
   {

      auto pcontrolbox = get_control_box();

      m_minSize = i32_size(144, 48);

      m_minSize.cy = 48;

      if (pcontrolbox)
      {

         pcontrolbox->set_button_color_system_default_001();

      }

      set_frame_color_system_default_001(pdraw2dgraphics);

      auto pframewindow = m_pframewindow;

      //auto estyle = pframewindow->m_estyle;

      auto colorBorder = pframewindow->get_moveable_border_color();

      set_moveable_border_color(colorBorder);

      set_button_color_schema_001(m_colorMoveableBorder);

      if (m_pframewindow->m_estyle == ::user::StyleTranslucidWarmGray || m_pframewindow->m_estyle == ::user::StyleDarkWarmBlue)
      {

         pcontrolbox->m_colorBackground = m_colorCaptionTextBk;

         m_colorCaptionText = argb(255, 255, 255, 255);

      }
      else if (m_pframewindow->m_estyle == ::user::StyleBlackPiano || m_pframewindow->m_estyle == ::user::StyleBlackBorder)
      {

         pcontrolbox->m_colorBackground = m_colorCaptionTextBk;

         m_colorCaptionText = argb(255, 255, 255, 255);

      }

   }


   //::color::color frame::get_style_moveable_border_color(::user::enum_style estyle)
   //{
   //   switch(m_pframewindow->m_estyle)
   //   {
   //   case ::user::StyleLightBlue:
   //   case ::user::StyleTranslucidLightBlue:
   //      return rgb(116, 160, 220);
   //   case ::user::StyleBlackPiano:
   //   case ::user::StyleBlackBorder:
   //      return rgb(0, 0, 0);
   //   case ::user::StyleTranslucidWarmGray:
   //      return argb(255, 190, 184, 177);
   //      break;
   //   case ::user::StyleDarkWarmBlue:
   //      return argb(255,34,54,75);
   //      break;
   //   case ::user::StyleLightGreen:
   //   case ::user::StyleTranslucidLightGreen:
   //      return rgb(116, 220, 160) | 0xff000000;
   //   case ::user::StyleRedOrange:
   //      return rgb(255, 170, 136) | 0xff000000;
   //   case ::user::StyleBlueRedPurple:
   //      return rgb(200, 100, 220) | 0xff000000;
   //   case ::user::StyleEveningSun:
   //      return rgb(255, 210, 100) | 0xff000000;
   //   case ::user::StyleTranslucidWarmLiteGray:
   //      return rgb(239, 230, 219) | 0xff000000;
   //   }


   //   // Light Green/Translucid Light Green
   //   return rgb(116, 220, 160) | 0xff000000;

   //}


   //bool frame::is_translucid_style(e_style estyle)
   //{


   //}


   void frame::Draw3dRectSide(::draw2d::graphics_pointer & pdraw2dgraphics, const ::i32_rectangle & rectangleParam, enum_border eborder, const ::color::color & colorTopLeft, const ::color::color & colorBottomRight)
   {

      ::i32_rectangle rectangle(rectangleParam);

      ::i32 x = rectangle.left;
      ::i32 y = rectangle.top;
      ::i32 cx = rectangle.width();
      ::i32 cy = rectangle.height();

      pdraw2dgraphics->set_alpha_mode(::draw2d::e_alpha_mode_blend);

      ::draw2d::pen_pointer pdraw2dpen;

      if (eborder & e_border_top || eborder & e_border_left)
      {

         constructø(pdraw2dpen);

         pdraw2dpen->create_solid(1.0, colorTopLeft);

         pdraw2dgraphics->set(pdraw2dpen);

      }

      if (eborder & e_border_top)
      {

         pdraw2dgraphics->line(
            x, y,
         x + cx, y);

      }

      if (eborder & e_border_left)
      {

         pdraw2dgraphics->line(
            x, y,
x, y + cy);

      }

      if ((eborder & e_border_right || eborder & e_border_bottom) && (!pdraw2dpen || pdraw2dpen->m_color != colorBottomRight))
      {

         constructø(pdraw2dpen);

         pdraw2dpen->create_solid(1.0, colorBottomRight);

         pdraw2dgraphics->set(pdraw2dpen);

      }

      if (eborder & e_border_right)
      {

         pdraw2dgraphics->line(
            x + cx, y,
            x + cx, y + cy);

      }

      if (eborder & e_border_bottom)
      {

         pdraw2dgraphics->line(x, y + cy,
x + cx, y + cy);

      }

   }


   void frame::_on_style_change(::draw2d::graphics_pointer & pdraw2dgraphics)
   {


   }


   void frame::_001OnDraw(::draw2d::graphics_pointer & pdraw2dgraphics)
   {

      //return; // abcxxx
      //informationf("experience_core::frame::_001OnDraw        enabled=%d", (int) m_pframewindow->is_frame_experience_enabled());

      if (!m_pframewindow->is_frame_experience_enabled())
      {

         return;

      }

      //

      pdraw2dgraphics->set_text_rendering_hint(::write_text::e_rendering_anti_alias);

      auto pframewindow = m_pframewindow;

      if (!pframewindow->layout().is_full_screen() && !pframewindow->layout().is_zoomed() && !pframewindow->layout().is_iconic() && !m_pframewindow->frame_is_transparent() && m_pframewindow->m_bShowControlBox)
      {
         
         //informationf("experience_core::frame::_001OnDraw        on_draw_frame");

         on_draw_frame(pdraw2dgraphics);

      }

      if (pframewindow->layout().is_minimal())
      {
         
         informationf("experience_core::frame::_001OnDraw        Draw Minimal Caption Bar");

         ::i32_rectangle rectangleIcon;

         if (get_element_rectangle(rectangleIcon, e_element_top_left_icon))
         {

            auto pdrawicon = m_pframewindow->get_draw_icon();

            if (::is_set(pdrawicon))
            {

               ::image::image_source imagesource(pdrawicon);

               ::image::image_drawing_options imagedrawingoptions(rectangleIcon);

               ::image::image_drawing imagedrawing(imagedrawingoptions, imagesource);

               pdraw2dgraphics->draw(imagedrawing);

            }

         }

         ::i32_rectangle rectangleGrip;

         if (get_element_rectangle(rectangleGrip, e_element_move_grip_minimal))
         {

            ::i32 i = 0;

            while (i < rectangleGrip.width() - 5 + 1)
            {

               ::f64_rectangle rectangle(rectangleGrip.left + i, rectangleGrip.top, 3, rectangleGrip.height());

               pdraw2dgraphics->draw_inset_3d_rectangle(rectangle, argb(110, 230, 230, 230), argb(110, 130, 130, 130), 1.0);

               i += 5;

            }

         }

      }
      else if (!pframewindow->layout().is_full_screen() && !m_pframewindow->frame_is_transparent())
      {

         //informationf("experience_core::frame::_001OnDraw        DrawCaptionBar");
         
         //informationf("experience_core::frame::_001OnDraw        translation %s", pdraw2dgraphics->translation_friendly_text().c_str());
         
         //informationf("experience_core::frame::_001OnDraw        clipbox %s", pdraw2dgraphics->clip_box_friendly_text().c_str());

         _001DrawCaptionBar(pdraw2dgraphics);

      }

   }


   void frame::_001DrawCaptionBar(::draw2d::graphics_pointer& pdraw2dgraphics)
   {

      //pdraw2dgraphics->fill_rectangle(m_rectangleCaptionTextBk, m_colorCaptionTextBk);
      pdraw2dgraphics->fill_rectangle(m_rectangleCaption, m_colorCaptionTextBk);

      ::i32_rectangle rectangleIcon;

      auto pframewindow = m_pframewindow;

      status < ::color::color > crMoveableBorder;

      status < ::color::color > crMoveableBorderHilight;

      status < ::color::color > crMoveableBorderShadow;

      auto strWindowText = pframewindow->get_window_text();

      //pframewindow->get_window_text(str);

      if (pframewindow->is_active_window())
      {

         crMoveableBorder = m_colorMoveableBorder;

         crMoveableBorderHilight = m_colorMoveableBorderHilight;

         crMoveableBorderShadow = m_colorMoveableBorderShadow;

      }
      else
      {

         auto pstyle = pframewindow->get_style(pdraw2dgraphics);

         crMoveableBorder = pframewindow->get_color(pstyle, ::e_element_button_background);

         crMoveableBorderHilight = pframewindow->get_color(pstyle, ::e_element_button_hilite);

         crMoveableBorderShadow = pframewindow->get_color(pstyle, ::e_element_button_shadow);

      }

#if !defined(UNIVERSAL_WINDOWS)

      ::i32_rectangle rectangle;

      pframewindow->window_rectangle(rectangle);

      rectangle -= rectangle.top_left();

      if (get_element_rectangle(rectangleIcon, e_element_top_left_icon))
      {

         auto pdrawicon = m_pframewindow->get_draw_icon();

         if (::is_set(pdrawicon) && pdrawicon->is_ok())
         {

            pdraw2dgraphics->set_alpha_mode(::draw2d::e_alpha_mode_blend);

            ::image::image_source imagesource(pdrawicon);

            ::image::image_drawing_options imagedrawingoptions(rectangleIcon);

            ::image::image_drawing imagedrawing(imagedrawingoptions, imagesource);

            pdraw2dgraphics->draw(imagedrawing);

         }

      }

      auto wstrWindowText = pframewindow->get_window_text();

      pdraw2dgraphics->set_solid_color(m_colorCaptionText);

      pdraw2dgraphics->set_font(pframewindow, ::e_element_window_title);

      pdraw2dgraphics->set_alpha_mode(::draw2d::e_alpha_mode_blend);

      if (wstrWindowText.has_character() && pdraw2dgraphics->m_pwritetextfont)
      {

         pdraw2dgraphics->_DrawText(wstrWindowText, m_rectangleWindowText, { e_align_left, e_align_vertical_center }, e_draw_text_no_prefix);

      }

#endif

   }


   void frame::on_draw_frame(::draw2d::graphics_pointer & pdraw2dgraphics)
   {

      __UNREFERENCED_PARAMETER(pdraw2dgraphics);

   }


   ::experience::enum_frame frame::experience_frame_hit_test(const ::i32_point & pointCursor, ::user::e_zorder ezorder)
   {

      //::experience::enum_frame etest = ::item_t{::e_element_client;
      //{
         //      m_pframewindow->GetEventWindow()->screen_to_client()(point);

         auto rectangleEvent = m_pframewindow->raw_rectangle();

         if(m_pframewindow->windowing()->has_readily_gettable_absolute_coordinates())
         {

            m_pframewindow->client_to_screen()(rectangleEvent);

         }

         ::i32_rectangle rectangle;
         ::i32_point pointCenter = rectangleEvent.center();
         auto egrip = m_pframewindow->size_manager()->GetGripMask();

         ::i32_point pointHitTest = pointCursor;

         //                  if(rectangleEvent.left < 0)
         //                     pointHitTest.x -= rectangleEvent.left;
         //                  if(rectangleEvent.top < 0)
         //                     pointHitTest.y -= rectangleEvent.top;

         if (egrip & e_grip_top_left)
         {
            rectangle = rectangleEvent;
            rectangle.right = rectangle.left + 16;
            rectangle.bottom = rectangle.top + 5;
            if (rectangle.contains(pointHitTest))
            {
               return ::experience::e_frame_sizing_top_left;
               // goto SizingSuccess;
            }
            rectangle = rectangleEvent;
            rectangle.right = rectangle.left + 5;
            rectangle.bottom = rectangle.top + 16;
            if (rectangle.contains(pointHitTest))
            {
               return ::experience::e_frame_sizing_top_left;
               // goto SizingSuccess;
            }
         }
         if (egrip & e_grip_top_right)
         {
            rectangle = rectangleEvent;
            rectangle.left = rectangle.right - 16;
            rectangle.bottom = rectangle.top + 5;
            if (rectangle.contains(pointHitTest))
            {
               return ::experience::e_frame_sizing_top_right;
               // goto SizingSuccess;
            }
            rectangle = rectangleEvent;
            rectangle.left = rectangle.right - 5;
            rectangle.bottom = rectangle.top + 16;
            if (rectangle.contains(pointHitTest))
            {
               return ::experience::e_frame_sizing_top_right;
               // goto SizingSuccess;
            }
         }
         if (egrip & e_grip_bottom_right)
         {
            rectangle = rectangleEvent;
            rectangle.left = rectangle.right - 16;
            rectangle.top = rectangle.bottom - 5;
            if (rectangle.contains(pointHitTest))
            {
               return ::experience::e_frame_sizing_bottom_right;
               // goto SizingSuccess;
            }
            rectangle = rectangleEvent;
            rectangle.left = rectangle.right - 5;
            rectangle.top = rectangle.bottom - 16;
            if (rectangle.contains(pointHitTest))
            {
               return ::experience::e_frame_sizing_bottom_right;
               // goto SizingSuccess;
            }
         }
         if (egrip & e_grip_bottom_left)
         {
            rectangle = rectangleEvent;
            rectangle.right = rectangle.left + 16;
            rectangle.top = rectangle.bottom - 5;
            if (rectangle.contains(pointHitTest))
            {
               return ::experience::e_frame_sizing_bottom_left;
               // goto SizingSuccess;
            }
            rectangle = rectangleEvent;
            rectangle.right = rectangle.left + 5;
            rectangle.top = rectangle.bottom - 16;
            if (rectangle.contains(pointHitTest))
            {
               return ::experience::e_frame_sizing_bottom_left;
               // goto SizingSuccess;
            }
         }
         if (egrip & e_grip_top)
         {
            rectangle.top = rectangleEvent.top;
            rectangle.left = pointCenter.x - 8;
            rectangle.right = pointCenter.x + 8;
            rectangle.bottom = rectangleEvent.top + 5;
            if (rectangle.contains(pointHitTest))
            {
               return ::experience::e_frame_sizing_top;
               // goto SizingSuccess;
            }
         }
         if (egrip & e_grip_bottom)
         {
            rectangle.top = rectangleEvent.bottom - 5;
            rectangle.left = pointCenter.x - 8;
            rectangle.right = pointCenter.x + 8;
            rectangle.bottom = rectangleEvent.bottom;
            if (rectangle.contains(pointHitTest))
            {
               return ::experience::e_frame_sizing_bottom;
               // goto SizingSuccess;
            }
         }
         if (egrip & e_grip_left)
         {
            rectangle.top = pointCenter.y - 8;
            rectangle.left = rectangleEvent.left;
            rectangle.right = rectangleEvent.left + 5;
            rectangle.bottom = pointCenter.y + 8;
            if (rectangle.contains(pointHitTest))
            {
               return ::experience::e_frame_sizing_left;
               // goto SizingSuccess;
            }
         }
         if (egrip & e_grip_right)
         {
            rectangle.top = pointCenter.y - 8;
            rectangle.left = rectangleEvent.right - 5;
            rectangle.right = rectangleEvent.right;
            rectangle.bottom = pointCenter.y + 8;
            if (rectangle.contains(pointHitTest))
            {
               return ::experience::e_frame_sizing_right;
               // goto SizingSuccess;
            }
         }

         auto rectangleCaption = m_rectangleCaption;
         rectangleCaption.offset(rectangleEvent.top_left());

         if (rectangleCaption.contains(pointHitTest))
         {

            return ::experience::e_frame_title_bar;

         }

         return ::experience::e_frame_client;
//            return m_pframewindow->m_pitemClient;
      //   goto SizingNone;
      //SizingSuccess:
      //   return etest;
      //SizingNone:;
      //}
      //return ::item_t{::e_element_client;
   }


   //::item_pointer frame::experience_frame_hit_test(const ::i32_point & point, ::user::e_zorder ezorder)
   //{

   //   //::experience::enum_frame etest = ::item_t{::e_element_client;

   //   {
   //      //      m_pframewindow->screen_to_client()(point);
   //      ::i32_rectangle rectangleEvent;
   //      m_pframewindow->window_rectangle(rectangleEvent);
   //      ::i32_rectangle rectangle;
   //      ::i32_point pointCenter = rectangleEvent.center();
   //      auto egrip = m_pframewindow->size_manager()->GetGripMask();

   //      ::i32_point pointHitTest = point;

   //      //if(rectangleEvent.left < 0)
   //      // pointHitTest.x -= rectangleEvent.left;
   //      //if(rectangleEvent.top < 0)
   //      // pointHitTest.y -= rectangleEvent.top;

   //      if ((egrip & e_grip_top_left) == e_grip_top_left)
   //      {
   //         rectangle = rectangleEvent;
   //         rectangle.right = rectangle.left + 16;
   //         rectangle.bottom = rectangle.top + 5;
   //         if (rectangle.contains(pointHitTest))
   //         {
   //            return m_pframewindow->defer_item(::item_t{ ::e_element_sizing_top_left });
   //            // goto SizingSuccess;
   //         }
   //         rectangle = rectangleEvent;
   //         rectangle.right = rectangle.left + 5;
   //         rectangle.bottom = rectangle.top + 16;
   //         if (rectangle.contains(pointHitTest))
   //         {
   //            return m_pframewindow->defer_item(::item_t{ ::e_element_sizing_top_left });
   //            // goto SizingSuccess;
   //         }
   //      }
   //      if ((egrip & e_grip_top_right) == e_grip_top_right)
   //      {
   //         rectangle = rectangleEvent;
   //         rectangle.left = rectangle.right - 16;
   //         rectangle.bottom = rectangle.top + 5;
   //         if (rectangle.contains(pointHitTest))
   //         {
   //            return m_pframewindow->defer_item(::item_t{ ::e_element_sizing_top_right });
   //            // goto SizingSuccess;
   //         }
   //         rectangle = rectangleEvent;
   //         rectangle.left = rectangle.right - 5;
   //         rectangle.bottom = rectangle.top + 16;
   //         if (rectangle.contains(pointHitTest))
   //         {
   //            return m_pframewindow->defer_item(::item_t{ ::e_element_sizing_top_right });
   //            // goto SizingSuccess;
   //         }
   //      }
   //      if ((egrip & e_grip_bottom_right) == e_grip_bottom_right)
   //      {
   //         rectangle = rectangleEvent;
   //         rectangle.left = rectangle.right - 16;
   //         rectangle.top = rectangle.bottom - 5;
   //         if (rectangle.contains(pointHitTest))
   //         {
   //            return m_pframewindow->defer_item(::item_t{ ::e_element_sizing_bottom_right });
   //            // goto SizingSuccess;
   //         }
   //         rectangle = rectangleEvent;
   //         rectangle.left = rectangle.right - 5;
   //         rectangle.top = rectangle.bottom - 16;
   //         if (rectangle.contains(pointHitTest))
   //         {
   //            return m_pframewindow->defer_item(::item_t{ ::e_element_sizing_bottom_right });
   //            // goto SizingSuccess;
   //         }
   //      }
   //      if ((egrip & e_grip_bottom_left) == e_grip_bottom_left)
   //      {
   //         rectangle = rectangleEvent;
   //         rectangle.right = rectangle.left + 16;
   //         rectangle.top = rectangle.bottom - 5;
   //         if (rectangle.contains(pointHitTest))
   //         {
   //            return m_pframewindow->defer_item(::item_t{ ::e_element_sizing_bottom_left });
   //            // goto SizingSuccess;
   //         }
   //         rectangle = rectangleEvent;
   //         rectangle.right = rectangle.left + 5;
   //         rectangle.top = rectangle.bottom - 16;
   //         if (rectangle.contains(pointHitTest))
   //         {
   //            return m_pframewindow->defer_item(::item_t{ ::e_element_sizing_bottom_left });
   //            // goto SizingSuccess;
   //         }
   //      }
   //      if ((egrip & e_grip_top) == e_grip_top)
   //      {
   //         rectangle.top = rectangleEvent.top;
   //         rectangle.left = pointCenter.x - 8;
   //         rectangle.right = pointCenter.x + 8;
   //         rectangle.bottom = rectangleEvent.top + 5;
   //         if (rectangle.contains(pointHitTest))
   //         {
   //            return m_pframewindow->defer_item(::item_t{ ::e_element_sizing_top });
   //            // goto SizingSuccess;
   //         }
   //      }
   //      if ((egrip & e_grip_bottom) == e_grip_bottom)
   //      {
   //         rectangle.top = rectangleEvent.bottom - 5;
   //         rectangle.left = pointCenter.x - 8;
   //         rectangle.right = pointCenter.x + 8;
   //         rectangle.bottom = rectangleEvent.bottom;
   //         if (rectangle.contains(pointHitTest))
   //         {
   //            return m_pframewindow->defer_item(::item_t{ ::e_element_sizing_bottom });
   //            // goto SizingSuccess;
   //         }
   //      }
   //      if ((egrip & e_grip_left) == e_grip_left)
   //      {
   //         rectangle.top = pointCenter.y - 8;
   //         rectangle.left = rectangleEvent.left;
   //         rectangle.right = rectangleEvent.left + 5;
   //         rectangle.bottom = pointCenter.y + 8;
   //         if (rectangle.contains(pointHitTest))
   //         {
   //            return m_pframewindow->defer_item(::item_t{ ::e_element_sizing_left });
   //            // goto SizingSuccess;
   //         }
   //      }
   //      if ((egrip & e_grip_right) == e_grip_right)
   //      {
   //         rectangle.top = pointCenter.y - 8;
   //         rectangle.left = rectangleEvent.right - 5;
   //         rectangle.right = rectangleEvent.right;
   //         rectangle.bottom = pointCenter.y + 8;
   //         if (rectangle.contains(pointHitTest))
   //         {
   //            return m_pframewindow->defer_item(::item_t{ ::e_element_sizing_right });
   //            // goto SizingSuccess;
   //         }
   //      }
   //      goto SizingNone;
   //   SizingSuccess:
   //      return etest;
   //   SizingNone:;
   //   }
   //   return ::item_t{::e_element_client;
   //}

   
   void frame::place_set_need_redraw(const ::i32_rectangle & rectangleAfter, const ::i32_rectangle & rectangleBefore, ::draw2d::graphics * pdraw2dgraphics)
   {

      auto rectangle = rectangleAfter.get_union(rectangleBefore);
   
      m_pframewindow->set_need_redraw({ rectangle }, pdraw2dgraphics);

   }


   void frame::GetBorderRectangle(const ::i32_rectangle & rectangleOuter, ::i32_rectangle * lprect, enum_border eside)
   {

      ::i32_rectangle rectangleHosting;

      rectangleHosting = m_pframewindow->hosting_rectangle();

      ::i32_rectangle rectangle;

      if (eside == e_border_top)
      {

         rectangle.left = rectangleOuter.left;
         rectangle.right = rectangleOuter.right;
         rectangle.top = rectangleOuter.top;
         rectangle.bottom = rectangleHosting.top;

      }
      else if (eside == e_border_left)
      {

         rectangle.left = rectangleOuter.left;
         rectangle.right = rectangleHosting.left;
         rectangle.top = rectangleHosting.top;
         rectangle.bottom = rectangleHosting.bottom;

      }
      else if (eside == e_border_right)
      {

         rectangle.left = rectangleHosting.right;
         rectangle.right = rectangleOuter.right;
         rectangle.top = rectangleHosting.top;
         rectangle.bottom = rectangleHosting.bottom;

      }
      else if (eside == e_border_bottom)
      {
         
         rectangle.left = rectangleOuter.left;
         rectangle.right = rectangleOuter.right;
         rectangle.top = rectangleHosting.bottom;
         rectangle.bottom = rectangleOuter.bottom;

      }
      
      *lprect = rectangle;

   }


   void frame::GetBorderRectangle(const ::i32_rectangle & rectangleOuter, ::i32 iDeflate, ::i32_rectangle * lprect, enum_border eside)
   {

      const ::e_display & edisplay = m_pframewindow->const_layout().design().display();

      ::i32_rectangle rectangleInner(rectangleOuter);

      rectangleInner.deflate(
         edisplay & e_display_left ? 0 : 1,
         edisplay & e_display_top ? 0 : 1,
         edisplay & e_display_right ? 0 : 1,
         edisplay & e_display_bottom ? 0 : 1);

      ::i32_rectangle rectangle;

      if (eside == e_border_top)
      {
         rectangle.left = rectangleOuter.left;
         rectangle.right = rectangleOuter.right;
         rectangle.top = rectangleOuter.top;
         rectangle.bottom = rectangleInner.top;
      }
      else if (eside == e_border_left)
      {
         rectangle.left = rectangleOuter.left;
         rectangle.right = rectangleInner.left;
         rectangle.top = rectangleInner.top;
         rectangle.bottom = rectangleInner.bottom;
      }
      else if (eside == e_border_right)
      {
         rectangle.left = rectangleInner.right;
         rectangle.right = rectangleOuter.right;
         rectangle.top = rectangleInner.top;
         rectangle.bottom = rectangleInner.bottom;
      }
      else if (eside == e_border_bottom)
      {
         rectangle.left = rectangleOuter.left;
         rectangle.right = rectangleOuter.right;
         rectangle.top = rectangleInner.bottom;
         rectangle.bottom = rectangleOuter.bottom;
      }
      *lprect = rectangle;
   }


   ::i32_rectangle frame::outer_frame()
   {

      auto rectangle = m_pframewindow->raw_rectangle();

      rectangle.deflate(3);

      return rectangle;

   }


} // namespace experience



