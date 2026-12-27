#include "platform.h"
#include <math.h>
#include "font_list.h"
#include "acme/constant/id.h"
#include "acme/exception/interface_only.h"
#include "acme/parallelization/fork.h"
#include "acme/parallelization/synchronous_lock.h"
#include "acme/handler/item.h"
#include "acme/platform/application.h"
#include "acme/platform/node.h"
#include "acme/user/user/content.h"
#include "apex/handler/signal.h"
#include "apex/platform/application.h"
#include "aura/graphics/draw2d/graphics.h"
#include "aura/graphics/draw2d/graphics_pointer.h"
#include "aura/graphics/draw2d/draw2d.h"
#include "aura/graphics/draw2d/graphics_lease.h"
#include "aura/graphics/write_text/fonts.h"
#include "aura/graphics/write_text/font_enumeration_item.h"
#include "aura/graphics/image/image.h"
#include "aura/graphics/image/drawing.h"
#include "aura/graphics/draw2d/lock.h"
#include "aura/user/user/interaction.h"
#include "aura/user/user/style.h"


#define BOX 0
#define BOX_SEL 1
#define BOX_HOVER 2

// Summaries per extent-loading job, not per font or per draw.
#ifndef FONT_LIST_LOAD_DIAGNOSTICS
#define FONT_LIST_LOAD_DIAGNOSTICS 1
#endif

//template < prototype_rectangle RECTANGLE >
//::platform::tracer & operator << (::platform::tracer&  tracer, const RECTANGLE& r)
//{
//
//   return tracer << r.left << ","<<r.top << ","<<r.right<< "," << r.bottom;
//
//}

namespace write_text
{


   struct font_enumeration_performance
   {

      ::u64 m_uFontsCreated = 0;
      ::u64 m_uFontCreateMicroseconds = 0;
      ::u64 m_uExtentQueries = 0;
      ::u64 m_uExtentMicroseconds = 0;

   };


   static thread_local font_enumeration_performance * t_pfontenumerationperformance = nullptr;


   class font_enumeration_performance_scope
   {
   public:


      font_enumeration_performance * m_pprevious;


      font_enumeration_performance_scope(font_enumeration_performance * pperformance) :
         m_pprevious(t_pfontenumerationperformance)
      {

         t_pfontenumerationperformance = pperformance;

      }


      ~font_enumeration_performance_scope()
      {

         t_pfontenumerationperformance = m_pprevious;

      }


   };


   static ::f64_size font_enumeration_get_text_extent(
      ::draw2d::graphics * pdraw2dgraphics,
      const ::scoped_string & scopedstr)
   {

      try
      {
         auto pperformance = t_pfontenumerationperformance;

         if (!pperformance)
         {

            return pdraw2dgraphics->get_text_extent(scopedstr);

         }

         auto timeStart = ::std::chrono::steady_clock::now();
         auto size = pdraw2dgraphics->get_text_extent(scopedstr);
         auto uMicroseconds = (::u64)::std::chrono::duration_cast<
            ::std::chrono::microseconds>(
               ::std::chrono::steady_clock::now() - timeStart).count();

         pperformance->m_uExtentQueries++;
         pperformance->m_uExtentMicroseconds += uMicroseconds;

         return size;

      }
      catch (const ::exception & exception)
      {

         error() << "[font.extent] failed family="
            << (pdraw2dgraphics->m_pwritetextfont
               ? pdraw2dgraphics->m_pwritetextfont->family_name() : ::string("<null>"))
            << " text=" << scopedstr << " message=" << exception.get_message();
         throw;

      }
      catch (...)
      {

         error() << "[font.extent] unknown failure while measuring text=" << scopedstr;
         throw;

      }

   }


   static ::i64 font_list_performance_steady_nanoseconds()
   {

      return ::std::chrono::duration_cast<::std::chrono::nanoseconds>(
         ::std::chrono::steady_clock::now().time_since_epoch()).count();

   }


   font_list_item::font_list_item()
   {

      m_item.m_eelement = e_element_item;

   }


   font_list_item::~font_list_item()
   {

   }


   font_list::font_list()
   {

      m_bUpdatingFontList = false;

      m_iSelUpdateId = -1;

      m_puserinteraction = nullptr;

      m_rectangleMargin = i32_rectangle(5, 5, 5, 5);

      //m_iSel = -1;

      //m_iHover = -1;

      defer_create_synchronization();

      m_uaForegroundColor[0][0] = argb(255, 80, 80, 80);
      m_uaForegroundColor[0][1] = argb(255, 45, 45, 45);
      m_uaForegroundColor[0][2] = argb(255, 255, 255, 255);

      m_uaBackgroundColor[0][0] = argb(0, 0, 0, 0);
      m_uaBackgroundColor[0][1] = argb(128, 128, 200, 152);
      m_uaBackgroundColor[0][2] = argb(128, 80, 80, 80);

      m_uaForegroundColor[1][0] = argb(255, 210, 210, 210);
      m_uaForegroundColor[1][1] = argb(128, 40, 40, 40);
      m_uaForegroundColor[1][2] = argb(128, 80, 80, 80);

      m_uaBackgroundColor[1][0] = argb(0, 0, 0, 0);
      m_uaBackgroundColor[1][1] = argb(127, 255, 255, 255);
      m_uaBackgroundColor[1][2] = argb(127, 230, 230, 230);

      m_efontlist = e_font_list_single_column;

   }


   font_list::~font_list()
   {


   }


   void font_list::reset_font_list_performance_diagnostics()
   {

      auto bEnabled = platform_application()
         && platform_application()->m_gpu.m_bPerformanceDiagnostics.load(
            ::std::memory_order_relaxed);
      auto iIntervalMilliseconds = platform_application()
         ? platform_application()->m_gpu.m_iPerformanceDiagnosticsIntervalMilliseconds.load(
            ::std::memory_order_relaxed)
         : 1'000;

      iIntervalMilliseconds = maximum(
         100,
         minimum(60'000, iIntervalMilliseconds));

      m_uPerformanceDrawPasses.store(0, ::std::memory_order_relaxed);
      m_uPerformanceItemsExamined.store(0, ::std::memory_order_relaxed);
      m_uPerformanceVisibleItems.store(0, ::std::memory_order_relaxed);
      m_uPerformancePreviewUpdates.store(0, ::std::memory_order_relaxed);
      m_uPerformanceCachedDraws.store(0, ::std::memory_order_relaxed);
      m_uPerformancePreviewUpdateMicroseconds.store(
         0,
         ::std::memory_order_relaxed);
      m_uPerformanceCachedDrawMicroseconds.store(
         0,
         ::std::memory_order_relaxed);
      m_iPerformanceNextReportNanoseconds.store(
         font_list_performance_steady_nanoseconds()
            + (::i64)iIntervalMilliseconds * 1'000'000,
         ::std::memory_order_relaxed);
      m_bPerformanceDiagnosticsEnabledLast.store(
         bEnabled,
         ::std::memory_order_relaxed);
      m_uPerformanceDiagnosticsGenerationLast.store(
         platform_application()
            ? platform_application()->m_gpu.m_uPerformanceDiagnosticsGeneration.load(
               ::std::memory_order_relaxed)
            : 0,
         ::std::memory_order_relaxed);

   }


   bool font_list::begin_font_list_performance_diagnostics()
   {

      if (!platform_application()
         || !platform_application()->m_gpu.m_bPerformanceDiagnostics.load(
            ::std::memory_order_relaxed))
      {

         return false;

      }

      auto uGeneration =
         platform_application()->m_gpu.m_uPerformanceDiagnosticsGeneration.load(
            ::std::memory_order_relaxed);

      if (uGeneration != m_uPerformanceDiagnosticsGenerationLast.load(
         ::std::memory_order_relaxed))
      {

         reset_font_list_performance_diagnostics();

      }

      m_uPerformanceDrawPasses.fetch_add(1, ::std::memory_order_relaxed);

      return true;

   }


   void font_list::record_font_item_examined()
   {

      m_uPerformanceItemsExamined.fetch_add(1, ::std::memory_order_relaxed);

   }


   void font_list::record_visible_font_item()
   {

      m_uPerformanceVisibleItems.fetch_add(1, ::std::memory_order_relaxed);

   }


   void font_list::record_font_preview_update(::u64 uMicroseconds)
   {

      m_uPerformancePreviewUpdates.fetch_add(1, ::std::memory_order_relaxed);
      m_uPerformancePreviewUpdateMicroseconds.fetch_add(
         uMicroseconds,
         ::std::memory_order_relaxed);

   }


   void font_list::record_cached_font_preview_draw(::u64 uMicroseconds)
   {

      m_uPerformanceCachedDraws.fetch_add(1, ::std::memory_order_relaxed);
      m_uPerformanceCachedDrawMicroseconds.fetch_add(
         uMicroseconds,
         ::std::memory_order_relaxed);

   }


   void font_list::report_font_list_performance_diagnostics_if_due()
   {

      if (!platform_application()
         || !platform_application()->m_gpu.m_bPerformanceDiagnostics.load(
            ::std::memory_order_relaxed))
      {

         return;

      }

      auto iNowNanoseconds = font_list_performance_steady_nanoseconds();
      auto iDeadlineNanoseconds = m_iPerformanceNextReportNanoseconds.load(
         ::std::memory_order_relaxed);

      if (iNowNanoseconds < iDeadlineNanoseconds)
      {

         return;

      }

      auto iIntervalMilliseconds = maximum(
         100,
         minimum(
            60'000,
            platform_application()->m_gpu.m_iPerformanceDiagnosticsIntervalMilliseconds.load(
               ::std::memory_order_relaxed)));
      auto iNextNanoseconds = iNowNanoseconds
         + (::i64)iIntervalMilliseconds * 1'000'000;

      if (!m_iPerformanceNextReportNanoseconds.compare_exchange_strong(
         iDeadlineNanoseconds,
         iNextNanoseconds,
         ::std::memory_order_relaxed))
      {

         return;

      }

      auto uDrawPasses = m_uPerformanceDrawPasses.exchange(
         0,
         ::std::memory_order_relaxed);
      auto uItemsExamined = m_uPerformanceItemsExamined.exchange(
         0,
         ::std::memory_order_relaxed);
      auto uVisibleItems = m_uPerformanceVisibleItems.exchange(
         0,
         ::std::memory_order_relaxed);
      auto uPreviewUpdates = m_uPerformancePreviewUpdates.exchange(
         0,
         ::std::memory_order_relaxed);
      auto uCachedDraws = m_uPerformanceCachedDraws.exchange(
         0,
         ::std::memory_order_relaxed);
      auto uPreviewUpdateMicroseconds =
         m_uPerformancePreviewUpdateMicroseconds.exchange(
            0,
            ::std::memory_order_relaxed);
      auto uCachedDrawMicroseconds =
         m_uPerformanceCachedDrawMicroseconds.exchange(
            0,
            ::std::memory_order_relaxed);

      information() << "[gpu.performance.font_list] draw_passes=" << uDrawPasses
         << " items_examined=" << uItemsExamined
         << " visible_items=" << uVisibleItems
         << " preview_updates=" << uPreviewUpdates
         << " cached_draws=" << uCachedDraws
         << " preview_update_us=" << uPreviewUpdateMicroseconds
         << " cached_draw_us=" << uCachedDrawMicroseconds;

   }


   bool font_list::set_sel_by_name(const ::scoped_string & scopedstr)
   {

      _synchronous_lock synchronouslock(this->synchronization(), DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);

      ::collection::index iSel = find_name(scopedstr);

      if (iSel >= 0)
      {

         m_puserinteraction->main_content().m_pitemCurrent = m_pfontlistdata->item_at(iSel);

      }
      else
      {

         m_puserinteraction->main_content().m_pitemCurrent.release();

      }

      m_strFontFamily = scopedstr;

      return ::is_item_set(m_puserinteraction->main_content().m_pitemCurrent);

   }


   void font_list::_001OnDrawWide(::draw2d::graphics_pointer & pdraw2dgraphics)
   {

      auto bPerformanceDiagnostics = begin_font_list_performance_diagnostics();

      //pdraw2dgraphics->reset_clip();

      ::f64_rectangle rectangleClipBox;
      
      pdraw2dgraphics->get_clip_box(rectangleClipBox);

      //return;

      //information() << "font_list::_001OnDrawWide 1";
      //information() << "font_list::_001OnDrawWide 2";
      //information() << "font_list::_001OnDrawWide 3";

      _synchronous_lock synchronouslock(this->synchronization(), DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);

      pdraw2dgraphics->set_alpha_mode(::draw2d::e_alpha_mode_blend);

      ::i32_rectangle rectangleWindow(m_puserinteraction->size());

      // Font item rectangles are in scrollable content coordinates. Build the
      // viewport from the local client size, then translate it exactly once.
      // interaction::rectangle() already contains accumulated scrolling, so
      // adding get_context_offset() to it shifts this visibility gate twice.
      rectangleWindow.offset(m_puserinteraction->get_context_offset());

      auto pfontlistdata = m_pfontlistdata;

      if (!pfontlistdata)
      {

         information() << "!pfontlistdata";

         m_puserinteraction->set_need_layout();

         m_puserinteraction->set_need_redraw();

         m_puserinteraction->post_redraw();

         if (bPerformanceDiagnostics)
         {

            report_font_list_performance_diagnostics_if_due();

         }

         return;

      }

      if (m_pfontenumeration)
      {

         if (m_pfontenumerationAddRedrawHandler != m_pfontenumeration)
         {

            m_pfontenumerationAddRedrawHandler = m_pfontenumeration;

            m_pfontenumerationAddRedrawHandler->signal(id_font_list_redraw)->add_handler(this);

         }

         _synchronous_lock synchronouslockEnumeration(m_pfontenumeration->synchronization(), DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);

         auto pstyle = m_puserinteraction->get_style();

         if (pstyle->is_dark_mode())
         {

            pdraw2dgraphics->set_solid_color(::color::white);

         }
         else
         {

            pdraw2dgraphics->set_solid_color(::color::black);
         }

         pdraw2dgraphics->set_solid_color(::color::white);

         if (m_pfontenumeration->m_pathaLoading.get_count())
         {

            ::f64_point point{10.0,10.0};

            for (::collection::index i = 0; i < m_pfontenumeration->m_pathaLoading.get_count(); i++)
            {

               pdraw2dgraphics->text_out(point, "Loading " + m_pfontenumeration->m_pathaLoading[i].title());

               point.y += (::i32)pdraw2dgraphics->m_pwritetextfont->text_metric(pdraw2dgraphics).get_line_height();

            }

            if (bPerformanceDiagnostics)
            {

               report_font_list_performance_diagnostics_if_due();

            }

            return;

         }

      }

      auto cListDataCount = pfontlistdata->item_count();

      for (::i32 i = 0; i < cListDataCount; i++)
      {

         if (bPerformanceDiagnostics)
         {

            record_font_item_examined();

         }

         ::pointer < font_list_item > pitem = pfontlistdata->item_at(i);

         if (!pitem)
         {

            information() << "!pitem (pfontlistdata->element_at(i))";

            continue;

         }

         text_box * pbox = &pitem->m_box[BOX];

         if (!pbox->is_layout_ok(this))
         {

            information() << "!pitem (pbox->is_layout_ok(this))";

            continue;

         }

         if (!pbox->m_rectangle.intersects(rectangleWindow))
         {

            if (pbox->m_rectangle.is_empty())
            {

               //information() << "!pitem (pbox->m_rectangle.intersects(rectangleX(EMPTY)))";

            }
            else if (rectangleWindow.area() < 10'000)
            {

               //information() << "!pitem (pbox->m_rectangle.intersects(rectangleX(<10'000)))";

            }


            continue;

         }

         if (bPerformanceDiagnostics)
         {

            record_visible_font_item();

         }

         auto bCachedPreview = pbox->is_drawing_ok(this);

         if (!bCachedPreview)
         {

            auto timePreviewUpdate = ::std::chrono::steady_clock::time_point{};

            if (bPerformanceDiagnostics)
            {

               timePreviewUpdate = ::std::chrono::steady_clock::now();

            }

            pbox->update(this, BOX, pitem->m_strSample);

            if (bPerformanceDiagnostics)
            {

               auto uMicroseconds = (::u64)::std::chrono::duration_cast<
                  ::std::chrono::microseconds>(
                     ::std::chrono::steady_clock::now() - timePreviewUpdate).count();
               record_font_preview_update(uMicroseconds);

            }

         }

         pdraw2dgraphics->set_alpha_mode(::draw2d::e_alpha_mode_blend);

         ::image::image_source imagesource(pbox->m_pimage);

         auto rectangle = pbox->m_rectangle;

         //information() << "rect:" << rectangle;

         ::image::image_drawing_options imagedrawingoptions(rectangle);

         ::image::image_drawing imagedrawing(imagedrawingoptions, imagesource);

         auto timeCachedDraw = ::std::chrono::steady_clock::time_point{};

         if (bPerformanceDiagnostics && bCachedPreview)
         {

            timeCachedDraw = ::std::chrono::steady_clock::now();

         }

         pdraw2dgraphics->draw(imagedrawing);

         if (bPerformanceDiagnostics && bCachedPreview)
         {

            auto uMicroseconds = (::u64)::std::chrono::duration_cast<
               ::std::chrono::microseconds>(
                  ::std::chrono::steady_clock::now() - timeCachedDraw).count();
            record_cached_font_preview_draw(uMicroseconds);

         }

      }

      if (::is_item_set(m_puserinteraction->main_content().m_pitemCurrent))
      {

         ::pointer < font_list_item > pitem = m_puserinteraction->main_content().m_pitemCurrent;

         if (pitem)
         {

            text_box* pbox = &pitem->m_box[BOX_SEL];

            if (!pbox->is_layout_ok(this))
            {

               update_extents(pfontlistdata, pitem, pdraw2dgraphics, BOX_SEL);

            }

            if (!pbox->is_drawing_ok(this))
            {

               pbox->update(this, BOX_SEL, pitem->m_strSample);

            }

            // Keep the regular preview underneath until the larger cache has
            // completed all of its glyph uploads.
            if (pbox->is_drawing_ok(this))
            {

               pdraw2dgraphics->set_alpha_mode(::draw2d::e_alpha_mode_blend);

               ::image::image_source imagesource(pbox->m_pimage);

               auto rectangle = pbox->m_rectangle;

               ::image::image_drawing_options imagedrawingoptions(rectangle);

               ::image::image_drawing imagedrawing(imagedrawingoptions, imagesource);

               pdraw2dgraphics->draw(imagedrawing);

            }

         }

      }

      if (::is_item_set(m_puserinteraction->m_pitemHover) &&
         m_puserinteraction->m_pitemHover != m_puserinteraction->main_content().m_pitemCurrent)
      {

         ::pointer < font_list_item > pitem = m_puserinteraction->m_pitemHover;

         if (pitem)
         {

            text_box* pbox = &pitem->m_box[BOX_HOVER];

            if (!pbox->is_layout_ok(this))
            {

               update_extents(pfontlistdata, pitem, pdraw2dgraphics, BOX_HOVER);

            }

            if (!pbox->is_drawing_ok(this))
            {

               pbox->update(this, BOX_HOVER, pitem->m_strSample);

            }

            if (pbox->is_drawing_ok(this))
            {

               pdraw2dgraphics->set_alpha_mode(::draw2d::e_alpha_mode_blend);

               ::image::image_source imagesource(pbox->m_pimage);

               ::f64_rectangle rectangle(pbox->m_rectangle);

               ::image::image_drawing_options imagedrawingoptions(rectangle);

               ::image::image_drawing imagedrawing(imagedrawingoptions, imagesource);

               pdraw2dgraphics->draw(imagedrawing);

            }

         }

      }

      if (bPerformanceDiagnostics)
      {

         report_font_list_performance_diagnostics_if_due();

      }

   }


   void font_list::_001OnDrawSingleColumn(::draw2d::graphics_pointer & pdraw2dgraphics, ::user::interaction * puserinteraction)
   {

      auto bPerformanceDiagnostics = begin_font_list_performance_diagnostics();

      _synchronous_lock synchronouslock(this->synchronization(), DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);

      pdraw2dgraphics->set_alpha_mode(::draw2d::e_alpha_mode_blend);

      auto pfontlistdata = m_pfontlistdata;

      i32_rectangle rectangleClient(puserinteraction->size());

      rectangleClient.offset(puserinteraction->get_context_offset());

      //auto pwindowing = m_puserinteraction->windowing();

      //auto pointcursor = m_puserinteraction->mouse_cursor_position();

      ///pointCursor += m_puserinteraction->get_context_offset();

      //bool bCheckHover = true;

      bool bIntersected = false;

      for (::i32 i = 0; i < pfontlistdata->item_count(); i++)
      {

         if (bPerformanceDiagnostics)
         {

            record_font_item_examined();

         }

         if (pfontlistdata->item_at(i) == nullptr)
         {

            continue;

         }

         ::i32 iBox;

         iBox = BOX;

         auto pfontlistdata = m_pfontlistdata;

         ::pointer < font_list_item > pfontlistitem = pfontlistdata->item_at(i);

         text_box * pbox = &pfontlistitem->m_box[iBox];

         i32_rectangle rectangle = pbox->m_rectangle;

         rectangle.right = rectangle.left + m_size.cx;

         if (!rectangleClient.intersects(rectangle))
         {

            if (bIntersected)
            {

               break;

            }

            continue;

         }

         auto bCachedPreview = pbox->is_drawing_ok(this);

         if (!bCachedPreview)
         {

            auto timePreviewUpdate = ::std::chrono::steady_clock::time_point{};

            if (bPerformanceDiagnostics)
            {

               timePreviewUpdate = ::std::chrono::steady_clock::now();

            }

            pbox->update(this, iBox, pfontlistitem->m_strSample);

            if (bPerformanceDiagnostics)
            {

               auto uMicroseconds = (::u64)::std::chrono::duration_cast<
                  ::std::chrono::microseconds>(
                     ::std::chrono::steady_clock::now() - timePreviewUpdate).count();
               record_font_preview_update(uMicroseconds);

            }

         }

         if (bPerformanceDiagnostics)
         {

            record_visible_font_item();

         }

         //if (bCheckHover && rectangle.contains_y(pointCursor.y))
         //{

         //   //m_puserinteraction->m_pitemHover = allocateø ::item({ ::e_element_item, i });

         //   m_puserinteraction->m_pitemHover = pfontlistitem;

         //   //m_iHover = i;

         //   bCheckHover = false;

         //}

         bIntersected = true;

         auto pitemCurrent = puserinteraction->main_content().m_pitemCurrent;

         if (pfontlistitem == pitemCurrent)
         {

            if (pfontlistitem == puserinteraction->m_pitemHover)
            {

               pdraw2dgraphics->fill_rectangle(rectangle, puserinteraction->get_color(pdraw2dgraphics->m_puserstyleGraphics, ::e_element_background, ::user::e_state_selected | ::user::e_state_hover));

            }
            else
            {

               pdraw2dgraphics->fill_rectangle(rectangle, puserinteraction->get_color(pdraw2dgraphics->m_puserstyleGraphics, ::e_element_background, ::user::e_state_selected));

            }

         }
         else if (pfontlistitem == puserinteraction->m_pitemHover)
         {

            auto color = puserinteraction->get_color(pdraw2dgraphics->m_puserstyleGraphics, ::e_element_background, ::user::e_state_hover);

            //auto u8Opacity = color.m_u8Opacity;

            pdraw2dgraphics->fill_rectangle(rectangle, color);

         }

         {

            pdraw2dgraphics->set_alpha_mode(::draw2d::e_alpha_mode_blend);

            ::image::image_source imagesource(pbox->m_pimage);

            ::f64_rectangle rectangle(pbox->m_rectangle);

            ::image::image_drawing_options imagedrawingoptions(rectangle);

            ::image::image_drawing imagedrawing(imagedrawingoptions, imagesource);

            auto timeCachedDraw = ::std::chrono::steady_clock::time_point{};

            if (bPerformanceDiagnostics && bCachedPreview)
            {

               timeCachedDraw = ::std::chrono::steady_clock::now();

            }

            pdraw2dgraphics->draw(imagedrawing);

            if (bPerformanceDiagnostics && bCachedPreview)
            {

               auto uMicroseconds = (::u64)::std::chrono::duration_cast<
                  ::std::chrono::microseconds>(
                     ::std::chrono::steady_clock::now() - timeCachedDraw).count();
               record_cached_font_preview_draw(uMicroseconds);

            }

         }

      }

      if (bPerformanceDiagnostics)
      {

         report_font_list_performance_diagnostics_if_due();

      }

   }


   void font_list::_001OnDraw(::draw2d::graphics_pointer & pdraw2dgraphics, ::user::interaction * puserinteraction)
   {

      _synchronous_lock synchronouslock(this->synchronization(), DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);

      if (m_efontlist == e_font_list_wide)
      {

         _001OnDrawWide(pdraw2dgraphics);

      }
      else
      {

         _001OnDrawSingleColumn(pdraw2dgraphics, puserinteraction);

      }

   }


   void font_list::update_extents(font_list_data * pfontlistdata, font_list_item * pitem, ::draw2d::graphics * pdraw2dgraphics, ::collection::index iBox)
   {

      text_box* pbox = &pitem->m_box[iBox];

      _synchronous_lock synchronouslock(this->synchronization(), DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);

      if (::is_null(pbox))
      {

         return;

      }

      if (!pbox->is_layout_ok(this))
      {

         synchronouslock.unlock();

         ::f64_size s;

         string strText = m_strTextLayout;

         string str = pitem->m_strName;

         constructø(pbox->m_pwritetextfont);

         if (str.case_insensitive_order("GOUDY STOUT") == 0)
         {

            informationf("test05");

         }

         auto pperformance = t_pfontenumerationperformance;
         auto timeFontCreateStart = pperformance
            ? ::std::chrono::steady_clock::now()
            : ::std::chrono::steady_clock::time_point{};

         pbox->m_pwritetextfont->create_font({ str, pitem->m_strBranch }, font_size(pfontlistdata->m_iaSize[iBox], e_unit_pixel));

         if (pperformance)
         {

            auto uMicroseconds = (::u64)::std::chrono::duration_cast<
               ::std::chrono::microseconds>(
                  ::std::chrono::steady_clock::now() - timeFontCreateStart).count();

            pperformance->m_uFontsCreated++;
            pperformance->m_uFontCreateMicroseconds += uMicroseconds;

         }

         pbox->m_pwritetextfont->m_pathFontFile = pitem->m_pathFontFile;

         //::draw2d::lock draw2dlock(this);

         if (!pdraw2dgraphics)
         {

            throw ::exception(error_wrong_state, "font extent measurement requires a graphics lease");

         }

         pdraw2dgraphics->set(pbox->m_pwritetextfont);

         pbox->m_pwritetextfont->m_echaracterseta = pitem->m_echaracterseta;

         if (iBox == 0)
         {

            strText = m_strTextLayout;

            if (strText.is_empty() ||
               (pbox->m_pwritetextfont->get_character_set(pdraw2dgraphics) != ::e_character_set_ansi
                  && pbox->m_pwritetextfont->get_character_set(pdraw2dgraphics) != ::e_character_set_default))
            {

               strText = node()->get_character_set_default_sample_text(pbox->m_pwritetextfont->m_echaracterset);

               if (strText.is_empty())
               {

                  strText = pitem->m_strName;

               }

            }

            if (strText.has_character())
            {

               s = font_enumeration_get_text_extent(pdraw2dgraphics, strText);

            }

            if (strText.has_character() && s.area() <= 0)
            {

               string strSample;

               ::i32 maxarea = 0;

               ::enum_character_set echarsetFound = pbox->m_pwritetextfont->get_character_set(pdraw2dgraphics);

               i32_size sSample;

               if (maxarea <= 0)
               {

                  strSample = m_strTextLayout;

                  if (strSample.has_character())
                  {

                     sSample = font_enumeration_get_text_extent(pdraw2dgraphics, strSample);

                     if (sSample.area() > maxarea)
                     {

                        maxarea = (::i32)(sSample.area());

                        strText = strSample;

                        s = sSample;

                     }

                  }

               }

               if (maxarea <= 0)
               {

                  strSample = pitem->m_strName;

                  if (strSample.has_character())
                  {

                     sSample = font_enumeration_get_text_extent(pdraw2dgraphics, strSample);

                     if (sSample.area() > maxarea)
                     {

                        maxarea = (::i32)(sSample.area());

                        strText = strSample;

                        s = sSample;

                     }

                  }

               }

               pbox->m_pwritetextfont->m_echaracterset = echarsetFound;

            }

            pitem->m_strSample = strText;

         }
         else
         {

            pbox->m_pwritetextfont->m_echaracterset = pitem->m_box[0].m_pwritetextfont->m_echaracterset;

            s = font_enumeration_get_text_extent(pdraw2dgraphics, pitem->m_strSample);

         }

         s.cx += m_rectangleMargin.left + m_rectangleMargin.right;

         s.cy += m_rectangleMargin.top + m_rectangleMargin.bottom;

         pbox->m_size = s;

         pbox->set_text_box_ok(false);

         pbox->set_text_box_init();

         m_size.cx = (::i32) maximum(m_size.cx, s.cx);

      }

   }


   void font_list::initialize(::particle * pparticle)
   {

      //auto estatus = 
      
      ::object::initialize(pparticle);

      //if (!estatus)
      //{

      //   return estatus;

      //}

      auto psystem = system();

      ::cast < ::manager > pmanager = psystem;

      if(pmanager)
      {

         auto psignal = pmanager->signal(id_operating_system_user_color_change);

         if(psignal)
         {

            psignal->add_handler(this);

         }

      }

      send_signal(id_operating_system_user_color_change);

      //return estatus;

   }


//   void font_list::on_subject(::topic * ptopic)
//   {
//
//      ::manager::on_subject(ptopic);
//
//   }


   void font_list::handle(::topic * ptopic, ::handler_context * phandlercontext)
   {

      ::enum_id eid = (::enum_id)ptopic->id().as_i64();

      if (eid == id_font_enumeration)
      {

         auto psystem = system();

         auto pdraw2d = psystem->draw2d();

         auto pwritetext = pdraw2d->write_text();

         pwritetext->handle_font_enumeration(ptopic);

      }
      else if (eid == id_font_extents)
      {

         update_extents();

      }
      else if (eid == id_font_list_layout)
      {

         layout();

      }
      else if (eid == id_font_list_total_size)
      {

         m_puserinteraction->set_need_layout();

         m_puserinteraction->set_need_redraw();

         m_puserinteraction->post_redraw();

      }
      else if (eid == id_font_list_redraw)
      {

         m_puserinteraction->set_need_redraw();

         m_puserinteraction->post_redraw();

      }
      else if (eid == id_operating_system_user_color_change)
      {

         auto psystem = system();

         m_bDarkMode = psystem->dark_mode();

      }
      else if (eid == id_application_dark_mode_change)
      {

         auto psystem = system();

         m_bDarkMode = psystem->dark_mode();

      }

   }

   
   void font_list::set_font_list_type(enum_font_list efontlist)
   {

      m_efontlist = efontlist;

      if (::is_set(m_puserinteraction))
      {

         m_puserinteraction->set_need_layout();

         m_puserinteraction->set_need_redraw();

         m_puserinteraction->post_redraw();

      }

   }


   enum_font_list font_list::get_font_list_type() const
   {

      return m_efontlist;

   }


   void font_list::update_extents()
   {

      ::i32_array_base iaSize;

      ::i32 iBaseSize;

      auto pfontlistdata = m_pfontlistdata;

      bool bSameSize = false;

      {

         auto psystem = system();

         auto pdraw2d = psystem->draw2d();

         auto pwritetext = pdraw2d->write_text();

         auto pfonts = pwritetext->fonts();

         auto pfontenumeration = pfonts->enumeration(m_strFontBranch);

         if (!pfontenumeration->m_happeningReady.wait(30_s))
         {

            return;

         }

         {

            _synchronous_lock synchronouslock(this->synchronization(), DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);

            m_pfontenumeration = pfontenumeration;

            m_pfontenumerationitema = pfontenumeration->m_pfontenumerationitema;

            if (!m_pfontenumerationitema)
            {

               return;

            }

         }

         if (m_efontlist != e_font_list_single_column && m_rectangleX.is_empty())
         {

            return;

         }

         //if (m_rectangleX.is_empty())
         //{

         //   return;

         //}

         if (m_efontlist == e_font_list_wide)
         {

            ::i32 iBaseHeight = maximum(250, m_rectangleX.height());

            iBaseHeight = iBaseHeight + 250;

            ::i32 iStep = 200;

            ::i32 iDiv = 10;

            iBaseSize = ((iBaseHeight / iStep) * iStep) / iDiv;

         }
         else
         {

            iBaseSize = 18;

         }

         if (pfontlistdata.is_set() &&
            pfontlistdata->m_iUpdateId == m_pfontenumeration->m_iUpdateId
            && (m_efontlist == e_font_list_single_column ||
               pfontlistdata->m_rectangleX == m_rectangleX))
         {

            auto pfontlist = this;

            pfontlist->send_signal(id_font_list_layout);

            return;

         }

         if (pfontlistdata.is_set() && iBaseSize == pfontlistdata->m_iBaseSize)
         {

            if (pfontlistdata->m_iUpdateId == m_pfontenumeration->m_iUpdateId)
            {

               auto pfontlist = this;

               pfontlist->send_signal(id_font_list_layout);

               return;

            }

            bSameSize = true;

         }

         if (m_efontlist == e_font_list_wide)
         {

            iaSize.add(iBaseSize * 16 / 40);

            iaSize.add(iBaseSize * 24 / 40);

            iaSize.add(iBaseSize * 32 / 40);

         }
         else
         {

            iaSize.add(18);

         }

         if (pfontlistdata.is_set() 
            && ::acme::array::is_equal(iaSize, pfontlistdata->m_iaSize)
            && pfontlistdata->m_iUpdateId == m_pfontenumeration->m_iUpdateId)
         {

            auto pfontlist = this;

            pfontlist->send_signal(id_font_list_layout);

            return;

         }
         else
         {

            bSameSize = false;

         }

      }

      if (pfontlistdata == nullptr)
      {

         pfontlistdata = create_newø < font_list_data >();

         pfontlistdata->m_iSerial = 0;

         m_pfontlistdata = pfontlistdata;

         auto countFont = m_pfontenumerationitema->get_count();

         defer_construct_newø(pfontlistdata->m_pitema);

         pfontlistdata->m_pitema->set_size(countFont);

      }
      else
      {

         // Remove absent/erased fonts

         ::pointer<font_list_item>pitem;

         {

            _synchronous_lock synchronouslock(this->synchronization(), DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);

            for (::collection::index iItem = 0; iItem < pfontlistdata->item_count(); )
            {

               ::pointer < font_list_item > pitem = pfontlistdata->item_at(iItem);

               if (pitem && pitem->m_strName.has_character() && !m_pfontenumeration->has_font_name(pitem->m_strName))
               {

                  pfontlistdata->m_pitema->erase_at(iItem);

               }
               else
               {

                  iItem++;

               }

            }

            // Make room for ___new fonts

            for (::collection::index iItem = 0; iItem < m_pfontenumerationitema->get_count(); iItem++)
            {

               ::pointer < font_list_item > pitem = pfontlistdata->item_at(iItem);

               if (pitem && pitem->m_strName.has_character() && pitem->m_strName != m_pfontenumerationitema->ptr_at(iItem)->m_strName)
               {

                  ::pointer<font_list_item>pitemNewEmpty;

                  pitemNewEmpty->m_item.m_iItem = iItem;

                  pfontlistdata->m_pitema->insert_at(iItem, pitemNewEmpty);

               }

            }

            ASSERT(pfontlistdata->item_count() == m_pfontenumerationitema->get_count());

            pfontlistdata->m_iSerial++;

         }

         pfontlistdata->m_rectangleX = m_rectangleX;

         pfontlistdata->m_iUpdateId = m_pfontenumeration->m_iUpdateId;

         pfontlistdata->m_iUpdatedCount = 0;

         pfontlistdata->m_bLayoutStillIntersect = true;

         m_iLayoutSerial = 0;

      }

      pfontlistdata->m_iBaseSize = iBaseSize;

      pfontlistdata->m_iaSize = iaSize;

      platform_application()->fork([this, pfontlistdata, bSameSize]()
      {

#if FONT_LIST_LOAD_DIAGNOSTICS
         {
            _synchronous_lock diagnosticlock(this->synchronization(), DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);
            information() << "[font.list.load] begin enumerated="
               << (m_pfontenumerationitema ? m_pfontenumerationitema->get_count() : 0)
               << " slots=" << pfontlistdata->item_count()
               << " serial=" << pfontlistdata->m_iSerial;
         }
#endif

         auto bPerformanceDiagnostics = platform_application()
            && platform_application()->m_gpu.m_bPerformanceDiagnostics.load(
               ::std::memory_order_relaxed);
         ::std::chrono::steady_clock::time_point timeTotalStart;
         ::std::chrono::steady_clock::time_point timeGraphicsAcquireStart;

         if (bPerformanceDiagnostics)
         {

            timeTotalStart = ::std::chrono::steady_clock::now();
            timeGraphicsAcquireStart = timeTotalStart;

         }

         auto psystem = system();
         auto pdraw2d = psystem->draw2d();
         auto pacmeuserinteractionAffinity = m_puserinteractionGraphicsContext
            ? (::acme::user::interaction *) m_puserinteractionGraphicsContext.m_p
            : (::acme::user::interaction *) m_puserinteraction.m_p;
         
         auto puserinteractionAffinity = pacmeuserinteractionAffinity->user_interaction();

         auto graphicslease = pdraw2d->acquire_memory_graphics(
            {256, 256},
            puserinteractionAffinity->draw2d_domain());

         auto pdraw2dgraphics = graphicslease.get();

         ::u64 uGraphicsAcquireMicroseconds = 0;

         if (bPerformanceDiagnostics)
         {

            uGraphicsAcquireMicroseconds = (::u64)::std::chrono::duration_cast<
               ::std::chrono::microseconds>(
                  ::std::chrono::steady_clock::now() - timeGraphicsAcquireStart).count();

         }

         font_enumeration_performance performance;
         font_enumeration_performance_scope performancescope(
            bPerformanceDiagnostics ? &performance : nullptr);
         bool bRestart;

         do
         {

            bRestart = false;
            ::collection::index iSerial = pfontlistdata->m_iSerial;

            for (::collection::index iItem = 0;
               iItem < pfontlistdata->item_count() && ::task_get_run();
               iItem++)
            {

               ::pointer<font_list_item> plistitem;
               ::pointer<font_enumeration_item> penumitem;

               {

                  _synchronous_lock synchronouslock(
                     this->synchronization(),
                     DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);

                  if (pfontlistdata->m_iSerial != iSerial)
                  {

                     bRestart = true;

                     break;

                  }

                  if (iItem >= m_pfontenumerationitema->get_count())
                  {

                     break;

                  }

                  plistitem = pfontlistdata->item_at(iItem);
                  penumitem = m_pfontenumerationitema->element_at(iItem);

               }

               bool bNew = false;

               if (!penumitem)
               {

                  continue;

               }

               if (!plistitem || plistitem->m_strFont.is_empty())
               {

                  bNew = true;

                  ::string strName = penumitem->m_strName;

                  auto strFileName = penumitem->m_mapFileName[0];

                  plistitem = allocateø font_list_item();
                  plistitem->m_item.m_iItem = iItem;
                  plistitem->m_strFont = strName;
                  plistitem->m_strName = strName;
                  plistitem->m_strBranch = penumitem->m_strBranch;
                  plistitem->m_pathFontFile = strFileName;
                  plistitem->m_echaracterseta = penumitem->m_echaracterseta;

               }

               if (bNew || !bSameSize)
               {

                  update_extents(pfontlistdata, plistitem, pdraw2dgraphics, 0);

               }

               {

                  _synchronous_lock synchronouslock(
                     this->synchronization(),
                     DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);

                  if (pfontlistdata->m_iSerial != iSerial)
                  {

                     bRestart = true;

                     break;

                  }

                  pfontlistdata->indexed_set_item_at(iItem, plistitem);

               }

            }

         } while (bRestart && ::task_get_run());

         auto iSerial = pfontlistdata->m_iSerial;

         for (::collection::index iItem = 0;
            iItem < pfontlistdata->item_count() && ::task_get_run();
            iItem++)
         {

            if (pfontlistdata->m_iSerial != iSerial)
            {

               break;

            }

            ::pointer<font_list_item> plistitem = pfontlistdata->item_at(iItem);

            if (!plistitem)
            {

               continue;

            }

            for (::collection::index iBox = 1;
               iBox < pfontlistdata->m_iaSize.get_count();
               iBox++)
            {

               if (pfontlistdata->m_iSerial != iSerial)
               {

                  break;

               }

               update_extents(pfontlistdata, plistitem, pdraw2dgraphics, iBox);

            }

         }

         graphicslease.close();

#if FONT_LIST_LOAD_DIAGNOSTICS
         {
            _synchronous_lock diagnosticlock(this->synchronization(), DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);
            ::collection::count populated = 0;
            ::collection::index firstMissing = -1;
            for (::collection::index i = 0; i < pfontlistdata->item_count(); ++i)
            {
               if (pfontlistdata->item_at(i))
                  ++populated;
               else if (firstMissing < 0)
                  firstMissing = i;
            }
            information() << "[font.list.load] measured slots=" << pfontlistdata->item_count()
               << " populated=" << populated << " first_missing=" << firstMissing
               << " task_run=" << ::task_get_run()
               << " serial=" << pfontlistdata->m_iSerial;
         }
#endif

         if (bPerformanceDiagnostics)
         {

            auto uTotalMicroseconds = (::u64)::std::chrono::duration_cast<
               ::std::chrono::microseconds>(
                  ::std::chrono::steady_clock::now() - timeTotalStart).count();

            information() << "[gpu.performance.font_enumeration] total_us="
               << uTotalMicroseconds
               << " graphics_acquire_us=" << uGraphicsAcquireMicroseconds
               << " fonts_created=" << performance.m_uFontsCreated
               << " font_create_us=" << performance.m_uFontCreateMicroseconds
               << " extent_queries=" << performance.m_uExtentQueries
               << " extent_us=" << performance.m_uExtentMicroseconds
               << " measurement_graphics=1 contexts_expected=1";

         }

         layout();

#if FONT_LIST_LOAD_DIAGNOSTICS
         {
            _synchronous_lock diagnosticlock(this->synchronization(), DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);
            information() << "[font.list.load] layout_finished total_width=" << m_size.cx
               << " total_height=" << m_size.cy
               << " viewport_width=" << m_rectangleX.width()
               << " viewport_height=" << m_rectangleX.height();
         }
#endif

      });

   }


   void font_list::layout()
   {

      _synchronous_lock synchronouslock(this->synchronization(), DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);

      ::i32_size sizeTotal;

      if (m_efontlist == e_font_list_wide)
      {

         sizeTotal = layout_wide();

      }
      else
      {

         sizeTotal = layout_single_column();

      }

      if (sizeTotal != m_size)
      {

         m_size = sizeTotal;

      }

      if (m_puserinteraction)
      {

         m_puserinteraction->set_need_layout();

         m_puserinteraction->set_need_redraw();

         m_puserinteraction->post_redraw();

      }
      else
      {

         send_signal(id_font_list_redraw);

      }

      information() << "font_list::layout() FINISHED 1";
      information() << "font_list::layout() FINISHED 2";
      information() << "font_list::layout() FINISHED 3";

   }


   ::i32_size font_list::layout_wide()
   {

      if (::is_null(m_puserinteraction))
      {

         return ::i32_size();

      }

      information() << "font_list::layout_wide";

      _synchronous_lock synchronouslock(this->synchronization(), DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);

      ::i32_size sizeTotal;

      bool bIntersected = false;

      m_bLayoutWideStillIntersect = true;

      string strText = m_strTextLayout;

      i32_size s;

      ::i32 iMargin = 40;

      ::i32 w = m_rectangleX.width() - iMargin * 2;

      ::i32 iPadding = 15;

      ::i32 x = iMargin;

      ::i32 y = iMargin + iPadding;

      ::i32 h = 0;

      ::i32 hExtra = 0;

      ::i32 nextx;

      sizeTotal.cx = m_rectangleX.width();

      i32_rectangle rectangleX = m_puserinteraction->raw_rectangle();

      //rectangleX += m_puserinteraction->get_context_offset();

      auto pfontlistdata = m_pfontlistdata;

      if (pfontlistdata.is_null())
      {

         return sizeTotal;

      }

      ::i32 iLineStart = 0;

      auto iFontCount = pfontlistdata->item_count();

      for (::i32 i = 0; i < iFontCount; i++)
      {

         ::pointer < font_list_item > pitem = pfontlistdata->item_at(i);

         if (pitem
            && !m_pfontenumeration->has_font_name(pitem->m_strFont)
            && !m_pfontenumeration->has_font_name(pitem->m_strName))
         {

            //pfontlistdata->erase_at(i);

            //iFontCount = pfontlistdata->get_count();

            //i--;

            continue;

         }

         if (pitem == nullptr)
         {

            sizeTotal.cy = y + hExtra;

            return sizeTotal;

         }

         i32_size & s = pitem->m_box[0].m_size;

         auto & rectangle = pitem->m_box[0].m_rectangle;

         x += iPadding;

         nextx = x + s.cx + iPadding;

         if (nextx > w )
         {

            ::i32 iDen = (i - iLineStart - 1);

            if (iDen >= 1)
            {

               ::i32 iInc = (w - x + iPadding * 4) / (i - iLineStart - 1);

               ::i32 iOffset = iInc;

               for (::i32 j = iLineStart + 1; j < i; j++)
               {

                  ::pointer < font_list_item > pitem2 = pfontlistdata->item_at(j);

                  auto & rect2 = pitem2->m_box[0].m_rectangle;

                  rect2.offset_x(iOffset);

                  iOffset += iInc;

               }

            }

            iLineStart = i;

            x = iMargin + iPadding;

            nextx = x + s.cx + iPadding;

            y += h + iPadding;

            h = 0;

            hExtra = 0;

         }

         //pdraw2dgraphics->text_out(x + m_rectangleMargin.left,y + m_rectangleMargin.top,strText);

         rectangle.left = x;

         rectangle.top = y;

         rectangle.right = rectangle.left + s.cx;

         rectangle.bottom = rectangle.top + s.cy;

         if (rectangle.intersects(rectangleX))
         {

            bIntersected = true;

         }
         else
         {

            if (bIntersected)
            {

               bIntersected = false;

               m_bLayoutWideStillIntersect = false;

            }

         }

         x = nextx;

         h = maximum(h, s.cy);

         hExtra = maximum(hExtra, s.cy);

      }

      for (::i32 i = 0; i < iFontCount; i++)
      {

         ::pointer < font_list_item > pitem = pfontlistdata->item_at(i);

         i32_size & s = pitem->m_box[0].m_size;

         auto & rectangle = pitem->m_box[0].m_rectangle;

         for (::collection::index j = 1; j < 3; j++)
         {

            auto & size2 = pitem->m_box[j].m_size;
            auto & rect2 = pitem->m_box[j].m_rectangle;

            ::i32 dw = (size2.cx - s.cx) / 2;
            ::i32 dh = (size2.cy - s.cy) / 2;

            ::i32 x = m_rectangleX.center_x() - rectangle.center_x();

            if (x > 0)
            {

               x = m_rectangleX.center_x() - rectangle.left;

            }
            else
            {

               x = m_rectangleX.center_x() - rectangle.right;

            }

            x = x * (m_rectangleX.width() + iPadding * 2) / w;

            if (x > 0)
            {
               rect2.left = m_rectangleX.center_x() - x;
               rect2.right = rect2.left + size2.cx;
            }
            else
            {
               rect2.right = m_rectangleX.center_x()- x;
               rect2.left = rect2.right - size2.cx;
            }
            rect2.top = rectangle.top - dh;
            rect2.bottom = rect2.top + size2.cy;

            hExtra = maximum(hExtra, size2.cy);

         }

      }

      sizeTotal.cy = y + hExtra + 5;

      return sizeTotal;

   }


   ::i32_size font_list::layout_single_column()
   {

      _synchronous_lock synchronouslock(this->synchronization(), DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);

      ::i32_size sizeTotal;

      string strText = m_strTextLayout;

      i32_size s;

      ::i32 h = 0;

      sizeTotal.cx = 0;

      ::i32 xSingleColumn = 0;
      ::i32 ySingleColumn = 0;

      auto pfontlistdata = m_pfontlistdata;

      for (::i32 i = 0; i < pfontlistdata->item_count(); i++)
      {

         ::pointer < font_list_item > pitem = pfontlistdata->item_at(i);

         if (pitem == nullptr)
         {

            sizeTotal.cy = ySingleColumn;

            return sizeTotal;

         }

         i32_size & s = pitem->m_box[0].m_size;

         auto & rectangle = pitem->m_box[0].m_rectangle;

         pitem->m_box[0].m_rectangle.left = xSingleColumn;
         pitem->m_box[0].m_rectangle.top = ySingleColumn;
         pitem->m_box[0].m_rectangle.right = xSingleColumn + s.cx;
         pitem->m_box[0].m_rectangle.bottom = ySingleColumn + s.cy;

         sizeTotal.cx = maximum(m_size.cx, pitem->m_box[0].m_rectangle.right + 4);

         ySingleColumn += s.cy;

         h = maximum(h, s.cy);

      }

      sizeTotal.cy = ySingleColumn;

      return sizeTotal;

   }


   ::item_pointer font_list::hit_test(const ::i32_point & point, ::user::e_zorder ezorder)
   {

      _synchronous_lock synchronouslock(this->synchronization(), DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);

      if (m_efontlist == e_font_list_wide)
      {

         return hit_test_wide(point);

      }
      else
      {

         return hit_test_single_column(point);

      }

   }


   ::item_pointer font_list::hit_test_wide(const ::i32_point & point)
   {

      _synchronous_lock synchronouslock(this->synchronization(), DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);

      auto pfontlistdata = m_pfontlistdata;

      if (!pfontlistdata)
      {

         auto pitemNone = allocateø ::item(::e_element_none);

         return pitemNone;

      }

      if (::is_item_set(m_puserinteraction->m_pitemHover))
      {

         ::pointer < font_list_item > pfontlistitemHover = m_puserinteraction->m_pitemHover;

         if (pfontlistitemHover && pfontlistitemHover->m_box[BOX_HOVER].m_rectangle.contains(point))
         {

            return m_puserinteraction->m_pitemHover;

         }

      }

      for (::collection::index iItem = 0; iItem < pfontlistdata->item_count(); iItem++)
      {

         if (pfontlistdata->item_at(iItem) == nullptr)
         {

            continue;

         }

         ::pointer < font_list_item > pfontlistitem = pfontlistdata->item_at(iItem);

         if (pfontlistitem->m_box[BOX].m_rectangle.contains(point))
         {

            //return allocateø ::item(::e_element_item, iItem);
            return pfontlistitem;

         }

      }

      //auto pitemNone = allocateø ::item(::e_element_none);

      //return pitemNone;

      return nullptr;

   }


   ::item_pointer font_list::hit_test_single_column(const ::i32_point & point)
   {

      _synchronous_lock synchronouslock(this->synchronization(), DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);

      auto pfontlistdata = m_pfontlistdata;

      if (!pfontlistdata)
      {

         auto pitemNone = allocateø ::item(::e_element_none);

         return pitemNone;

      }

      for (::collection::index iItem = 0; iItem < pfontlistdata->item_count(); iItem++)
      {

         ::pointer < font_list_item > pfontlistitem = pfontlistdata->item_at(iItem);

         if (!pfontlistitem)
         {

            continue;

         }

         i32_rectangle rectangle(pfontlistitem->m_box[BOX].m_rectangle);

         rectangle.right = rectangle.left + m_size.cx;

         if (rectangle.contains(point))
         {

            return pfontlistitem;

         }

      }

      //auto pitemNone = allocateø ::item(::e_element_none);

      // return pitemNone;

      return nullptr;

   }


   ::status < i32_rectangle >font_list::item_rectangle(::item * pitem)
   {

      ::i32_rectangle r;

      if (!get_box_rect(&r, ::item_index(pitem)))
      {

         return error_failed;

      }

      return r;

   }


   bool font_list::get_box_rect(::i32_rectangle * lprect, ::collection::index i)
   {

      _synchronous_lock synchronouslock(this->synchronization(), DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);

      if (m_efontlist == e_font_list_wide)
      {

         return get_box_rect_wide(lprect, i);

      }
      else
      {

         return get_box_rect_single_column(lprect, i);

      }

   }


   bool font_list::get_box_rect_wide(::i32_rectangle * lprect, ::collection::index i)
   {

      _synchronous_lock synchronouslock(this->synchronization(), DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);

      auto pfontlistdata = m_pfontlistdata;

      if (!pfontlistdata)
      {

         return false;

      }

      if (i < 0 || i >= pfontlistdata->item_count())
      {

         return false;

      }

      ::pointer < font_list_item > pfontlistitem = pfontlistdata->item_at(i);

      if (!pfontlistitem)
      {

         return false;

      }

      *lprect = pfontlistitem->m_box[BOX].m_rectangle;

      return true;

   }


   bool font_list::get_box_rect_single_column(::i32_rectangle * lprect, ::collection::index i)
   {

      _synchronous_lock synchronouslock(this->synchronization(), DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);

      auto pfontlistdata = m_pfontlistdata;

      if (!pfontlistdata)
      {

         return false;

      }

      if (i < 0 || i >= pfontlistdata->item_count())
      {

         return false;

      }

      ::pointer < font_list_item > pfontlistitem = pfontlistdata->item_at(i);

      if (!pfontlistitem)
      {

         return false;

      }

      *lprect = pfontlistitem->m_box[BOX].m_rectangle;

      lprect->right = lprect->left + m_size.cx;

      return true;

   }


   void font_list::set_client_rectangle(const ::i32_rectangle &rectangleParam)
   {

      ::i32_rectangle rectangle(rectangleParam);

      if (rectangle != m_rectangleX)
      {

         ::i32_size sizeOld(m_rectangleX.size());

         ::i32_size sizeNew(rectangle.size());

         m_rectangleX = rectangle;

         if (sizeOld != sizeNew)
         {

            fork([this]()
               {

                  update_extents();

               });

         }

      }

   }


   ::collection::index font_list::find_name(const ::scoped_string & scopedstr)
   {

      _synchronous_lock synchronouslock(this->synchronization(), DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);

      auto pfontlistdata = m_pfontlistdata;

      if (pfontlistdata.is_null())
      {

         return -1;

      }

      for (::collection::index i = 0; i < pfontlistdata->item_count(); i++)
      {

         ::pointer < font_list_item > pfontlistitem = pfontlistdata->item_at(i);

         if (!pfontlistitem)
         {

            continue;

         }

         if(pfontlistitem->m_strName.case_insensitive_order(scopedstr) == 0)
         {

            return i;

         }

      }

      return -1;


   }


   bool font_list::is_updating() const
   {

      if (!m_pfontenumeration)
      {

         return true;

      }

      if (m_pfontenumeration->m_bEnumeratingFonts)
      {

         return true;

      }

      return m_bUpdatingFontList;

   }


   void font_list::set_font_branch(const ::scoped_string & scopedstrFontBranch)
   {

      m_strFontBranch = scopedstrFontBranch;

      //on_update_font_branch();

   }


   void font_list::on_update_font_branch()
   {

      update_extents();

   }


} // namespace write_text



