#include "platform.h"
#include "move_manager.h"
#include "frame_window.h"
#include "frame.h"
#include "control_box.h"
#include "acme/constant/user_message.h"
#include "acme/prototype/geometry2d/_text_stream.h"
#include "apex/parallelization/thread.h"
#include "aura/user/user/interaction_thread.h"
#include "aura/windowing/window.h"
#include "aura/windowing/windowing.h"
#include "aura/message/user.h"


namespace experience
{

   
   move_manager::move_manager()
   {

      m_iConsiderMove = 0;
      m_bMoving = false;
      //SetSWPFlags(0);
      m_eborderMask = e_border_all;

   }


   move_manager::~move_manager()
   {

   }


   void move_manager::initialize_move_manager(::experience::frame_window* pframewindow)
   {

      //auto estatus =
      
      ::object::initialize(pframewindow);

      //if (!estatus)
      //{

      //   return estatus;

      //}

      m_pframewindow = pframewindow;

      //return estatus;

   }


   bool move_manager::on_message_left_button_down(::message::mouse * pmouse)
   {

      if (!m_pframewindow->is_moving_enabled())
      {

         return false;

      }

      auto pwindow = m_pframewindow->window();
      auto pcursor = m_pframewindow->windowing()->get_cursor(e_cursor_move);
      m_pframewindow->user_mouse_set_cursor(pmouse, pcursor);

      if (m_pframewindow->m_pframe)
      {

         m_pframewindow->m_pframe->m_bFrameCursor = true;

      }

      // Apply the cursor before a native window manager can take over the drag.
      pwindow->set_mouse_cursor(pcursor);

      if (pwindow->defer_perform_entire_reposition_process(pmouse))
      {

         pmouse->m_lresult = 1;

         pmouse->m_bRet = true;

         return true;

      }

      m_bMoving = true;

      m_pframewindow->set_mouse_capture();

      m_stateBefore = m_pframewindow->const_layout().design();

      auto pointCursor = pmouse->m_pointAbsolute;

      ::i32_rectangle rectangleWindow;

      m_pframewindow->window_rectangle(rectangleWindow);

      m_pointCursorOrigin = pointCursor;

      m_pointWindowOrigin = rectangleWindow.top_left();

      information() << "on_message_left_button_down m_pointWindowOrigin : " << m_pointWindowOrigin;

      m_pointMove = m_pointWindowOrigin;

      m_iConsiderMove = 0;

      m_pframewindow->window()->m_puserthread->m_emessageaGetLast.add(::user::e_message_mouse_move);

      auto & edisplaySketch = m_pframewindow->layout().m_statea[::user::e_layout_sketch].m_edisplay;

      if (edisplaySketch & e_display_docking_mask)
      {

         edisplaySketch -= e_display_docking_mask;

         if (edisplaySketch == e_display_none)
         {

            edisplaySketch = e_display_normal;

         }

      }

      m_pframewindow->on_start_layout_experience(e_layout_experience_moving);

      pmouse->m_bRet = true;

      return true;

   }


   bool move_manager::is_move_area(::message::mouse * pmouse)
   {

      if (!m_pframewindow->is_moving_enabled() || !m_pframewindow->m_pframe)
      {

         return false;

      }

      auto & frame = *m_pframewindow->m_pframe;

      if (frame.m_pcontrolbox && frame.m_pcontrolbox->is_ascendant_of(pmouse->m_puserinteractionHit, true))
      {

         return false;

      }

      auto rectangleFrame = frame.outer_frame();
      auto point = pmouse->m_pointAbsolute;

      if (m_pframewindow->windowing()->has_readily_gettable_absolute_coordinates())
      {

         m_pframewindow->client_to_screen()(rectangleFrame);

      }

      if (!rectangleFrame.contains(point))
      {

         return false;

      }

      auto rectangleInside = rectangleFrame;
      rectangleInside.deflate(frame.get_margin_rectangle());

      if (!rectangleInside.contains(point))
      {

         return true;

      }

      auto appearance = m_pframewindow->const_layout().lading().appearance();
      auto rectangleCaption = frame.m_rectangleCaption;
      rectangleCaption.offset(rectangleFrame.top_left());

      return !(appearance & ::e_appearance_transparent_frame) && rectangleCaption.contains(point);

   }


   bool move_manager::on_message_parent_mouse_move(::message::mouse * pmouse)
   {

      if (!m_pframewindow->is_moving_enabled())
      {

         return false;

      }

      ASSERT(pmouse->m_eusermessage == ::user::e_message_parent_mouse_move);

      if (!window_is_moving())
      {

         return on_message_mouse_move(pmouse);

      }

//      if(m_pframewindow->window()->defer_perform_reposition())
//      {
//
//         return true;
//
//      }
//
      pmouse->payload("flush_similar_messages") = true;

      auto pframewindow = m_pframewindow;

      auto pointMove = m_pointWindowOrigin + (pmouse->m_pointAbsolute - m_pointCursorOrigin);

      if (pframewindow->get_parent() != nullptr)
      {

         pframewindow->screen_to_client()(pointMove);

      }

      if (pframewindow->get_int("ysnap") > 1)
      {

         pointMove.y -= pointMove.y % pframewindow->get_int("ysnap");

      }

      m_pointMove = pointMove;

      m_iConsiderMove++;

      {

         //::user::lock_sketch_to_design lockSketchToDesign(pframewindow);

         //auto edisplay = pframewindow->const_layout().sketch().display();

//         if (::is_docking_appearance(edisplay))
//         {
//
//            //pframewindow->m_pframe->defer_frame_placement_snapping();
//
//         }
//         else
         {

            pframewindow->set_position(pointMove);

         }

         pframewindow->set_need_redraw();

      }

      pframewindow->post_redraw();

      auto pcursor = pframewindow->windowing()->get_cursor(e_cursor_move);
      pframewindow->user_mouse_set_cursor(pmouse, pcursor);
      pmouse->m_bRet = true;

      return true;

   }


   bool move_manager::on_message_mouse_move(::message::mouse * pmouse)
   {

      if (!is_move_area(pmouse))
      {

         return false;

      }

      auto pcursor = m_pframewindow->windowing()->get_cursor(e_cursor_move);
      m_pframewindow->user_mouse_set_cursor(pmouse, pcursor);

      return true;

   }


   bool move_manager::on_message_left_button_up(::message::mouse * pmouse)
   {

      if (!m_pframewindow->is_moving_enabled())
      {

         return false;

      }

      if (!window_is_moving())
      {

         return false;

      }

      //bool bApply = !is_docking_appearance(m_pframewindow->const_layout().sketch().display());

      window_stop_moving(pmouse);

      return true;

   }


   bool move_manager::window_stop_moving(::message::mouse * pmouse)
   {

      if (!m_bMoving)
      {

         return false;

      }

      m_bMoving = false;

      m_pframewindow->window()->m_puserthread->m_emessageaGetLast.erase(::user::e_message_mouse_move);

      m_pframewindow->defer_release_mouse_capture();

      if (!consider_move())
      {

         information() << "Repositioning isn't considered intentional (too few mouse moves). Restoring previous state";

         {

//            ::user::lock_sketch_to_design lockSketchToDesign(m_pframewindow);

            m_pframewindow->set_layout_state(m_stateBefore, ::user::e_layout_sketch);

         }

         m_pframewindow->set_need_redraw();

      }
//      else if (bApply)
//      {
//
//         auto rectangleRequest = m_pframewindow->screen_rectangle();
//
//         //index iMatchingMonitor = m_pframewindow->good_move(rectangleRequest, nullptr);
//
//         //index iMatchingMonitor =
//         m_pframewindow->good_move(&rectangleRequest);
//
//         //if (iMatchingMonitor >= 0)
//         //{
//
//         //   if (!pmouse)
//         //   {
//
//         //      pmouse->m_point = -m_pointWindowOrigin + rectangleRequest.top_left() + m_pointCursorOrigin;
//
//         //   }
//
//         //}
//
//      }

      m_pframewindow->on_end_layout_experience(e_layout_experience_moving);

      auto ecursor = pmouse && is_move_area(pmouse) ? e_cursor_move : e_cursor_arrow;
      auto pcursor = m_pframewindow->windowing()->get_cursor(ecursor);

      if (pmouse)
      {

         m_pframewindow->user_mouse_set_cursor(pmouse, pcursor);

      }

      if (!pmouse || pmouse->m_eusermessage == ::user::e_message_non_client_left_button_up)
      {

         m_pframewindow->window()->set_mouse_cursor(pcursor);

      }

      return true;

   }


   bool move_manager::set_frame_window(frame_window * pframewindow)
   {

      m_pframewindow = pframewindow;

      return true;

   }


   bool move_manager::window_is_moving()
   {

      return m_bMoving;

   }


   void move_manager::cancel_moving()
   {

      if (m_bMoving)
      {

         auto pcursor = m_pframewindow->windowing()->get_cursor(e_cursor_arrow);
         m_pframewindow->window()->set_mouse_cursor(pcursor);

      }

      m_bMoving = false;

      m_pframewindow->defer_release_mouse_capture();

   }


   bool move_manager::consider_move()
   {

      return m_iConsiderMove > 10;

   }


   e_border move_manager::GetBorderMask()
   {

      return m_eborderMask;

   }


   void move_manager::SetBorderMask(const e_border & emask)
   {

      m_eborderMask = emask;

   }


   bool move_manager::on_timer(::u32 uEvent)
   {

      return false;

   }


} // namespace experience



