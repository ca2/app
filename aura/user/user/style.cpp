#include "platform.h"
#include "acme/constant/id.h"
#include "acme/handler/topic.h"
#include "aura/graphics/draw2d/draw2d.h"
#include "aura/graphics/draw2d/path.h"
#include "aura/graphics/draw2d/pen.h"
#include "aura/graphics/user/control_box_button.h"
#include "aura/graphics/user/control_box_icon.h"
#include "style.h"
#include "interaction.h"
#include "aura/platform/node.h"


namespace user
{


   style::style()
   {


   }


   //style::style(::particle * pparticle) :
   //{

   //   m_puserstyle = this;
   //   m_pgraphics = nullptr;

   //   default_style_construct();

   //}


   style::~style()
   {

   }


   void style::default_style_construct()
   {

      m_iUpdate = 0;

   }


   void style::initialize(::particle * pparticle)
   {

      style_base::initialize(pparticle);

      default_style_construct();

      auto bSystemDarkMode = system()->dark_mode();

      //system()->set_dark_mode(bOperatingSystemDarkMode);

      //pnode->_get_os_theme_colors();

      m_puserstyleComposite = this;

      auto psystem = system();

      auto pdraw2d = psystem->draw2d();
      
      auto pwritetext = pdraw2d->write_text();
      
      if(pwritetext)
      {

         m_pwritetextfontUserStyle = pwritetext->font(e_font_sans_ui, 12_pt);
         
      }

      //return estatus;

   }


   void style::destroy()
   {

      m_controlstyle.clear();
      m_puserstyleComposite.release();
      m_pfactory.release();

      m_pwritetextfontUserStyle.release();
      m_pfontMenu.release();
      m_pfontButton.release();
      m_pfontList.release();
      m_pfontTree.release();
      m_pfontStill.release();
      m_pfontEdit.release();
      m_pfontCombo.release();
      m_pfontTab.release();

      m_ppenFocusRect.release();
      m_ppenFocusRect0.release();
      m_ppenFocusRect1.release();
      m_ppenFocusRect2.release();
      m_ppenFocusRect3.release();
      m_ppenFocusRect4.release();
      m_ppenFocusRect5.release();
      m_ppenFocusRect6.release();
      m_ppenFocusRect7.release();
      m_ppenFocusRect8.release();
      m_ppenFocusRect9.release();

      style_base::destroy();

   }


   void style::handle(::topic * ptopic, ::handler_context * phandlercontext)
   {

      if (ptopic->id() == id_user_style_change 
         || ptopic->id() == id_application_dark_mode_change
         || ptopic->id() == id_operating_system_user_theme_change
         || ptopic->id() == id_operating_system_user_color_change)
      {

         m_iUpdate++;

      }

      style_base::handle(ptopic, phandlercontext);

   }


   void style::increment_update_sequence()
   {

      m_iUpdate++;

   }


   void style::initialize_style()
   {

      //return ::success;

   }


   //::user::plain_edit_internal * style::get_plain_edit_internal(::draw2d::graphics_pointer & pdraw2dgraphics, ::user::plain_edit * pedit)
   //{

   //   if (!m_pplaineditinternal)
   //   {

   //      constructø(m_pplaineditinternal);

   //      m_pplaineditinternal->update(pdraw2dgraphics, )

   //   }


   //   return m_pplaineditinternal;

   //}


   ::color::color style::get_style_moveable_border_color(enum_style estyle)
   {

      switch (estyle)
      {
      case StyleLightBlue:
      case StyleTranslucidLightBlue:
         return argb(255, 116, 160, 220);
      case StyleTranslucidWarmGray:
         return argb(255, 190, 184, 177);
         break;
      case StyleDarkRed:
         //return argb(255, 34, 54, 75);
      //{
      //   ::i32 iR = 220;
      //   ::i32 iG = 40;
      //   ::i32 iB = 60;
      //   return argb(255, iR, iG, iB);
      //}
      {
         ::i32 iR = 165;
         ::i32 iG = 32;
         ::i32 iB = 32;
         return argb(255, iR, iG, iB);
      }
      break;
      case StyleDarkWarmBlue:
         return argb(255, 34, 54, 75);
         break;
      case StyleBlackBorder:
         return argb(255, 116, 160, 220);
      case StyleLightGreen:
      case StyleTranslucidLightGreen:
         return argb(255, 116, 220, 160);
      case StyleRedOrange:
         return argb(255, 255, 170, 136);
      case StyleBlueRedPurple:
         return argb(255, 200, 100, 220);
      case StyleEveningSun:
         return argb(255, 255, 210, 100);
      case StyleTranslucidWarmLiteGray:
         return argb(255, 239, 230, 219);
      default:
         return argb(255, 200, 100, 220);
      }

      // Light Green/Translucid Light Green
      return argb(255, 116, 220, 160);

   }


   bool style::_001DrawCheckBox(::draw2d::graphics_pointer & pdraw2dgraphics, ::user::check_box * pcheckbox)
   {

      return false;

   }


   bool style::_001OnDrawMainFrameBackground(::draw2d::graphics_pointer & pdraw2dgraphics, ::user::interaction * pframe)
   {

      return false;

   }


   bool style::draw_check(::user::interaction * pinteraction, ::enum_check echeck, const ::i32_rectangle & rectangle, ::draw2d::graphics_pointer & pdraw2dgraphics)
   {

      if (echeck == ::e_check_tristate || echeck == ::e_check_checked)
      {

         ::i32 w = rectangle.width();

         ::i32 h = rectangle.height();

         auto pdraw2dpen = createø < ::draw2d::pen > ();

         bool bHover = pdraw2dgraphics->m_pdrawcontext != nullptr && pdraw2dgraphics->m_pdrawcontext->is_control_hover();

         ::color::color color;

         auto estate = pinteraction->get_user_state();
            
         color = pinteraction->get_color(this, e_element_text, estate);

         //if (estate && ::user::e_state_disabled)
         //{

         //}
         //else
         //{

         //   if (is_dark_mode())
         //   {

         //      if (bHover)
         //      {

         //         color = echeck == ::e_check_checked ? argb(255, 150, 180, 240) : argb(255, 180, 220, 240);

         //      }
         //      else
         //      {

         //         color = echeck == ::e_check_checked ? argb(255, 255, 255, 255) : argb(255, 196, 196, 196);

         //      }
         //   }
         //   else
         //   {
         //      if (bHover)
         //      {

         //         color = echeck == ::e_check_checked ? argb(255, 50, 80, 160) : argb(255, 80, 120, 200);

         //      }
         //      else
         //      {

         //         color = echeck == ::e_check_checked ? argb(255, 0, 0, 0) : argb(255, 96, 96, 96);

         //      }

         //   }

         //}

         pdraw2dpen->create_solid(1 * (w + h) / 30, color);

         pdraw2dgraphics->set(pdraw2dpen);

         auto ppath1 = createø<::draw2d::path>();

         ppath1->set_current_point(2 * w / 15, 8 * h / 15);
         ppath1->add_line(6 * w / 15, 12 * h / 15);
         ppath1->add_line(13 * w / 15, 5 * h / 15);

         auto ppath2 = createø<::draw2d::path>();

         ppath2->set_current_point(2 * w / 15, 9 * h / 15);
         ppath2->add_line(6 * w / 15, 13 * h / 15);
         ppath2->add_line(13 * w / 15, 6 * h / 15);

         pdraw2dgraphics->draw(ppath1);

         pdraw2dgraphics->draw(ppath2);

      }

      return true;

   }


   bool style::draw_item(::draw2d::graphics_pointer & pdraw2dgraphics, ::user::interaction * pinteraction,  ::user::item & useritem, const ::user::e_state & estate)
   {
      
      auto pitem = useritem.m_pitem;
      
      if (pitem->m_item.m_eelement == ::e_element_close_icon)
      {
         
         ::user::draw_close_icon(pdraw2dgraphics, pinteraction, useritem, estate, m_pstockicon);
         
      }
      else if (pitem->m_item.m_eelement == ::e_element_switch_icon)
      {
         
         ::user::draw_switch_icon(pdraw2dgraphics, pinteraction, useritem, estate, m_pstockicon);
         
      }
      else if (pitem->m_item.m_eelement == ::e_element_maximize_icon)
      {
         
         ::user::draw_maximize_icon(pdraw2dgraphics, pinteraction, useritem, estate, m_pstockicon);
         
      }
      else if (pitem->m_item.m_eelement == ::e_element_minimize_icon)
      {
         
         ::user::draw_minimize_icon(pdraw2dgraphics, pinteraction, useritem, estate, m_pstockicon);
         
      }
      else if (pitem->m_item.m_eelement == ::e_element_close_button)
      {
         
         ::user::draw_close_button(pdraw2dgraphics, pinteraction, useritem, estate, m_pstockicon);
         
      }
      else if (pitem->m_item.m_eelement == ::e_element_maximize_button)
      {
         
         ::user::draw_maximize_button(pdraw2dgraphics, pinteraction, useritem, estate, m_pstockicon);
         
      }
      else if (pitem->m_item.m_eelement == ::e_element_minimize_button)
      {
         
         ::user::draw_minimize_button(pdraw2dgraphics, pinteraction, useritem, estate, m_pstockicon);
         
      }
      else if (pitem->m_item.m_eelement == ::e_element_switch_button)
      {
         
         ::user::draw_switch_button(pdraw2dgraphics, pinteraction, useritem, estate, m_pstockicon);
         
      }
      else
      {

         return false;

      }

      return true;
      
   }


   //bool style::on_ui_event(enum_happening ehappening, e_object eobject, ::user::interaction * pinteraction)
   //{

   //   return false;

   //}


   ::i32_rectangle style::simple_ui_focus_rect_extra_margin(::user::interaction * pinteraction)
   {

      return {6, 6, 6, 6};

   }


   bool style::simple_ui_draw_focus_rect(::user::interaction * pinteraction, ::draw2d::graphics_pointer & pdraw2dgraphics)
   {

      //return true;

      bool bError = pinteraction->m_ptooltip.is_set() && pinteraction->m_ptooltip->is_window_visible(e_layout_sketch);

      ::draw2d::save_context savecontext(pdraw2dgraphics);

      ::i32_rectangle rectangleX = pinteraction->::user::interaction::rectangle();

      //::f64 dRotate = pinteraction->get_rotate();

      //if (dRotate != 0.)
      //{

      //   ::geometry2d::matrix mRot;

      //   mRot.append(::geometry2d::matrix::rotation(dRotate));

      //   pdraw2dgraphics->prepend(mRot);

      //   ::geometry2d::matrix mTrans;

      //   auto offset = rectangleX.center();

      //   mTrans.append(::geometry2d::matrix::translation(offset.x, offset.y));

      //   pdraw2dgraphics->append(mTrans);

      //   rectangleX -= offset;

      //}

      pdraw2dgraphics->set_alpha_mode(::draw2d::e_alpha_mode_blend);

      ::i32 iStyle = 1;

      rectangleX.bottom--;

      rectangleX.right--;

      if (get_app() != nullptr && (pinteraction->hover_item().is_set() || pinteraction->should_show_keyboard_focus()))
      {

         auto pdraw2dbrush = createø < ::draw2d::brush >();

         //if (pinteraction->hover_item().is_set() && !pinteraction->has_text_input())
         //{

         //   pdraw2dbrush->create_solid(pinteraction->get_color(this, e_element_background, e_state_hover));

         //   pdraw2dgraphics->set(pdraw2dbrush);

         //   pdraw2dgraphics->fill_rectangle(rectangleX);

         //}

         if (iStyle == 1)
         {

            bool bHover = pinteraction->hover_item().is_set();

            //if (bHover)
            //{

            //   ::draw2d::pen_pointer& pdraw2dpen = m_ppenFocusRect0;

            //   if (!pdraw2dpen)
            //   {

            //      pdraw2dpen.create(this);

            //      pdraw2dpen->create_solid(1.0, pinteraction->get_color(this, e_element_border, e_state_hover));

            //   }

            //   pdraw2dgraphics->draw_rectangle(rectangleX, pdraw2dpen);

            //}
            //else
            //{

            //   ::draw2d::pen_pointer& pdraw2dpen = m_ppenFocusRect1;

            //   if (!pdraw2dpen)
            //   {

            //      pdraw2dpen.create(this);

            //      pdraw2dpen->create_solid(1.0, argb(190, 90, 90, 80));

            //   }

            //   pdraw2dgraphics->draw_rectangle(rectangleX, pdraw2dpen);

            //}

//#ifdef WINDOWS_DESKTOP
//
//            oswindow hwndFocus = ::get_keyboard_focus();
//
//            oswindow hwndThis = pinteraction->get_handle();
//
//#endif

            if (pinteraction->should_show_keyboard_focus())
            {

               auto rectangleFocusGlow = rectangleX;

               rectangleFocusGlow.inflate(1);

               {

                  ::draw2d::pen_pointer & pdraw2dpen = m_ppenFocusRect2;

                  if (!pdraw2dpen)
                  {

                     constructø(pdraw2dpen);

                     pdraw2dpen->create_solid(1.0, bError ? argb(195, 255, 130, 120) : bHover ? argb(220, 120, 190, 255) : argb(220, 150, 190, 235));

                  }

                  pdraw2dgraphics->draw_rectangle(rectangleFocusGlow, pdraw2dpen);

               }

               rectangleFocusGlow.left--;
               rectangleFocusGlow.right++;
               rectangleFocusGlow.top--;
               rectangleFocusGlow.bottom++;

               {

                  ::draw2d::pen_pointer & pdraw2dpen = m_ppenFocusRect3;

                  if (!pdraw2dpen)
                  {

                     constructø(pdraw2dpen);

                     pdraw2dpen->create_solid(1.0, bError ? argb(155, 255, 150, 140) : bHover ? argb(200, 140, 200, 255) : argb(200, 150, 210, 235));

                  }

                  pdraw2dgraphics->set(pdraw2dpen);

                  pdraw2dgraphics->draw_rectangle(rectangleFocusGlow, pdraw2dpen);

               }

               rectangleFocusGlow.left--;
               rectangleFocusGlow.right++;
               rectangleFocusGlow.top--;
               rectangleFocusGlow.bottom++;

               {

                  //::draw2d::path_pointer & pathRound = m_pathFocusRect1;
                  //
                  //if (!pathRound)
                  //{

                  //   pathRound.create();

                  //   ppathRound->begin_figure(true, ::draw2d::e_fill_mode_winding);

                  //   ppathRound->add_round_rect(rectangleFocusGlow, 1 * 2);

                  //   ppathRound->end_figure(true);

                  //}

                  ::draw2d::pen_pointer & pdraw2dpen = m_ppenFocusRect4;

                  if (!pdraw2dpen)
                  {

                     constructø(pdraw2dpen);

                     pdraw2dpen->create_solid(1.0, bError ? argb(135, 255, 170, 160) : bHover ? argb(160, 160, 210, 255) : argb(160, 180, 220, 255));

                  }

                  pdraw2dgraphics->set(pdraw2dpen);

                  pdraw2dgraphics->draw_rectangle(rectangleFocusGlow, pdraw2dpen);

               }

               rectangleFocusGlow.left--;
               rectangleFocusGlow.right++;
               rectangleFocusGlow.top--;
               rectangleFocusGlow.bottom++;

               {

                  //auto ppathRound = createø < ::draw2d::path >();

                  //ppathRound->begin_figure(true, ::draw2d::e_fill_mode_winding);

                  //ppathRound->add_round_rect(rectangleFocusGlow, 1 * 2);

                  //ppathRound->end_figure(true);

                  //::draw2d::pen_pointer pen(pdraw2dgraphics, 1.0, argb(60, 108, 149, 255));
                  auto pdraw2dpen = createø < ::draw2d::pen > ();

                  pdraw2dpen->create_solid(1.0, bError ? argb(105, 255, 190, 180) : bHover ? argb(120, 180, 220, 255) : argb(120, 200, 230, 235));

                  pdraw2dgraphics->set(pdraw2dpen);

                  pdraw2dgraphics->draw_rectangle(rectangleFocusGlow, pdraw2dpen);

               }


               rectangleFocusGlow.left--;
               rectangleFocusGlow.right++;
               rectangleFocusGlow.top--;
               rectangleFocusGlow.bottom++;

               {

                  //auto ppathRound = createø < ::draw2d::path >();

                  //ppathRound->begin_figure(true, ::draw2d::e_fill_mode_winding);

                  //ppathRound->add_round_rect(rectangleFocusGlow, 1 * 2);

                  //ppathRound->end_figure(true);

                  //::draw2d::pen_pointer pen(pdraw2dgraphics, 1.0, argb(48, 108, 149, 255));
                  auto pdraw2dpen = createø < ::draw2d::pen > ();

                  pdraw2dpen->create_solid(1.0, bError ? argb(75, 255, 210, 200) : bHover ? argb(80, 200, 230, 255) : argb(80, 220, 231, 235));

                  pdraw2dgraphics->set(pdraw2dpen);

                  pdraw2dgraphics->draw_rectangle(rectangleFocusGlow, pdraw2dpen);

               }



               rectangleFocusGlow.left--;
               rectangleFocusGlow.right++;
               rectangleFocusGlow.top--;
               rectangleFocusGlow.bottom++;

               {

                  //auto ppathRound = createø < ::draw2d::path >();

                  //ppathRound->begin_figure(true, ::draw2d::e_fill_mode_winding);

                  //ppathRound->add_round_rect(rectangleFocusGlow, 1 * 2);

                  //ppathRound->end_figure(true);

                  //::draw2d::pen_pointer pen(pdraw2dgraphics, 1.0, argb(36, 108, 149, 255));
                  auto pdraw2dpen = createø < ::draw2d::pen > ();

                  pdraw2dpen->create_solid(1.0, bError ? argb(45, 255, 230, 220) : bHover ? argb(40, 220, 240, 255) : argb(40, 230, 235, 240));

                  pdraw2dgraphics->set(pdraw2dpen);

                  pdraw2dgraphics->draw_rectangle(rectangleFocusGlow, pdraw2dpen);

               }




            }

         }
         else
         {

            auto pdraw2dpen = createø < ::draw2d::pen > ();

            pdraw2dpen->create_solid(3.0, argb(255, 90, 80, 255));

            pdraw2dgraphics->draw_rectangle(rectangleX, pdraw2dpen);

         }

      }

      auto pdraw2dpen = createø < ::draw2d::pen > ();

      auto color = pinteraction->get_color(this, e_element_border);

      pdraw2dpen->create_solid(1.0, color);

      pdraw2dgraphics->draw_rectangle(rectangleX, pdraw2dpen);

      return true;

   }


   bool style::simple_ui_draw_border(::user::interaction * pinteraction, ::draw2d::graphics_pointer & pdraw2dgraphics)
   {

      //return true;

      bool bError = pinteraction->m_ptooltip.is_set() && pinteraction->m_ptooltip->is_window_visible(e_layout_sketch);

      ::draw2d::save_context savecontext(pdraw2dgraphics);

      ::i32_rectangle rectangleX = pinteraction->::user::interaction::rectangle();

      ::f64 dRotate = pinteraction->get_rotate();

      if (dRotate != 0.)
      {

         ::geometry2d::matrix mRot;

         mRot.append(::geometry2d::matrix::rotation(dRotate));

         pdraw2dgraphics->prepend(mRot);

         ::geometry2d::matrix mTrans;

         auto offset = rectangleX.center();

         mTrans.append(::geometry2d::matrix::translation(offset.x, offset.y));

         pdraw2dgraphics->append(mTrans);

         rectangleX -= offset;

      }

      pdraw2dgraphics->set_alpha_mode(::draw2d::e_alpha_mode_blend);

      ::i32 iStyle = 1;

      //rectangleX.left--;

      //rectangleX.top--;

      if (get_app() != nullptr && (pinteraction->hover_item().is_set() || pinteraction->has_keyboard_focus()))
      {

         auto pdraw2dbrush = createø < ::draw2d::brush >();

         //if (pinteraction->hover_item().is_set() && !pinteraction->has_text_input())
         //{

         //   pdraw2dbrush->create_solid(pinteraction->get_color(this, e_element_background, e_state_hover));

         //   pdraw2dgraphics->set(pdraw2dbrush);

         //   pdraw2dgraphics->fill_rectangle(rectangleX);

         //}

         if (iStyle == 1)
         {

            bool bHover = pinteraction->hover_item().is_set();

            //if (bHover)
            //{

            //   ::draw2d::pen_pointer& pdraw2dpen = m_ppenFocusRect0;

            //   if (!pdraw2dpen)
            //   {

            //      pdraw2dpen.create(this);

            //      pdraw2dpen->create_solid(1.0, pinteraction->get_color(this, e_element_border, e_state_hover));

            //   }

            //   pdraw2dgraphics->draw_rectangle(rectangleX, pdraw2dpen);

            //}
            //else
            //{

            //   ::draw2d::pen_pointer& pdraw2dpen = m_ppenFocusRect1;

            //   if (!pdraw2dpen)
            //   {

            //      pdraw2dpen.create(this);

            //      pdraw2dpen->create_solid(1.0, argb(190, 90, 90, 80));

            //   }

            //   pdraw2dgraphics->draw_rectangle(rectangleX, pdraw2dpen);

            //}

//#ifdef WINDOWS_DESKTOP
//
//            oswindow hwndFocus = ::get_keyboard_focus();
//
//            oswindow hwndThis = pinteraction->get_handle();
//
//#endif

            if (pinteraction->has_keyboard_focus())
            {

               rectangleX.inflate(1);

               {

                  ::draw2d::pen_pointer & pdraw2dpen = m_ppenFocusRect2;

                  if (!pdraw2dpen)
                  {

                     constructø(pdraw2dpen);

                     pdraw2dpen->create_solid(1.0, bError ? argb(195, 255, 130, 120) : bHover ? argb(220, 120, 190, 255) : argb(220, 150, 190, 235));

                  }

                  pdraw2dgraphics->draw_rectangle(rectangleX, pdraw2dpen);

               }

               rectangleX.left--;
               rectangleX.right++;
               rectangleX.top--;
               rectangleX.bottom++;

               {

                  ::draw2d::pen_pointer & pdraw2dpen = m_ppenFocusRect3;

                  if (!pdraw2dpen)
                  {

                     constructø(pdraw2dpen);

                     pdraw2dpen->create_solid(1.0, bError ? argb(155, 255, 150, 140) : bHover ? argb(200, 140, 200, 255) : argb(200, 150, 210, 235));

                  }

                  pdraw2dgraphics->set(pdraw2dpen);

                  pdraw2dgraphics->draw_rectangle(rectangleX, pdraw2dpen);

               }

               rectangleX.left--;
               rectangleX.right++;
               rectangleX.top--;
               rectangleX.bottom++;

               {

                  //::draw2d::path_pointer & pathRound = m_pathFocusRect1;
                  //
                  //if (!pathRound)
                  //{

                  //   pathRound.create();

                  //   ppathRound->begin_figure(true, ::draw2d::e_fill_mode_winding);

                  //   ppathRound->add_round_rect(rectangleX, 1 * 2);

                  //   ppathRound->end_figure(true);

                  //}

                  ::draw2d::pen_pointer & pdraw2dpen = m_ppenFocusRect4;

                  if (!pdraw2dpen)
                  {

                     constructø(pdraw2dpen);

                     pdraw2dpen->create_solid(1.0, bError ? argb(135, 255, 170, 160) : bHover ? argb(160, 160, 210, 255) : argb(160, 180, 220, 255));

                  }

                  pdraw2dgraphics->set(pdraw2dpen);

                  pdraw2dgraphics->draw_rectangle(rectangleX, pdraw2dpen);

               }

               rectangleX.left--;
               rectangleX.right++;
               rectangleX.top--;
               rectangleX.bottom++;

               {

                  //auto ppathRound = createø < ::draw2d::path >();

                  //ppathRound->begin_figure(true, ::draw2d::e_fill_mode_winding);

                  //ppathRound->add_round_rect(rectangleX, 1 * 2);

                  //ppathRound->end_figure(true);

                  //::draw2d::pen_pointer pen(pdraw2dgraphics, 1.0, argb(60, 108, 149, 255));
                  auto pdraw2dpen = createø < ::draw2d::pen >();

                  pdraw2dpen->create_solid(1.0, bError ? argb(105, 255, 190, 180) : bHover ? argb(120, 180, 220, 255) : argb(120, 200, 230, 235));

                  pdraw2dgraphics->set(pdraw2dpen);

                  pdraw2dgraphics->draw_rectangle(rectangleX, pdraw2dpen);

               }


               rectangleX.left--;
               rectangleX.right++;
               rectangleX.top--;
               rectangleX.bottom++;

               {

                  //auto ppathRound = createø < ::draw2d::path >();

                  //ppathRound->begin_figure(true, ::draw2d::e_fill_mode_winding);

                  //ppathRound->add_round_rect(rectangleX, 1 * 2);

                  //ppathRound->end_figure(true);

                  //::draw2d::pen_pointer pen(pdraw2dgraphics, 1.0, argb(48, 108, 149, 255));
                  auto pdraw2dpen = createø < ::draw2d::pen >();

                  pdraw2dpen->create_solid(1.0, bError ? argb(75, 255, 210, 200) : bHover ? argb(80, 200, 230, 255) : argb(80, 220, 231, 235));

                  pdraw2dgraphics->set(pdraw2dpen);

                  pdraw2dgraphics->draw_rectangle(rectangleX, pdraw2dpen);

               }



               rectangleX.left--;
               rectangleX.right++;
               rectangleX.top--;
               rectangleX.bottom++;

               {

                  //auto ppathRound = createø < ::draw2d::path >();

                  //ppathRound->begin_figure(true, ::draw2d::e_fill_mode_winding);

                  //ppathRound->add_round_rect(rectangleX, 1 * 2);

                  //ppathRound->end_figure(true);

                  //::draw2d::pen_pointer pen(pdraw2dgraphics, 1.0, argb(36, 108, 149, 255));
                  auto pdraw2dpen = createø < ::draw2d::pen >();

                  pdraw2dpen->create_solid(1.0, bError ? argb(45, 255, 230, 220) : bHover ? argb(40, 220, 240, 255) : argb(40, 230, 235, 240));

                  pdraw2dgraphics->set(pdraw2dpen);

                  pdraw2dgraphics->draw_rectangle(rectangleX, pdraw2dpen);

               }




            }

         }
         else
         {

            auto pdraw2dpen = createø < ::draw2d::pen >();

            pdraw2dpen->create_solid(3.0, argb(255, 90, 80, 255));

            pdraw2dgraphics->draw_rectangle(rectangleX, pdraw2dpen);

         }

      }

      auto pdraw2dpen = createø < ::draw2d::pen >();

      pdraw2dpen->create_solid(1.0, pinteraction->get_color(this, e_element_border));

      pdraw2dgraphics->draw_rectangle(rectangleX, pdraw2dpen);

      return true;

   }


   //bool style::_001TabOnDrawSchema01(::draw2d::graphics_pointer & pdraw2dgraphics, tab * ptab)
   //{

   //   return false;

   //}


   //bool style::_001OnDrawMen::u32eraction(::draw2d::graphics_pointer & pdraw2dgraphics, menu_interaction * pinteraction)
   //{

   //   return false;

   //}


   //void style::_001OnTabPaneDrawTitle(::user::tab_pane & pane, ::user::tab * ptab, ::draw2d::graphics_pointer & pdraw2dgraphics, const ::i32_rectangle & rectangle, ::draw2d::brush_pointer & pbrushText)
   //{

   //   psession->_001OnDefaultTabPaneDrawTitle(pane, ptab, pdraw2dgraphics, rectangle, pbrushText);

   //}


   //bool style::_001OnTabLayout(::draw2d::graphics_pointer& pdraw2dgraphics, ::user::tab * ptab)
   //{

   //   return false;

   //}


   //   bool style::_001GetMainFrameTranslucency(::user::enum_translucency & etranslucency)
   //   {
   //
   //      return false;
   //
   //   }


   //   bool style::_001OnDrawMainFrameBackground(::draw2d::graphics_pointer & pdraw2dgraphics, ::user::frame_window * pframe)
   //   {
   //
   //      return false;
   //
   //   }


   //bool style::_001DrawCheckBox(::draw2d::graphics_pointer & pdraw2dgraphics, ::user::check_box * pcheckbox)
   //{

   //   return false;

   //}


   bool style::_001DrawToolbarItem(::draw2d::graphics_pointer & pdraw2dgraphics, ::collection::index iItem, ::user::toolbar * ptoolbar)
   {

      return false;

   }


   bool style::_001DrawSimpleScrollBar(::draw2d::graphics_pointer & pdraw2dgraphics, ::user::scroll_bar * pbar)
   {

      return false;

   }


   bool style::_001DrawScrollBar(::draw2d::graphics_pointer & pdraw2dgraphics, ::user::scroll_bar * pbar)
   {

      return false;

   }


   //::pointer<::user::menu_interaction>style::create_menu_button(::user::style_pointer & pstyle, ::menu::item * pitem)
   //{

   //   return psession->create_menu_button(pstyle, pitem);

   //}


   //bool style::prepare_menu(::draw2d::graphics_pointer& pdraw2dgraphics, ::menu::item * pitem)
   //{

   //   if (!prepare_menu_button(pdraw2dgraphics,pitem))
   //   {

   //      return false;

   //   }

   //   return true;

   //}


   //bool style::prepare_menu_button(::draw2d::graphics_pointer& pdraw2dgraphics, ::menu::item * pitem)
   //{

   //   pdraw2dgraphics->m_puserstyle = this;

   //   psession->prepare_menu_button(pdraw2dgraphics, pitem);

   //   return true;

   //}


   //bool style::create_color(e_color ecolor, ::color32_t color32)
   //{

   //   if (userstyle()->m_mapColor.is_null())
   //   {

   //      userstyle()->m_mapColor = allocateø color_map();

   //   }

   //   (*userstyle()->m_mapColor)[ecolor] = color32;

   //   return true;

   //}


  // ::write_text::font_pointer style::create_point_font(e_font efont, const ::scoped_string & scopedstrFamilyName, ::f64 dFontSize, ::i32 iFontWeight)
  // {

  //    if (userstyle()->m_mapFont.is_null())
  //    {

  //       userstyle()->m_mapFont = allocateø font_map();

  //    }

  //    auto & font = (*userstyle()->m_mapFont)[efont];

  ///*    if (font.is_null())
  //    {*/

  //    defer_constructø(font);

  //  //  }

  //    pwritetextfont->create_point_font(scopedstrFamilyName, dFontSize, iFontWeight);

  //    return font;

  // }


   //bool style::create_opaque_color(e_color ecolor, ::color32_t color32)
   //{

   //   if (!create_color(ecolor, opaque_color(color32)))
   //   {

   //      return false;

   //   }

   //   return true;

   //}


   //bool style::create_opaque_color(e_color eusercolor, ::e_color ecolor)
   //{

   //   if (!create_color(eusercolor, opaque_color(ecolor)))
   //   {

   //      return false;

   //   }

   //   return true;

   //}


   //bool style::create_session_default_opaque_color(e_color eusercolor, ::u64 u)
   //{

   //   if (!create_opaque_color(eusercolor, psession->get_default_color(u)))
   //   {

   //      return false;

   //   }

   //   return true;

   //}


   //bool style::create_session_default_color(e_color eusercolor, ::u8 bAlpha, ::u64 u)
   //{

   //   if (!create_color(eusercolor, color_with_u8_opacity(bAlpha, psession->get_default_color(u))))
   //   {

   //      return false;

   //   }

   //   return true;

   //}


   //bool style::create_translucency(const ::e_element & eelement, enum_translucency etranslucency)
   //{

   //   if (userstyle()->m_mapTranslucency.is_null())
   //   {

   //      userstyle()->m_mapTranslucency = allocateø translucency_map();

   //   }

   //   (*userstyle()->m_mapTranslucency)[eelement] = etranslucency;

   //   return true;

   //}


   //bool style::create_flag(enum_flag eflag, bool bFlag)
   //{

   //   if (userstyle()->m_mapFlag.is_null())
   //   {

   //      userstyle()->m_mapFlag = allocateø translucency_map();

   //   }

   //   (*userstyle()->m_mapFlag)[eflag] = bFlag;

   //   return true;

   //}


   //bool style::create_pixel_rect_coord(e_rect erect, ::f64 l, ::f64 t, ::f64 r, ::f64 b)
   //{

   //   return create_rect_coord(erect, l, t, r, b, ::draw2d::e_unit_pixel);

   //}


   //bool style::create_pixel_rect_dim(e_rect erect, ::f64 l, ::f64 t, ::f64 w, ::f64 h)
   //{

   //   return create_rect_dim(erect, l, t, w, h, ::draw2d::e_unit_pixel);

   //}


   //bool style::create_pixel_rect(e_rect erect, ::f64_rectangle r)
   //{

   //   return create_rect(erect, r, ::draw2d::e_unit_pixel);

   //}


   //bool style::create_point_rect_coord(e_rect erect, ::f64 l, ::f64 t, ::f64 r, ::f64 b)
   //{

   //   return create_rect_coord(erect, l, t, r, b, ::draw2d::e_unit_point);

   //}


   //bool style::create_point_rect_dim(e_rect erect, ::f64 l, ::f64 t, ::f64 w, ::f64 h)
   //{

   //   return create_rect_dim(erect, l, t, w, h, ::draw2d::e_unit_point);

   //}


   //bool style::create_point_rect(e_rect erect, ::f64_rectangle r)
   //{

   //   return create_rect(erect, r, ::draw2d::e_unit_point);

   //}


   //bool style::create_rect_coord(e_rect erect, ::f64 l, ::f64 t, ::f64 r, ::f64 b, ::draw2d::enum_unit eunit)
   //{

   //   if (userstyle()->m_mapRect.is_null())
   //   {

   //      userstyle()->m_mapRect = allocateø rect_map();

   //   }

   //   (*userstyle()->m_mapRect)[erect].set_rect_coord(l, t, r, b, eunit);

   //   return true;

   //}


   //bool style::create_rect_dim(e_rect erect, ::f64 l, ::f64 t, ::f64 w, ::f64 h, ::draw2d::enum_unit eunit)
   //{

   //   return create_rect_coord(erect, l, t, l + w, t + h, eunit);

   //}


   //bool style::create_rect(e_rect erect, ::f64_rectangle rectangle, ::draw2d::enum_unit eunit)
   //{

   //   return create_rect_coord(erect, rectangle.left, rectangle.top, rectangle.right, rectangle.bottom, eunit);

   //}


   //bool style::create_int(e_int eint, ::i32 i)
   //{

   //   if (userstyle()->m_mapInt.is_null())
   //   {

   //      userstyle()->m_mapInt = allocateø ::user::i32_map();

   //   }

   //   (*userstyle()->m_mapInt)[eint] = i;

   //   return true;

   //}


   //bool style::create_f64(e_f64 ef64, ::f64 d)
   //{

   //   if (userstyle()->m_mapDouble.is_null())
   //   {

   //      userstyle()->m_mapDouble = allocateø ::user::f64_map();

   //   }

   //   (*userstyle()->m_mapDouble)[ef64] = d;

   //   return true;

   //}

   enum_control_type style::get_control_type() const
   {

      return e_control_type_none;

   }


   ::color::color style::get_color(::user::interaction* pinteraction, const ::e_element & eelement, const ::user::e_state & estate)
   {

      if (::is_set(pinteraction))
      {
         
         string strType = ::platform::type(pinteraction).name();

         if (strType.contains("form"))
         {

            informationf("form");

         }

         auto econtroltype = pinteraction->get_control_type();

         if (econtroltype == ::user::e_control_type_list)
         {

            if (eelement == ::e_element_background)
            {

               if ((estate & (e_state_hover | e_state_selected)) == (e_state_hover | e_state_selected))
               {

                  auto color = argb(128, 50, 100, 180);

                  color.blend(argb(128, 120, 120, 120), 0.40);

                  return color;

               }
               else if (estate & e_state_selected)
               {

                  return argb(128, 50, 100, 180);

               }
               else if (estate & e_state_hover)
               {

                  return argb(128, 120, 120, 120);

               }
               else
               {

                  return ::color::transparent;

               }

            }

         }
         else if(econtroltype == ::user::e_control_type_button)
         {


            if (eelement == ::e_element_border)
            {

               if(estate & e_state_hover)
               {


                  ::color::color crText;

                  if (is_dark_mode())
                  {

                     crText = argb(255, 192, 192, 192);

                  }
                  else
                  {

                     crText = argb(255, 120, 120, 120);

                  }

                  return crText;

               }
               else
               {

                  ::color::color crText;

                  if (is_dark_mode())
                  {

                     crText = argb(255, 128, 128, 128);

                  }
                  else
                  {

                     crText = argb(255, 100, 100, 100);

                  }

                  return crText;

               }

            }
            else if (eelement == ::e_element_background)
            {

               if(estate & e_state_hover)
               {

                  ::color::color crText;

                  if (is_dark_mode())
                  {

                     crText = argb(255, 120, 120, 120);

                  }
                  else
                  {

                     crText = argb(255, 240, 240, 240);

                  }

                  return crText;

               }
               else
               {

                  ::color::color crText;

                  if (is_dark_mode())
                  {

                     crText = argb(255, 80, 80, 80);

                  }
                  else
                  {

                     crText = argb(255, 220, 220, 220);

                  }

                  return crText;

               }

            }

         }

      }

      if (eelement == ::e_element_background)
      {

         ::color::color crBk;

         if (is_dark_mode())
         {

            crBk = system()->background_color();

            //crBk = argb(255, 0x40, 0x40, 0x40);

         }
         else
         {

            crBk = system()->background_color();
            //crBk = argb(255, 255, 255, 255);

         }

         return crBk;

      }
      else if (eelement == ::e_element_scrollbar)
      {

         ::color::color crBk;

         if (is_dark_mode())
         {

            //crBk = node()->background_color();

            crBk = argb(255, 0x40, 0x40, 0x40);

         }
         else
         {

            //crBk = node()->background_color();
            crBk = argb(255, 255, 255, 255);

         }

         return crBk;

      }
      else if (eelement == ::e_element_scrollbar_strong)
      {

         ::color::color crBk;

         if (is_dark_mode())
         {

            //crBk = node()->background_color();

            crBk = argb(255, 0x80, 0x80, 0x80);

         }
         else
         {

            //crBk = node()->background_color();
            crBk = argb(255, 205, 205, 205);

         }

         return crBk;

      }
      else if (eelement == ::e_element_face)
      {

         ::color::color crBk;

         if (is_dark_mode())
         {

            crBk = argb(255, 127, 127, 127);

         }
         else
         {

            crBk = argb(255, 192, 192, 192);

         }

         return crBk;

      }
      else if (eelement == ::e_element_text)
      {

         ::color::color crText;

         if (is_dark_mode())
         {

            crText = argb(255, 255, 255, 255);

         }
         else
         {

            crText = argb(255, 49, 50, 42);

         }

         return crText;

      }
      else if (eelement == ::e_element_border)
      {

         ::color::color crText;

         if (is_dark_mode())
         {

            crText = argb(255, 255, 255, 255);

         }
         else
         {

            crText = argb(255, 49, 50, 42);

         }

         return crText;

      }

      return ::color::color();

   }


   bool style::get_int(::user::interaction * pinteraction, ::i32 & i, ::user::enum_int eint, const ::user::e_state & estate)
   {

      if(eint == e_int_scroll_bar_thickness)
      {

         i = 16;

         return true;

      }

      return false;

   }


   bool style::get_f64(::user::interaction* pinteraction, ::f64 & d, ::user::enum_f64 ef64, const ::user::e_state & estate)
   {

      return false;

   }


   ::write_text::font_pointer style::get_font(::user::interaction* pinteraction, const ::e_element & eelement, const ::user::e_state & estate)
   {

      if(eelement == e_element_tab)
      {

         if(m_pfontTab)
         {

            return m_pfontTab;

         }

      }

      auto pwritetextfont = pinteraction->get_font(this, eelement, estate);

      if(pwritetextfont)
      {

         return pwritetextfont;

      }

      if(m_pwritetextfontUserStyle)
      {

         return m_pwritetextfontUserStyle;

      }

      return {};

   }

   //void style::nextstyle(style_context * pcontext)
   //{

   //   if (::is_set(m_pgraphics) && ::is_set(m_pgraphics->m_puserinteraction))
   //   {

   //      m_pgraphics->m_puserinteraction->nextstyle(pcontext);

   //   }
   //   else
   //   {

   //      pcontext->pstyle.release();

   //   }

   //}


   //void style::defer_create_user_schema(::user::e_schema eschema)
   //{

   //   ::user::style * puserstyle = pstyle;

   //   if (puserstyle == nullptr)
   //   {

   //      puserstyle = this;

   //   }

   //   if (eschema == schema_default)
   //   {

   //      m_puserstyleSelect = puserstyle;

   //   }
   //   else
   //   {

   //      auto & spuserstyle = puserstyle->m_map[eschema];

   //      if (spuserstyle.is_null())
   //      {

   //         spuserstyle = allocateø style(this);

   //      }

   //      m_puserstyleSelect = spuserstyle;

   //   }

   //}


   //void style::select_user_schema()
   //{

   //   auto eschema = m_eschema;

   //   ::user::style * puserstyle = pstyle;

   //   if (puserstyle == nullptr)
   //   {

   //      puserstyle = this;

   //   }

   //   if (eschema == schema_default)
   //   {

   //      m_puserstyleSelect = puserstyle;

   //   }
   //   else
   //   {

   //      auto & spuserstyle = puserstyle->m_map[eschema];

   //      if (spuserstyle.is_set())
   //      {

   //         m_puserstyleSelect = spuserstyle;

   //      }
   //      else
   //      {

   //         m_puserstyleSelect = puserstyle;

   //      }

   //   }

   //}


   //void style::set_user_schema(::user::e_schema eschema)
   //{

   //   m_eschema = eschema;

   //}


   //style * style::style_get(::user::e_schema eschema)
   //{

   //   if (eschema == schema_default)
   //   {

   //      return this;

   //   }

   //   style_pointer pstyle;

   //   if (m_map.lookup(eschema, pstyle))
   //   {

   //      return pstyle;

   //   }

   //   return this;

   //}


   void style::select(::draw2d::graphics_pointer & pdraw2dgraphics)
   {

      m_pgraphics = pdraw2dgraphics;

   }


   ::draw2d::graphics * style::style_get_graphics()
   {

      return m_pgraphics;

   }


   style * style::userstyle()
   {

      return m_puserstyleComposite;

   }


   //style_context::style_context()
   //{


   //}


   //style_context::~style_context()
   //{


   //}


} // namespace user



