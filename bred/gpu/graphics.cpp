// Created by camilo on 2025-05-31 15:32 <3ThomasBorregaardSørensen!!
#include "platform.h"
#include "binding.h"
#include "bitmap.h"
#include "command_buffer.h"
#include "draw2d.h"
#include "frame.h"
#include "graphics.h"
#include "brush_fill_geometry.h"
#include <limits>
#include "aura/graphics/draw2d/brush.h"
#include "aura/graphics/draw2d/path.h"
#include "acme/prototype/geometry2d/item.h"
#include "acme/prototype/geometry2d/_defer_item.h"
#include "aura/graphics/image/image_pixmap_lease.h"
#include "image.h"
#include "layer.h"
#include "pixmap.h"
#include "texture.h"
#include "texture_site.h"
#include "acme/platform/application.h"
#include "aura/user/user/interaction.h"
#include "aura/graphics/draw2d/_draw2d.h"
#include "aura/graphics/draw2d/domain.h"
#include "aura/graphics/draw2d/pen.h"
#include "aura/graphics/draw2d/window_attachment.h"
#include "aura/graphics/graphics/buffer_item.h"
#include "aura/graphics/graphics/context.h"
#include "aura/graphics/graphics/graphics.h"
#include "aura/graphics/image/drawing.h"
#include "aura/graphics/image/image.h"
#include "aura/windowing/window.h"
#include "bred/gpu/_model.h"
#include "bred/gpu/bred_approach.h"
#include "bred/gpu/context.h"
#include "bred/gpu/context_lock.h"
#include "bred/gpu/context_lease.h"
#include "bred/gpu/debug_scope.h"
#include "bred/gpu/device.h"
#include "bred/gpu/window_attachment.h"
#include "bred/gpu/model_buffer.h"
#include "bred/gpu/renderer.h"
//#include "bred/gpu/render_state.h"
#include "bred/gpu/render_target.h"
#include "bred/gpu/swap_chain.h"
#include "bred/gpu/types.h"


namespace gpu
{

   //
   //#define __TRANSFORM(p) \
   //   m_m1.transform(p); \
   //p.y = iContextHeight - p.y
   //
   //#define __USES_TRANSFORM(pcontext) \
   //auto iContextHeight = pcontext->height()
   //
   //
   //
   void thread_graphics(graphics * pdraw2dgraphics)
   {

      ::get_task()->payload("gpu::graphics") = pdraw2dgraphics;

   }



   graphics::graphics()
   {

      //m_pgpucontextlock = nullptr;

      m_ppoolgroupFrame = nullptr;

      m_iGpuContextFrameSerial = -1;

      m_bTargetRenderPassActive = false;

      //m_eoutputOnEndDraw = ::gpu::e_output_none;

   }


   graphics::~graphics()
   {

      auto pgpucontext = gpu_context();

      if (pgpucontext && pgpucontext->m_pgpucompositor == this)
      {

         pgpucontext->m_pgpucompositor = nullptr;

      }

      m_pgpucontextOwned.release();
      m_pgpucontextOwned.release();


   }


   void graphics::initialize(::particle * pparticle)
   {

      ::draw2d::graphics::initialize(pparticle);

   }


   void graphics::set_context_lease(::gpu::context_lease && contextlease)
   {

      auto pgpucontextOld = gpu_context();

      if (pgpucontextOld && pgpucontextOld->m_pgpucompositor == this)
      {

         pgpucontextOld->m_pgpucompositor = nullptr;

      }

      m_pgpucontextOwned.release();
      m_pgpucontextOwned = ::transfer(contextlease);
      set_gpu_context(m_pgpucontextOwned.get());

   }


   //::gpu::context_lease & graphics::context_lease()
   //{

   //   return m_pgpucontextOwned;

   //}


   //void graphics::on_start_layer_before_begin_render(
   //   ::gpu::layer * pgpulayer)
   //{

   //   ::gpu::compositor::on_start_layer_before_begin_render(pgpulayer);

   //   if (m_pimageTarget)
   //   {

   //      //pgpulayer->m_bIncludeInFrameComposition = false;

   //   }

   //}


   void graphics::on_begin_layer_scope()
   {

      m_pgpulayerBeforeLayerScope = ::gpu::current_layer();

      try
      {

         ::draw2d::graphics::on_begin_layer_scope();

      }
      catch (...)
      {

         ::gpu::set_current_layer(m_pgpulayerBeforeLayerScope);
         m_pgpulayerBeforeLayerScope.release();

         throw;

      }

   }


   void graphics::on_end_layer_scope()
   {

      auto pgpulayerPrevious = ::transfer(m_pgpulayerBeforeLayerScope);

      try
      {

         ::draw2d::graphics::on_end_layer_scope();

      }
      catch (...)
      {

         ::gpu::set_current_layer(pgpulayerPrevious);

         throw;

      }

      ::gpu::set_current_layer(pgpulayerPrevious);

   }


   bool graphics::_is_ok() const
   {

      auto pcontext = ((graphics *)this)->gpu_context();

      return ::is_set(this) & (::is_set(pcontext) || ::is_set(m_pgpucontextOwned));

   }


   void graphics::defer_on_new_frame()
   {

      auto pcontext = gpu_context();

      auto pgpudevice = pcontext->m_pgpudevice;

      auto pgpuwindowattachment = ::gpu::window_attachment::get(pcontext);

      auto iGpuDeviceFrameSerial = pgpuwindowattachment->m_iFrameSerial2;

      if (m_iGpuContextFrameSerial >= iGpuDeviceFrameSerial)
      {

         return;

      }

      m_iGpuContextFrameSerial = pgpuwindowattachment->m_iFrameSerial2;

      auto prenderer = pcontext->get_gpu_renderer();

      auto prendertarget = prenderer->render_target();
      (void) prendertarget;

      // auto pgpuwindowattachment = ::gpu::window_attachment::get(prendertarget);

      ::i32 iFrameIndex = pgpuwindowattachment->get_frame_index3();

      if (iFrameIndex < 0)
      {

         information("iFrameIndex gpu::graphics::on_new_frame");

      }

      auto ppoolgroupFrame = pgpuwindowattachment->frame_pool_group(iFrameIndex);

      m_ppoolgroupFrame = ppoolgroupFrame;

      for (auto & pool : m_mapModelBufferPool.payloads())
      {

         pool.m_ppoolgroup = m_ppoolgroupFrame;

      }

   }


   void graphics::begin_draw(bool bExternalRendering, ::user::interaction * puserinteraction, const ::i32_rectangle & rectangleFrame, ::image::image * pimageTarget)
   {

      //if (m_pgpucontextlock)
      //{

      //   throw ::exception(error_wrong_state);

      //}

      //if (!m_pgpucontextOwned)
      //{

      //   throw ::exception(error_wrong_state);

      //}

      if (::is_null(puserinteraction))
      {
         
         if(m_puserinteractionTopic)
         {
            
            puserinteraction = m_puserinteractionTopic->user_interaction();
            
         }

      }

      if (::is_set(pimageTarget))
      {

         m_pimageTarget = pimageTarget;

      }

      // rectangleFrame identifies the actual destination. In particular, an
      // image graphics lease uses a local offscreen rectangle even when it has
      // a window affinity for choosing the GPU device/context.
      if (bExternalRendering)
      {

         m_pointTarget = rectangleFrame.origin();

         m_sizeTarget = rectangleFrame.size();

      }
      else
      {

         m_pointTarget = puserinteraction->host_origin();

         m_sizeTarget = puserinteraction->size();

      }

      m_bTargetRectangleModified = true;

      // on_acquire_memory_graphics() updates the target metadata too, so comparing
      // only m_pointTarget cannot tell whether the native GDI+ transform is stale.
      // Apply it at the frame boundary before any primitive is issued.
      defer_on_target_rectangle_update();

      //m_pgpucontextlock = new ::gpu::context_lock(m_pgpucontextOwned);

      //::gpu::context_lock contextlock(m_pgpucontextOwned);

      //auto pcommandbuffer = m_pgpucontextOwned->m_pgpurenderer->getCurrentCommandBuffer2(::gpu::current_layer());

      //pcommandbuffer->set_viewport(rectangleFrame, m_pgpucontextOwned->m_sizeRaw);

      //pcommandbuffer->set_scissor(rectangleFrame, m_pgpucontextOwned->m_sizeRaw);

   }


   void graphics::end_draw()
   {

      //if (!m_pgpucontextlock)
      //{

      //   throw ::exception(error_wrong_state);

      //}

      //delete m_pgpucontextlock;

      //m_pgpucontextlock = nullptr;
   }


   void graphics::start_frame()
   {

      auto pcontext = gpu_context();
      ::gpu::window_attachment * pgpuwindowattachment = nullptr;

      if (pcontext)
      {

         pcontext->m_escene = ::gpu::e_scene_2d;

         pgpuwindowattachment = ::gpu::window_attachment::get(pcontext);

      }
      else
      {

         pgpuwindowattachment = ::gpu::window_attachment::get(m_puserinteractionTopic);

      }

      pgpuwindowattachment->start_frame();
      //pcontext->start_frame();
   }


   void graphics::end_frame() {
      auto pcontext = gpu_context();
      auto pgpuwindowattachment = pcontext
         ? ::gpu::window_attachment::get(pcontext)
         : ::gpu::window_attachment::get(m_puserinteractionTopic);

      if (pgpuwindowattachment)
      {

         pgpuwindowattachment->end_frame();

      }
   }


   //::draw2d::frame * graphics::draw2d_frame()
   //{

   //   return ::draw2d::graphics::draw2d_frame();

   //}  


   //void graphics::initialize_draw2d_frame(::user::interaction * puserinteractionTopic)
   //{

   //   if (m_pdraw2dframe)
   //   {

   //      return;

   //   }

   //   ::draw2d::graphics::initialize_draw2d_frame(puserinteractionTopic);

   //}



   ::gpu::context * graphics::gpu_context()
   {

      auto pgpucontext = ::gpu::compositor::gpu_context();

      if (::is_set(pgpucontext))
      {

         return pgpucontext;

      }

      pgpucontext = m_pgpucontextOwned;

      if (::is_set(pgpucontext))
      {

         return pgpucontext;

      }

      return nullptr;
   }


   ::gpu::texture * graphics::_gpu_target_texture()
   {

      return m_pgputexturesiteTarget->m_pgputextureSite;

   }


   //void graphics::on_begin_draw(::acme::windowing::window * pacmewindowingwindow, const ::f64_rectangle & rectangleFrame)
   //{

   //   ::f64_rectangle rectangleDraw(::f64_point(), rectangleFrame.size());

   //   ::draw2d::graphics::on_begin_draw(pacmewindowingwindow, rectangleDraw);

   //   auto pgpucontext = gpu_context();

   //   auto prenderer = pgpucontext->get_gpu_renderer();

   //   ::gpu::context_lock contextlock(pgpucontext);

   //   auto pcommandbuffer = prenderer->getCurrentCommandBuffer2(::gpu::current_layer());

   //   pcommandbuffer->set_viewport(rectangleDraw, pacmewindowingwindow->m_sizeRaw);

   //   pcommandbuffer->set_scissor(rectangleDraw, pacmewindowingwindow->m_sizeRaw);

   //   pgpucontext->m_size = rectangleDraw.size();

   //}


   //void graphics::on_end_draw(::acme::windowing::window * pacmewindowingwindow)
   //{

   //   ::draw2d::graphics::on_end_draw(pacmewindowingwindow);

   //   //auto pgpucontext = gpu_context();

   //   //if (pgpucontext)
   //   //{

   //   //   pgpucontext->draw2d_on_end_draw(this);

   //   //}

   //}

   bool graphics::is_memory_graphics_pool_compatible(
      ::draw2d::domain * pdraw2ddomain) const
   {

      if (!pdraw2ddomain
         || m_pimageTarget
         || m_pdraw2dbitmap)
      {

         return false;

      }

      auto pgpucontext = m_pgpucontextOwned;

      // Offscreen image graphics have no owning interaction. Their GPU
      // context is reusable within the same draw2d domain nonetheless.
      if (!pgpucontext || !pgpucontext->m_pgpudevice)
      {

         return false;

      }

      auto pdraw2ddomainContext =
         pgpucontext->m_pgpudevice->draw2d_domain();

      return pdraw2ddomain == pdraw2ddomainContext;

   }


   void graphics::on_acquire_memory_graphics(
      bool bExternalRendering,
      ::image::image * pimage,
      const ::i32_size & size,
      ::draw2d::domain * pdraw2ddomain)
   {

      m_bTargetRenderPassActive = false;

      payload("gpu_text_out_has_pending_resources") = false;

      if (::is_set(pimage))
      {

         pimage->update_bitmap_as_render_target(draw2d_domain(), this);

         auto pdraw2dbitmap = pimage->m_pdraw2dbitmap;

         if (!pdraw2dbitmap)
         {

            throw ::exception(error_wrong_state, "image bitmap is unavailable for graphics acquisition");

         }

         auto sizeRawBitmap = pimage->raw_size();

         if (pdraw2dbitmap->size() != sizeRawBitmap)
         {

            pdraw2dbitmap->set_size(sizeRawBitmap);

         }

         if (pimage->m_eacquire == ::draw2d::e_acquire_load)
         {

            if (pimage->m_bWasMappedAfterLastGraphicsAcquisition)
            {

               if (pimage->m_ppixmapOwned)
               {

                  pdraw2dbitmap->defer_write_pixels(*pimage->m_ppixmapOwned);

               }

               pimage->m_bWasMappedAfterLastGraphicsAcquisition = false;

            }

         }

         ::cast < ::gpu::bitmap > pgpubitmap = pdraw2dbitmap;

         if (!pgpubitmap || !pgpubitmap->gpu_texture(m_pgpucontextOwned))
         {

            auto pgputexture2 = pgpubitmap->gpu_texture(m_pgpucontextOwned);
            (void) pgputexture2;

            throw ::exception(error_wrong_state, "image bitmap has no GPU texture");

         }

         defer_construct_newø(m_pgputexturesiteTarget);

         m_pgputexturesiteTarget->m_pgputextureSite = pgpubitmap->gpu_texture(m_pgpucontextOwned);

         if (pimage->m_bImageGraphics)
         {

            m_pgpucontextOwned->m_pointInput.clear();

            m_pgpucontextOwned->m_pointOutput.clear();

            m_pgpucontextOwned->m_size = pimage->size();
         //defer_constructø(m_pgputexturesiteTarget);
         //m_pgputexturesiteTarget->m_pgputextureSite = pgpubitmap->gpu_texture();

         }

      }

      ::draw2d::graphics::on_acquire_memory_graphics(
         bExternalRendering,
         pimage,
         size,
         pdraw2ddomain);

      if (::is_set(pimage))
      {

         ::gpu::context_lock contextlock(gpu_context());

         set_target_image(pimage);

      }

   }


   void graphics::on_release_memory_graphics()
   {

      if (m_pgpucommandbufferGpuGraphics)
      {

         if (!m_pgraphicslease)
         {

            throw ::exception(error_wrong_state);

         }

         auto pgpucontext = gpu_context();

         if (pgpucontext)
         {

            pgpucontext->defer_unbind_shader(m_pgpucommandbufferGpuGraphics);

         }

         if (m_bTargetRenderPassActive)
         {

            m_pgpucommandbufferGpuGraphics->end_render();

            m_bTargetRenderPassActive = false;

         }

         // Finalize an offscreen render target for sampling while its own
         // no-layer command buffer is still recording and outside a render
         // pass. Delaying this transition until _draw_raw() would record an
         // image barrier inside the window render pass.
         if (m_pgputexturesiteTarget)
         {

            auto pgputextureTarget = m_pgputexturesiteTarget->gpu_texture();

            if (pgputextureTarget)
            {

               pgputextureTarget->set_state(
                  m_pgpucommandbufferGpuGraphics,
                  ::gpu::e_texture_state_shader_read);

            }

         }

         pgpucontext->_endSingleTimeCommands(m_pgpucommandbufferGpuGraphics);

         // No-layer image drawing does not enter renderer::start_layer(),
         // which normally returns completed frame models to their pools.
         // Recycle after the single-time submission has completed; otherwise
         // every refreshed text bitmap retains another set of glyph models.
         auto pgpuwindowattachment = ::gpu::window_attachment::get(pgpucontext);
         if (pgpuwindowattachment && pgpuwindowattachment->get_frame_index3() >= 0)
         {
            auto iFrameIndex = pgpuwindowattachment->get_frame_index3();
            auto ppoolgroup = pgpuwindowattachment->frame_pool_group(iFrameIndex);
            auto pparticlea = pgpucontext->get_gpu_renderer()->current_frame_particle_array();
            if (pparticlea && pparticlea->has_elements())
            {
               ppoolgroup->call_ongoing(e_call_off_to_pool);
               pparticlea->clear();
            }
         }

         m_pgpucommandbufferGpuGraphics = nullptr;

         m_pgraphicslease = nullptr;

      }

      m_bTargetRenderPassActive = false;

      if (m_pgputexturesiteTarget)
      {

         m_pgputexturesiteTarget.release();

      }

      ::draw2d::graphics::on_release_memory_graphics();

   }


   void graphics::set_gpu_shader(
      ::gpu::command_buffer * pgpucommandbuffer,
      ::gpu::shader * pgpushader)
   {

      if (!m_pgraphicsgraphics
         && m_pgraphicslease
         && m_pgputexturesiteTarget)
      {

         if (m_bTargetRenderPassActive)
         {

            gpu_context()->defer_bind2(
               pgpucommandbuffer,
               pgpushader,
               m_pgputexturesiteTarget);

         }
         else
         {

            pgpucommandbuffer->begin_render(pgpushader, m_pgputexturesiteTarget);

            auto sizeTarget = m_pgputexturesiteTarget->size();

            ::i32_rectangle rectangleTarget{::i32_point{}, sizeTarget};

            pgpucommandbuffer->set_viewport(
               rectangleTarget,
               m_pgputexturesiteTarget->raw_size());

            pgpucommandbuffer->set_scissor(
               rectangleTarget,
               m_pgputexturesiteTarget->raw_size());

            m_bTargetRenderPassActive = true;

         }

      }
      else
      {

         pgpucommandbuffer->set_shader(pgpushader);

      }

   }




   void graphics::on_set_target_rectangle(::image::image * pimage)
   {

      set_target_rectangle({ ::i32_point(), pimage->size() });

   }


   void graphics::start_layer(bool bFirstLayer, ::user::interaction * puserinteractionTopic)
   {

      m_bTargetRenderPassActive = false;

      // thread_select();

      // m_iLayer = 0;

      /// begin of a layout thing

      // Layer scopes call start_layer(false) without repeating the interaction.
      // Keep the affinity established when this graphics lease was acquired.
      if (::is_set(puserinteractionTopic))
      {
         
         m_puserinteractionTopic = puserinteractionTopic;

      }

      //auto pgpudevice =
        // m_papplication->get_gpu_approach()->get_gpu_device(m_puserinteractionTopic->acme_windowing_window());

      ::cast<::user::interaction> puserinteraction =
         m_puserinteractionTopic;

      if (!puserinteraction)
      {

         throw ::exception(
            error_wrong_state,
            "GPU graphics layer has no user-interaction affinity.");

      }

      auto pgpuwindowattachment = ::gpu::window_attachment::get(puserinteraction);

      if (!pgpuwindowattachment)
      {

         throw ::exception(
            error_wrong_state,
            "GPU graphics layer has no window attachment.");

      }

      auto pgpucontextWindow = pgpuwindowattachment->m_pgpucontextWindow;

      if (!pgpucontextWindow)
      {

         throw ::exception(
            error_wrong_state,
            "GPU graphics layer window attachment has no GPU context.");

      }

      // if (::is_null(pcontextMain) || !pcontextMain->m_bCreated)
      // {
      //
      //    return;
      //
      // }

      auto pwindow = puserinteraction->window();

      if (!pwindow)
      {

         throw ::exception(
            error_wrong_state,
            "GPU graphics layer affinity has no window.");

      }

      auto rectangleWindow = pwindow->get_window_rectangle();

      if (rectangleWindow.is_empty() && m_egraphics == e_graphics_layout)
      {

         // Popup menus measure their contents before assigning a window size.
         // Layout still needs a valid GPU target for its graphics lease.
         rectangleWindow = {rectangleWindow.origin(), ::i32_size(1, 1)};

      }

      pgpucontextWindow->set_output_placement(rectangleWindow);

      auto pcontext = gpu_context();

      pcontext->m_escene = ::gpu::e_scene_2d;

      pcontext->set_output_placement(rectangleWindow);

      if (bFirstLayer && m_pgraphicsbufferitem && !platform_application()->use_gpu_swap_chain())
      {

         // The software window buffer occupies a subrectangle of the raw bitmap.
         // Render and read back at that same origin so buffer validation remains stable.
         pcontext->m_sizeRaw = pwindow->m_sizeRaw;
         pcontext->set_input_placement({ m_pgraphicsbufferitem->m_bTightRawBuffer
            ? ::i32_point{} : m_pgraphicsbufferitem->m_pointBufferItem,
            m_pgraphicsbufferitem->m_sizeBufferItem });

      }

#if defined(GPU_DEBUG_FRAME_TRACE)
      auto rectangleThisContextOutput = pcontext->output_placement();
      information("rectangleThisContextOutput {}", rectangleThisContextOutput);
#endif

      //auto rectangleClient = rectangleWindow;

      //rectangleClient.offset(-rectangleClient.top_left());

      //pcontext->set_placement(rectangleClient);

      /// end of a layout thing

      //auto pcontext = gpu_context();

      //auto pgpudevice = pcontext->m_pgpudevice;

      auto prenderer = pcontext->get_gpu_renderer();

      auto prendertarget = prenderer->render_target();
      (void) prendertarget;

      //auto pdraw2dgraphics = pgraphicscontext->draw2d_graphics();

      if (m_egraphics == e_graphics_draw)
      {

         auto bUseSwapChain = platform_application()->use_gpu_swap_chain();
         (void) bUseSwapChain;

         auto etypeGpuContext = pcontext->m_etype;
         (void) etypeGpuContext;

         //if (bFirstLayer)
         //{

         //   m_pgpucontextOwned->m_pgpudevice->start_frame();

         //}

         //// if (!bUseSwapChain || etypeGpuContext != ::gpu::context::e_type_window)
         //{
         //   // if (prenderer->m_prenderstate->m_estate != e_state_initial)
         //   {

               // prenderer->frame_prefix();

               defer_on_new_frame();

         //   }

         //}

         // ::i32 iFrameIndex = pcontext->m_pgpurenderer->m_pgpurendertarget->get_frame_index();

         // m_poolmodelbufferRectangle.m_ppoolgroup = pgpudevice->frame_pool_group(iFrameIndex);
         // m_poolmodelbufferCharacter.m_ppoolgroup = pgpudevice->frame_pool_group(iFrameIndex);
         // m_poolmodelbufferLine.m_ppoolgroup = pgpudevice->frame_pool_group(iFrameIndex);

      }

      auto iGpuContext1 = pcontext->m_iGpuContext;
      (void) iGpuContext1;

      auto iGpuContext2 = prenderer->m_pgpucontext->m_iGpuContext;
      (void) iGpuContext2;

      ::i32_rectangle rectangle;

      if (!m_puserinteractionTopic && platform_application()->use_gpu_swap_chain())
      {

         auto pacmeuserinteractionMain = platform_application()->main_acme_user_interaction();

         m_puserinteractionTopic = dynamic_cast<::user::interaction *>(pacmeuserinteractionMain);

      }

      ::cast < ::user::interaction > puserinteractionAffinity = m_puserinteractionTopic;

      ::i32_rectangle rScreen;

      if (puserinteractionAffinity && !puserinteractionAffinity->host_rectangle().size().is_empty())
      {

         rectangle = puserinteractionAffinity->host_rectangle();


      }
      else
      {

         rectangle = {0, 0, 1920, 1080};

      }


      // auto pcontext = gpu_context();

      //pcontext->on_begin_draw_attach(this);

      pcontext->start_layer(bFirstLayer, m_estartlayer, puserinteraction);

      if (bFirstLayer && platform_application()->use_gpu_swap_chain())
      {

         // Pure draw2d windows do not load a 3D engine to attach the compositor
         // target. Present the render target that receives this window's layers.
         pgpuwindowattachment->set_render_target(prenderer->render_target());

      }


      auto pgputexturesite = pcontext->m_pgpurenderer->m_pgpurendertarget2->current_texture(::gpu::current_layer(), true);

      m_pgputexturesiteTarget = pgputexturesite;

      if (bFirstLayer && m_pgraphicsbufferitem
         && !platform_application()->use_gpu_swap_chain())
      {

         // Software window presentation must read the layer that receives UI
         // drawing, rather than the separate blank bitmap allocated at resize.
         auto pimageBuffer = m_pgraphicsbufferitem->m_pimageBufferItem;
         pimageBuffer->update_as_backed_by_gpu_texture(
            pgputexturesite->size(), pgputexturesite->gpu_texture(), this);
         // The backed image maps source pixels from the layer input origin.
         // The output origin is the window's screen position and is only for
         // compositing; using it as the image origin offsets CPU readback.
         pimageBuffer->m_point = pgputexturesite->m_pointInput;
         pimageBuffer->m_size = pgputexturesite->size();
         pimageBuffer->m_sizeRaw = pgputexturesite->raw_size();
         pimageBuffer->m_iScan = pimageBuffer->m_sizeRaw.cx * (::i32)sizeof(::image32_t);
         pimageBuffer->m_bGraphicsWasAcquiredAfterLastMap = true;
         pimageBuffer->m_bWasMappedAfterLastGraphicsAcquisition = false;

      }

      auto sizeRaw = pcontext->raw_size();
      (void) sizeRaw;

      auto pointTarget = pcontext->m_pointInput;

      auto sizeTarget = pcontext->size();

      ::image::image_pointer pimageTarget = pgputexturesite->m_pgputextureSite->get_image(this);

      pimageTarget->m_eacquire = ::draw2d::e_acquire_dont_load;

      //auto pcommandbuffer = ::gpu::current_layer()->getCurrentCommandBuffer4();

      //::gpu::context_lock contextlock(pcontext);

      //pcommandbuffer->set_viewport({ pointTarget, sizeTarget }, sizeRaw);

      //pcommandbuffer->set_scissor({ pointTarget, sizeTarget }, sizeRaw);

         //if (puserinteractionContext)
      //{
      //   puserinteractionContext->client_to_screen()(rScreen);
      //   pcontext->m_pointOutput = rScreen.origin();
      //   pgputexturesite->m_pointOutput = rScreen.origin();
      //}

      //if (m_pgraphicsbufferitem->m_pimageBufferItem->m_sizeRaw != sizeRaw)
      //{

      //   ::cast <::gpu::image> pgpuimage = m_pgraphicsbufferitem->m_pimageBufferItem;

      //   pgpuimage->create_gpu_texture_image(pgputexturesite->gpu_texture(), this);

      //}

      //m_pimage = m_pgraphicsbufferitem->m_pimageBufferItem;

      //::gpu::context_lock lock(pcontext);

      // Place window-local drawing in the same raw-bitmap region used by readback.
      m_pointTarget = bFirstLayer && m_pgraphicsbufferitem
         ? pointTarget : puserinteraction->host_origin();
      m_sizeTarget = sizeTarget;
      m_bTargetRectangleModified = true;
      defer_on_target_rectangle_update();


      ::i32_rectangle rectangleFrame(
         puserinteraction->host_origin(),
         pcontext->size());


      //m_pointTarget.clear();

      //update_matrix();



      //set_target_image(m_pgraphicsbufferitem->m_pimageBufferItem);


      //::f64_point pointTarget;
      //::f64_size sizeTarget;

      //if (m_pgraphicsbufferitem)
      //{

      //   pointTarget = m_pgraphicsbufferitem->m_pointBufferItem;
      //   sizeTarget = m_pgraphicsbufferitem->m_sizeBufferItem;

      //}
      //else
      //{

      //   auto pacmeuserinteractionAffinity = m_puserinteractionTopic;

      //   auto pacmewindowingwindow = pacmeuserinteractionAffinity->acme_windowing_window();

      //   pointTarget = pacmewindowingwindow->m_pointWindowBuffer;
      //   sizeTarget = pacmewindowingwindow->m_sizeWindowBuffer;

      //}

      //m_pointTarget = pointTarget;
      //m_sizeTarget = sizeTarget;
      //m_bTargetRectangleModified = true;

      //// on_acquire_memory_graphics() updates the target metadata too, so comparing
      //// only m_pointTarget cannot tell whether the native GDI+ transform is stale.
      //// Apply it at the frame boundary before any primitive is issued.
      //defer_on_target_rectangle_update();

      if (!m_bBeginDraw && !bFirstLayer)
      {

         //m_bBeginDraw = true;

         //m_pd2d1devicecontext->BeginDraw();

         begin_draw(false, puserinteraction, rectangleFrame, pimageTarget);

      }


   }


   void graphics::_draw_raw(const ::image::image_drawing & imagedrawing)
   {

      // A scroll/child target scope updates m_pointTarget lazily.  Images can
      // be the first primitives drawn after that change, so commit the target
      // rectangle before using m_m1 below.  Geometry paths already do this in
      // _fill_quad; without the equivalent step here, cached images use the
      // preceding target/scroll matrix until some later geometry is drawn.
      if (m_bTargetRectangleModified)
      {

         defer_on_target_rectangle_update();

      }

      auto pimageSrc = imagedrawing.image();

      if (!::is_ok(pimageSrc))
      {

         throw ::exception(error_failed);

      }

      auto pimageSource = pimageSrc->get_source_image();

      if (!::is_ok(pimageSource))
      {

         throw ::exception(error_failed);

      }

      auto pcontext = gpu_context();

      auto prenderer = pcontext->m_pgpurenderer;

      ::gpu::context_lock contextlock(pcontext);


      //
      // This is the one ca2-specific adapter whose exact current
      // name isn't present in the supplied code.
      //
      // It must return the GPU texture_site containing pimageSource.
      //

      ::cast < ::gpu::image> pgpuimageSource = pimageSource;

      // Source acquisition can use an offscreen layer/context. Keep this draw
      // attached to its caller's destination layer across that work.
      ::pointer<::gpu::layer> playerDestination = ::gpu::current_layer();
      ::cast <::gpu::bitmap > pgpubitmapSource = pgpuimageSource->get_bitmap_as_source(this);

      auto pgputextureSource = pgpubitmapSource->gpu_texture(m_pgpucontextOwned);

      if (!pgputextureSource)
      {

         throw ::exception(error_wrong_state);

      }

      // An image may have just been rendered by a pooled offscreen context.
      // Wait for that producer before this context samples its texture.
      pgputextureSource->wait_fence();
      ::gpu::set_current_layer(playerDestination);

      //bool bSingleTimeCommand = false;
      auto pgpucommandbuffer = get_gpu_command_buffer();
      ::pointer <::gpu::command_buffer > pgpucommandbufferSingleTime;
      if (!pgpucommandbuffer)
      {

         pgpucommandbufferSingleTime = pcontext->_beginSingleTimeCommands(pcontext->m_pgpudevice->graphics_queue());

         // throw ::exception(error_wrong_state);
         pgpucommandbuffer = pgpucommandbufferSingleTime;

         if (!pgpucommandbuffer)
         {

            throw ::exception(error_wrong_state);

         }

      }


      if (!m_pmodelbufferImageDummy)
      {

         m_pmodelbufferImageDummy = createø < ::gpu::model_buffer >();

         m_pmodelbufferImageDummy->initialize_dummy_model(
            pgpucommandbuffer->m_pgpurendertarget->m_pgpurenderer->m_pgpucontext,
            image_draw_vertex_count());

      }


      auto ptexturesiteTarget = _gpu_target_texture();

      if (!ptexturesiteTarget)
      {

         throw ::exception(error_wrong_state);

      }


      auto rectangleSource =
         imagedrawing.source_rectangle();

      ::f64_rectangle rectangleTarget(imagedrawing.target_rectangle());

      if (rectangleSource.is_empty()
         || rectangleTarget.is_empty())
      {

         return;

      }

      // Image destinations participate in the same draw matrix as geometry
      // and text.  In particular, a scroll view contributes a translation
      // here.  Applying only m_pointTarget leaves cached images in content
      // coordinates while every other primitive moves with the viewport.
      auto pointTargetTopLeft = rectangleTarget.top_left();
      auto pointTargetBottomRight = rectangleTarget.bottom_right();

      __transform(pointTargetTopLeft);
      __transform(pointTargetBottomRight);

      rectangleTarget.left = minimum(pointTargetTopLeft.x, pointTargetBottomRight.x);
      rectangleTarget.top = minimum(pointTargetTopLeft.y, pointTargetBottomRight.y);
      rectangleTarget.right = maximum(pointTargetTopLeft.x, pointTargetBottomRight.x);
      rectangleTarget.bottom = maximum(pointTargetTopLeft.y, pointTargetBottomRight.y);

      //
      // GDI+ integer-placement behavior.
      //
      if (imagedrawing.m_bIntegerPlacement)
      {

         rectangleTarget.left =
            (::i32)rectangleTarget.left;

         rectangleTarget.top =
            (::i32)rectangleTarget.top;

         rectangleTarget.right =
            (::i32)rectangleTarget.right;

         rectangleTarget.bottom =
            (::i32)rectangleTarget.bottom;

      }

      auto pgpushaderImage = _001ImageShader();
      ////
      //// The shader draws a fullscreen triangle, but the viewport
      //// restricts that triangle to rectangleTarget.
      ////
      //pgpucommandbuffer->begin_render(
      //   m_pshaderImage,
      //   ptexturesiteTarget);

      {

         auto pgpucommandbufferState = pcontext->beginSingleTimeCommands();

         pgputextureSource->set_state(pgpucommandbufferState, ::gpu::e_texture_state_shader_read);

         // Leases cancel on destruction. Submit the transition before binding
         // the source, otherwise only the CPU state tracker sees shader-read.
         pgpucommandbufferState.commit();

      }

      ::gpu::set_current_layer(playerDestination);
      pgpucommandbuffer->set_render_target();
      set_gpu_shader(pgpucommandbuffer, pgpushaderImage);

         //
         // Bind image at sampler 0.
         //
         auto ptexturesiteSource = create_newø<::gpu::texture_site>();

      ptexturesiteSource->m_pgputextureSite = pgputextureSource;
         pgpushaderImage->bind_source(
         pgpucommandbuffer,
         ptexturesiteSource,
         0);

      pgpucommandbuffer->m_particleaHold.add(pgputextureSource);

      auto pviewportscissorrestore = createø<::gpu::viewport_scissor_restore>();

      pviewportscissorrestore->initialize(pgpucommandbuffer);

      ::i32_rectangle rectangleTargetDevice(rectangleTarget);
      //
      // Destination rectangle.
      //
      // The second argument is the raw target size because viewport/scissor
      // coordinates belong to the render target, not the source image.
      //
      auto sizeTargetRaw =
         ptexturesiteTarget->raw_size();

      pgpucommandbuffer->set_viewport(
         rectangleTargetDevice,
         sizeTargetRaw);

      ::i32_rectangle rectangleTargetBounds(sizeTargetRaw);
      ::i32_rectangle rectangleScissor;

      if (!rectangleScissor.intersect(rectangleTargetDevice, rectangleTargetBounds))
      {

         return;

      }

      pgpucommandbuffer->set_scissor(
         rectangleScissor,
         sizeTargetRaw);


      //
      // Source rectangle -> texture coordinates.
      //
      // This is exactly what the "quad" used by your current
      // fullscreen-triangle shader represents.
      //
      auto sizeSourceRaw =
         ptexturesiteSource->raw_size();

      pgpushaderImage->set_impact_quad(
         rectangleSource,
         sizeSourceRaw);


      ////
      //// Optional GDI+-style color matrix.
      ////
      //color_matrix colormatrix;

      //if (imagedrawing.get_matrix(colormatrix))
      //{

      //   _set_image_color_matrix(
      //      m_pshaderImage,
      //      colormatrix);

      //}
      //else
      //{

      //   _set_identity_image_color_matrix(
      //      m_pshaderImage);

      //}


      pgpushaderImage->push_properties(
         pgpucommandbuffer);


      //
      // 3 vertices:
      //
      // (-1,-1)
      // (-1, 3)
      // ( 3,-1)
      //
      // The viewport maps it onto rectangleTarget.
      //
      pgpucommandbuffer->draw(m_pmodelbufferImageDummy);


      //if (pgpucommandbufferSingleTime)
      //{

      //   pcontext->endSingleTimeCommands(pgpucommandbufferSingleTime);

      //}

   }



   ::gpu::shader * graphics::brush_fill_shader(bool bPattern)
   {

      auto pcontext = gpu_context();
      auto & pshader = m_pshaderBrushFill[m_ealphamode == ::draw2d::e_alpha_mode_set ? 0 : 1][bPattern ? 1 : 0];

      if (!pshader)
      {

         auto pshaderNew = createø<::gpu::shader>();
         pshaderNew->m_bDisableDepthTest = true;
         pshaderNew->m_bEnableBlend = m_ealphamode != ::draw2d::e_alpha_mode_set;
         pshaderNew->m_etopology = ::gpu::e_topology_triangle_list;
         pshaderNew->m_ecullmode = ::gpu::e_cull_mode_none;

         if (bPattern)
         {

            auto pbinding = pshaderNew->binding();
            pbinding->m_strUniform = "uTexture";
            pbinding->m_ebinding = ::gpu::e_binding_sampler2d;
            pbinding->m_iTextureUnit = 0;

         }

         pshaderNew->m_propertiesPushShared.set_properties(::gpu_properties<::gpu::brush_fill_uniform_set>());
         pcontext->layout_push_constants(pshaderNew->m_propertiesPushShared, false);
         pshaderNew->initialize_shader_with_block(pcontext->get_gpu_renderer(),
            pcontext->brush_fill_shader_vert(), pcontext->brush_fill_shader_frag(bPattern),
            pcontext->input_layout<::gpu::circle_vertex>());
         pshader = pshaderNew;

      }

      return pshader;

   }


   void graphics::fill_brush_triangles(const ::f64_point * points, ::collection::count count,
      ::draw2d::brush * pbrush)
   {

      _fill_brush_triangles(points, count, pbrush, nullptr);

   }


   void graphics::fill_ellipse(const ::f64_rectangle & rectangle)
   {

      if (rectangle.is_empty())
      {

         return;

      }

      // Leave room for derivative-based antialiasing, as draw_ellipse does.
      auto r = rectangle;
      r.inflate(2.0, 2.0);
      const ::f64_point points[] = {
         r.top_left(), r.top_right(), r.bottom_right(),
         r.top_left(), r.bottom_right(), r.bottom_left()
      };
      _fill_brush_triangles(points, 6, m_pdraw2dbrush, &rectangle);

   }


   void graphics::fill_rectangle(const ::f64_rectangle & rectangle, ::draw2d::brush * pbrush)
   {

      if (rectangle.is_empty())
      {

         return;

      }

      const ::f64_point points[] = {
         rectangle.top_left(), rectangle.top_right(), rectangle.bottom_right(),
         rectangle.top_left(), rectangle.bottom_right(), rectangle.bottom_left()
      };
      fill_brush_triangles(points, 6, pbrush);

   }


   void graphics::fill_polygon(const ::f64_point * points, ::collection::count count)
   {

      if (count < 3)
      {

         return;

      }

      if (!points)
      {

         throw ::exception(error_bad_argument);

      }

      ::std::vector<::gpu::brush_fill_geometry::point> polygon;
      polygon.reserve((size_t) count);
      for (::collection::index i = 0; i < count; ++i)
      {

         polygon.push_back({points[i].x, points[i].y});

      }

      ::std::vector<::gpu::brush_fill_geometry::point> triangles;
      try
      {

         triangles = ::gpu::brush_fill_geometry::triangulate(::std::move(polygon));

      }
      catch (const ::std::invalid_argument & e)
      {

         throw ::exception(error_bad_argument, e.what());

      }

      ::array<::f64_point> vertexa;
      for (auto point : triangles)
      {

         vertexa.add({point.x, point.y});

      }

      fill_brush_triangles(vertexa.data(), vertexa.size(), m_pdraw2dbrush);

   }


   void graphics::fill(::draw2d::path * ppath)
   {

      fill(ppath, m_pdraw2dbrush);

   }


   void graphics::fill(::draw2d::path * ppath, ::draw2d::brush * pbrush)
   {

      if (!ppath)
      {

         throw ::exception(error_null_pointer);

      }

      if (ppath->is_empty() || !pbrush || pbrush->m_ebrush == ::draw2d::e_brush_null)
      {

         return;

      }

      ::gpu::brush_fill_geometry::linear_path path;
      ::std::vector<::gpu::brush_fill_geometry::point> triangles;
      try
      {

         // Validate and tessellate the whole path before submitting any draw.
         // Graphics/target transforms are applied later by fill_brush_triangles;
         // gradient coordinates remain in the original draw2d user space.
         for (auto & pitem : ppath->m_itema)
         {

            switch (pitem->type())
            {
            case ::draw2d::e_item_begin_figure:
               path.begin_figure();
               break;
            case ::draw2d::e_item_close_figure:
            case ::draw2d::e_item_end_figure:
               path.end_figure();
               break;
            case ::draw2d::e_item_line:
            {
               auto & line = pitem->cast<::geometry2d::line_item>()->m_item;
               path.add_line({line.m_p1.x, line.m_p1.y}, {line.m_p2.x, line.m_p2.y});
               break;
            }
            case ::draw2d::e_item_lines:
            {
               auto & lines = pitem->cast<::geometry2d::lines_item>()->m_item;
               for (::collection::index i = 1; i < lines.size(); ++i)
                  path.add_line({lines[i - 1].x, lines[i - 1].y}, {lines[i].x, lines[i].y});
               break;
            }
            case ::draw2d::e_item_polygon:
            {
               path.begin_figure();
               auto & polygon = pitem->cast<::geometry2d::polygon_item>()->m_polygon;
               for (::collection::index i = 1; i < polygon.size(); ++i)
                  path.add_line({polygon[i - 1].x, polygon[i - 1].y}, {polygon[i].x, polygon[i].y});
               path.end_figure();
               break;
            }
            case ::draw2d::e_item_rectangle:
            {
               path.begin_figure();
               auto & r = pitem->cast<::geometry2d::rectangle_item>()->m_item;
               path.add_line({r.left, r.top}, {r.right, r.top});
               path.add_line({r.right, r.top}, {r.right, r.bottom});
               path.add_line({r.right, r.bottom}, {r.left, r.bottom});
               path.end_figure();
               break;
            }
            default:
               throw ::exception(error_not_supported, "GPU path fills currently support straight line contours");
            }

         }

         triangles = path.triangles();

      }
      catch (const ::std::domain_error & e)
      {

         throw ::exception(error_not_supported, e.what());

      }
      catch (const ::std::invalid_argument & e)
      {

         throw ::exception(error_bad_argument, e.what());

      }

      ::array<::f64_point> vertexa;
      for (auto point : triangles)
      {

         vertexa.add({point.x, point.y});

      }

      fill_brush_triangles(vertexa.data(), vertexa.size(), pbrush);

   }


   void graphics::_fill_brush_triangles(const ::f64_point * points, ::collection::count count,
      ::draw2d::brush * pbrush, const ::f64_rectangle * pellipse)
   {

      if (count == 0 || !pbrush || pbrush->m_ebrush == ::draw2d::e_brush_null)
      {

         return;

      }

      if (!points || count < 0 || count % 3 != 0 || count > (::std::numeric_limits<::i32>::max)())
      {

         throw ::exception(error_bad_argument, "Brush fills require complete triangles");

      }

      if (m_bTargetRectangleModified)
      {

         defer_on_target_rectangle_update();

      }

      auto pcontext = gpu_context();
      ::gpu::context_lock contextlock(pcontext);
      auto pshader = brush_fill_shader(pbrush->m_ebrush == ::draw2d::e_brush_pattern);
      auto pcommandbuffer = get_gpu_command_buffer();
      if (!pcommandbuffer)
      {

         throw ::exception(error_wrong_state, "Brush fill requires an active draw scope");

      }

      auto set_vector = [pshader](const char * name, double x, double y, double z, double w)
      {

         if (!::std::isfinite(x) || !::std::isfinite(y) || !::std::isfinite(z) || !::std::isfinite(w))
         {

            throw ::exception(error_bad_argument, "Non-finite brush parameter");

         }

         pshader->set_sequence4(name, ::floating_sequence4((::f32)x, (::f32)y, (::f32)z, (::f32)w));

      };
      auto set_color = [pshader](const char * name, const ::color::color & color)
      {

         const auto alpha = color.f32_opacity();
         pshader->set_sequence4(name, ::floating_sequence4(color.f32_red() * alpha,
            color.f32_green() * alpha, color.f32_blue() * alpha, alpha));

      };

      set_color("brushColor0", pbrush->m_color);
      set_color("brushColor1", pbrush->m_color);
      set_vector("brushData0", 0, 0, 0, 0);
      set_vector("brushData1", 0, 0, 0, 0);
      set_vector("textureInformation", 0, 0, 0, 0);
      set_vector("fillShape", 0, 0, 1, 1);
      int brushMode = 0;
      ::pointer<::gpu::texture_site> ppattern;

      switch (pbrush->m_ebrush)
      {
      case ::draw2d::e_brush_solid:
         break;
      case ::draw2d::e_brush_linear_gradient_point_color:
         brushMode = 1;
         set_vector("brushData0", pbrush->m_point1.x, pbrush->m_point1.y, pbrush->m_point2.x, pbrush->m_point2.y);
         break;
      case ::draw2d::e_brush_radial_gradient_color:
         brushMode = 2;
         set_vector("brushData0", pbrush->m_point.x, pbrush->m_point.y, pbrush->m_size.cx, pbrush->m_size.cy);
         break;
      case ::draw2d::e_brush_box_gradient:
         brushMode = 4;
         set_vector("brushData0", pbrush->m_point.x, pbrush->m_point.y, pbrush->m_size.cx, pbrush->m_size.cy);
         break;
      case ::draw2d::e_brush_pattern:
      {
         brushMode = 3;
         if (!::is_ok(pbrush->m_pimage))
         {

            throw ::exception(error_bad_argument, "Pattern brush has no image");

         }

         auto pimage = pbrush->m_pimage->get_source_image();
         if (!::is_ok(pimage) || pimage->size().is_empty())
         {

            throw ::exception(error_bad_argument, "Pattern brush image is empty");

         }

         ::pointer<::gpu::texture> ptexture;
         ::i32_point sourceOrigin = pimage->origin();
         ::cast<::gpu::bitmap> pbitmap = pimage->get_bitmap_as_source(this);
         if (pbitmap)
         {

            ptexture = pbitmap->gpu_texture(pcontext);

         }

         // CPU-backed images and images from another GPU device are uploaded
         // through the same texture_data path used by GPU bitmaps.
         if (!ptexture || !ptexture->m_pgpucontext
            || ptexture->m_pgpucontext->m_pgpudevice != pcontext->m_pgpudevice)
         {

            auto pixels = pimage->map(::image::e_map_load);
            // Upload a tightly packed logical image. A mapped image can have
            // a larger stride or be a subrectangle of a CPU backing image.
            if (!pixels || !pixels->image32()
               || pimage->width() > (::std::numeric_limits<::i32>::max)() / 4)
               throw ::exception(error_bad_argument, "Invalid pattern image pixels");
            auto stride = pimage->width() * 4;
            ::memory packedMemory;
            packedMemory.set_size((::memsize)stride * pimage->height());
            auto data = (::image32_t *)packedMemory.data();
            data->copy(pimage->size(), stride, pixels->image32(), pixels->m_iScan);
            ::pixmap_t packed;
            packed.initialize_pixmap(pimage->size(), data, stride);
            packed.m_bTopLeft = pixels->m_bTopLeft;
            packed.m_iRedLower = pixels->m_iRedLower;
            packed.m_colorindexes = pixels->m_colorindexes;
            ptexture = createø<::gpu::texture>();
            ::gpu::texture_attributes attributes(pimage->size());
            attributes.m_sizeRaw = pimage->size();
            ::gpu::texture_flags flags;
            flags.m_bShaderResource = true;
            flags.m_bTransferTarget = true;
            ptexture->create_texture(pcontext, attributes, flags, { packed });
            sourceOrigin = {};

         }

         if (m_pgputexturesiteTarget && ptexture == m_pgputexturesiteTarget->gpu_texture())
         {

            throw ::exception(error_wrong_state, "Cannot use the active render target as a pattern");

         }

         ptexture->wait_fence();
         // Resolve before binding the fill pipeline, and retain the sampled
         // texture until the command buffer finishes. This also prevents a
         // backend from resolving to a texture different from our UV sizes.
         ptexture = ptexture->resolved_texture({sourceOrigin, pimage->size()});
         if (!ptexture || ptexture->m_iSampleCount > 1)
            throw ::exception(error_not_supported, "Pattern requires a resolved sampling texture");
         auto tile = pbrush->m_size;
         if (tile.cx <= 0.0) tile.cx = pimage->width();
         if (tile.cy <= 0.0) tile.cy = pimage->height();
         set_vector("brushData0", tile.cx, tile.cy, 0, 0);
         set_vector("brushData1", sourceOrigin.x, sourceOrigin.y, pimage->width(), pimage->height());
         auto rawSize = ptexture->raw_size();
         if (rawSize.is_empty()) throw ::exception(error_wrong_state, "Pattern texture is empty");
         set_vector("textureInformation", 1.0 / rawSize.cx, 1.0 / rawSize.cy, 0, 0);
         ppattern = create_newø<::gpu::texture_site>();
         ppattern->m_pgputextureSite = ptexture;
         ppattern->m_pointOutput = sourceOrigin;
         auto transition = pcontext->beginSingleTimeCommands(pcontext->m_pgpudevice->graphics_queue());
         ptexture->set_state(transition, ::gpu::e_texture_state_shader_read);
         transition.commit();
         break;
      }
      default:
         throw ::exception(error_not_supported, "Unsupported GPU brush type");
      }

      if (brushMode == 1 || brushMode == 2 || brushMode == 4)
      {

         set_color("brushColor0", pbrush->m_color1);
         set_color("brushColor1", pbrush->m_color2);

      }

      set_vector("brushParameters", brushMode, pellipse ? 1 : 0,
         brushMode == 4 ? pbrush->m_dRadius : 0, 0);
      if (pellipse)
      {

         set_vector("fillShape", pellipse->center_x(), pellipse->center_y(),
            pellipse->width() / 2.0, pellipse->height() / 2.0);

      }

      ::array<::gpu::circle_vertex> vertexa;
      vertexa.set_size(count);
      for (::collection::index i = 0; i < count; ++i)
      {

         if (!::std::isfinite(points[i].x) || !::std::isfinite(points[i].y))
            throw ::exception(error_bad_argument, "Non-finite fill coordinate");
         vertexa[i].position = {(::f32)points[i].x, (::f32)points[i].y};
         vertexa[i].local_position = vertexa[i].position;

      }

      // Transform geometry only. Brush coordinates stay in user space, so
      // affine transforms (including rotations/nonuniform scale) affect both.
      __transform(vertexa);
      context_matrix(e_transform_context_geometry).global_transform(vertexa);
      auto pmodelbuffer = createø<::gpu::model_buffer>();
      pmodelbuffer->initialize_gpu_context_object(pcontext);
      pmodelbuffer->create_vertexes<::gpu::circle_vertex>((::i32)count);
      pmodelbuffer->set_vertexes(vertexa);
      set_gpu_shader(pcommandbuffer, pshader);
      if (ppattern)
      {

         pshader->bind_source(pcommandbuffer, ppattern, 0);
         pcommandbuffer->m_particleaHold.add(ppattern);
         pcommandbuffer->m_particleaHold.add(ppattern->m_pgputextureSite);

      }
      pshader->push_properties(pcommandbuffer);
      pcommandbuffer->draw(pmodelbuffer);
      pcommandbuffer->m_particleaHold.add(pmodelbuffer);
      pcontext->defer_unbind(pcommandbuffer, pshader);

   }


   void graphics::draw_ellipse(const ::f64_rectangle & rectangleParam)
   {

      if (m_bTargetRectangleModified)
      {

         defer_on_target_rectangle_update();

      }

      auto pcontext = gpu_context();

      auto prenderer = pcontext->m_pgpurenderer;

      ::gpu::context_lock contextlock(pcontext);


      auto pshader = circle_shader();

      auto pcommandbuffer = prenderer->getCurrentCommandBuffer2(::gpu::current_layer());


      set_gpu_shader(pcommandbuffer, pshader);


      // 1. Calculate optimal number of segments based on radius
      int numSegments = static_cast<int>(::ceil(2.0f * 3.14159265f * ::sqrt(rectangleParam.width() / 2.0)));
      numSegments = ::maximum(numSegments, 16); // Safety floor for tiny circles


      //unsigned int VAO, VBO;
      //glGenVertexArrays(1, &VAO);
      //glGenBuffers(1, &VBO);

      //glBindVertexArray(VAO);
      //glBindBuffer(GL_ARRAY_BUFFER, VBO);
      //glBufferData(GL_ARRAY_BUFFER, circleVertices.size() * sizeof(Vertex), circleVertices.data(), GL_STATIC_DRAW);

      //glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void *)0);
      //glEnableVertexAttribArray(0);

      //// Rendering Loop Call:
      //// Each segment adds 2 vertices; loops back around adding 2 final matching vertices.
      //int totalVertices = (numSegments + 1) * 2;
      //glDrawArrays(GL_TRIANGLE_STRIP, 0, totalVertices);



      auto contextmatrix = this->context_matrix(e_transform_context_geometry);

      ::array <::floating_sequence2> vertices;

      auto pmodelbuffer = createø<::gpu::model_buffer>();

      pmodelbuffer->initialize_gpu_context_object(pcontext);

      auto radius = rectangleParam.minimum_dimension() / 2.0;

      auto thickness = m_pdraw2dpen->m_dWidth * draw2d_domain()->get_density();

      auto extent = radius + thickness / 2.0f + 2.0f;

      pmodelbuffer->create_vertexes< ::gpu::circle_vertex>(6);

      auto centerX = rectangleParam.center_x();

      auto centerY = rectangleParam.center_y();

      ::array<::gpu::circle_vertex> vertexa =
      {
         // Triangle 1
         {{centerX - extent, centerY - extent}, {-extent, -extent}},
         {{centerX + extent, centerY - extent}, { extent, -extent}},
         {{centerX + extent, centerY + extent}, { extent,  extent}},

         // Triangle 2
         {{centerX - extent, centerY - extent}, {-extent, -extent}},
         {{centerX + extent, centerY + extent}, { extent,  extent}},
         {{centerX - extent, centerY + extent}, {-extent,  extent}},
      };

      // These operations must transform circle_vertex::position only.
      // circle_vertex::local_position must remain unchanged.
      __transform(vertexa);
      contextmatrix.global_transform(vertexa);

      //pmodelbuffer->_set_vertexes(vertexa);

      //::array< ::gpu::circle_vertex > vertexa=
      //   {
      //      {{centerX, centerY}, {0, 0}},
      //      {{centerX, centerY}, {0, 0}},
      //      {{centerX, centerY}, {0, 0}},

      //      {{centerX, centerY}, {0, 0}},
      //      {{centerX, centerY}, {0, 0}},
      //      {{centerX, centerY}, {0, 0}},
      //   };
      //   //{
      ////   {{centerX - extent, centerY - extent}, {-extent, -extent}},
      ////   {{centerX + extent, centerY - extent}, {+extent, -extent}},
      ////   {{centerX + extent, centerY + extent}, {+extent, +extent}},
      //__transform(vertexa);

      //contextmatrix.global_transform(vertexa);

      //auto & circlevertex0 = vertexa[0];
      //circlevertex0.position.x -= extent;
      //circlevertex0.position.y -= extent;
      //circlevertex0.local_position.x = -extent;
      //circlevertex0.local_position.y = -extent;
      //vertexa[1].position.x += extent;
      //vertexa[1].position.y -= extent;
      //vertexa[1].local_position.x =  extent;
      //vertexa[1].local_position.y = -extent;
      //vertexa[2].position.x += extent;
      //vertexa[2].position.y += extent;
      //vertexa[2].local_position.x = extent;
      //vertexa[2].local_position.y =  extent;


      ////   {{centerX - extent, centerY - extent}, {-extent, -extent}},
      ////   {{centerX + extent, centerY + extent}, {+extent, +extent}},
      ////   {{centerX - extent, centerY + extent}, {-extent, +extent}},
      ////};


      //vertexa[3].position.x -= extent;
      //vertexa[3].position.y -= extent;
      //vertexa[3].local_position.x = -extent;
      //vertexa[3].local_position.y = -extent;
      //vertexa[4].position.x += extent;
      //vertexa[4].position.y += extent;
      //vertexa[4].local_position.x = extent;
      //vertexa[4].local_position.y = extent;
      //vertexa[5].position.x -= extent;
      //vertexa[5].position.y += extent;
      //vertexa[5].local_position.x = -extent;
      //vertexa[5].local_position.y = extent;


      //seq2aCenter.set_size(1);

      //seq2aCenter[0].x = rectangleParam.center_x();

      //seq2aCenter[0].y = rectangleParam.center_y();

      //_createThickCircle(
      //   vertices,
      //   seq2aCenter[0].x,
      //   seq2aCenter[0].y,
      //   rectangleParam.minimum_dimension() / 2.0,
      //   m_pdraw2dpen->m_dWidth,
//         numSegments);


      pmodelbuffer->set_vertexes(vertexa);

      auto color = m_pdraw2dpen->m_color;

      //::array<::graphics3d::sequence2_color> quadVertices;
      //for (auto & point : pointa)
      //   quadVertices.add({ {(float)point.x, (float)point.y}, {fR, fG, fB, fA} });



      //auto ptextureTarget = pcommandbuffer->m_pgpurendertarget->current_texture(::gpu::current_layer());

      ::floating_sequence4 seq4Color;
      seq4Color.a = color.f32_opacity();
      seq4Color.r = color.f32_red() * seq4Color.a;
      seq4Color.g = color.f32_green() * seq4Color.a;
      seq4Color.b = color.f32_blue() * seq4Color.a;


      pshader->set_sequence4("uniformFragmentColor", seq4Color);
      pshader->set_f32("radius", (::f32) radius);
      pshader->set_f32("thickness", (::f32) thickness);
      pshader->push_properties(pcommandbuffer);


      //pmodelbuffer->bind(pcommandbuffer);

      pcommandbuffer->draw(pmodelbuffer);
      pcommandbuffer->m_particleaHold.add(pmodelbuffer);
      //
            //      pmodelbuffer->unbind(pcommandbuffer);

      pcontext->defer_unbind(pcommandbuffer, pshader);

   }



   //void graphics::on_begin_draw1()
   //{

   //   //thread_select();

   //   //m_iLayer = 0;

   //   /// begin of a layout thing

   //         auto pgpudevice =
   //      m_papplication->get_gpu_approach()->get_gpu_device(m_puserinteractionDraw2dGraphics->acme_windowing_window());

   //   auto pcontextMain = pgpudevice->main_context();

   //   // if (::is_null(pcontextMain) || !pcontextMain->m_bCreated)
   //   // {
   //   //
   //   //    return;
   //   //
   //   // }

   //   ::cast<::user::interaction> puserinteraction = m_puserinteractionDraw2dGraphics;

   //   auto pwindow = puserinteraction->window();

   //   auto rectangleWindow = pwindow->get_window_rectangle();

   //   pcontextMain->set_placement(rectangleWindow);

   //   auto pcontext = gpu_context();

   //   pcontext->m_escene = ::gpu::e_scene_2d;

   //   /// end of a layout thing


   //   //auto pcontext = gpu_context();

   //   //auto pgpudevice = pcontext->m_pgpudevice;

   //   auto prenderer = pcontext->get_gpu_renderer();

   //   auto prendertarget = prenderer->render_target();
   //   if (m_egraphics == e_graphics_draw)
   //   {


   //      auto bUseSwapChain = m_papplication->use_gpu_swap_chain();

   //      auto etypeGpuContext = pcontext->m_etype;

   //      //if (!bUseSwapChain || etypeGpuContext != ::gpu::context::e_type_window)
   //      {
   //         // if (prenderer->m_prenderstate->m_estate != e_state_initial)
   //         {

   //            //prenderer->frame_prefix();

   //            on_new_frame();
   //         }
   //      }

   //      // ::i32 iFrameIndex = pcontext->m_pgpurenderer->m_pgpurendertarget->get_frame_index();

   //      // m_poolmodelbufferRectangle.m_ppoolgroup = pgpudevice->frame_pool_group(iFrameIndex);
   //      // m_poolmodelbufferCharacter.m_ppoolgroup = pgpudevice->frame_pool_group(iFrameIndex);
   //      // m_poolmodelbufferLine.m_ppoolgroup = pgpudevice->frame_pool_group(iFrameIndex);
   //   }

   //   auto iGpuContext1 = pcontext->m_iGpuContext;

   //   auto iGpuContext2 = prenderer->m_pgpucontext->m_iGpuContext;

   //   auto egpuframestate = prenderer->m_prenderstate->m_egpuframestate;

   //   if (egpuframestate == ::gpu::e_gpu_frame_state_began_render)
   //   {

   //      ::i32 iFrameIndex = prendertarget->get_frame_index();

   //      if (iFrameIndex < 0)
   //      {

   //         information("iFrameIndex < 0 ::gpu::graphics::on_begin_draw");

   //      }

   //      auto ppoolgroupFrame = pgpudevice->frame_pool_group(iFrameIndex);

   //      ppoolgroupFrame->m_pallocator = pgpudevice;

   //      ppoolgroupFrame->m_pongoingparticlearraysource = prenderer;

   //      ppoolgroupFrame->call_ongoing(e_call_off_to_pool);

   //      //m_poolmodelbufferCharacter.m_ppoolgroup = ppoolgroupFrame;
   //      //m_poolmodelbufferLine.m_ppoolgroup = ppoolgroupFrame;

   //      auto pparticlea = prenderer->current_frame_particle_array();

   //      if (pparticlea)
   //      {

   //         pparticlea->clear();

   //      }

   //   }

   //         ::i32_rectangle rectangle;

   //   if (!m_puserinteractionDraw2dGraphics && m_papplication->use_gpu_swap_chain())
   //   {

   //      m_puserinteractionDraw2dGraphics = dynamic_cast <::user::interaction*>(m_pacmeuserinteractionMain.m_p);

   //   }

   //   if (m_puserinteractionDraw2dGraphics && !m_puserinteractionDraw2dGraphics->host_rectangle().size().is_empty())
   //   {

   //      rectangle = m_puserinteractionDraw2dGraphics->host_rectangle();

   //   }
   //   else
   //   {

   //      rectangle = { 0, 0, 1920, 1080 };

   //   }

   //   //auto pcontext = gpu_context();

   //   pcontext->on_begin_draw_attach(this);

   //}


   //void graphics::create_end_draw()
   //{


   //}
   void graphics::draw_rectangle(const ::f64_rectangle &rectangle, ::draw2d::pen *pdraw2dpen)
   {

      line(rectangle.top_left(), rectangle.top_right(), pdraw2dpen);
      line(rectangle.top_right(), rectangle.bottom_right(), pdraw2dpen);
      line(rectangle.bottom_right(), rectangle.bottom_left(), pdraw2dpen);
      line(rectangle.bottom_left(), rectangle.top_left(), pdraw2dpen);

      //::draw2d::graphics::draw_rectangle(rectangle, pdraw2dpen);
     
   }

   //::gpu::renderer* graphics::end_draw_renderer_output()
   //{

   //   ::cast < ::windowing::window > pwindow = m_puserinteraction->m_pacmewindowingwindow;

   //   if (!m_pgpucontextCompositorOutput)
   //   {

   //      constructø(m_pgpucontextCompositorOutput);

   //      m_pgpucontextCompositorOutput = m_papplication->get_gpu()->get_device()->start_swap_chain_context(this, pwindow);

   //      //m_pgpucontextCompositorOutput->create_window_buffer(pwindow);

   //   }

   //   auto rectanglePlacement = pwindow->get_window_rectangle();

   //   m_pgpucontextCompositorOutput->set_placement(rectanglePlacement);

   //   auto prendererOutput = m_pgpucontextCompositorOutput->get_renderer(::gpu::e_scene_2d);

   //   prendererOutput->defer_update_renderer();

   //   return prendererOutput;

   //}


   //void graphics::on_set_gpu_context()
   //{


   //}


   //void graphics::on_gpu_context_placement_change(const ::i32_point & pointTarget,
   //   const ::i32_point & pointSource,
   //   const ::i32_size & size,
   //   ::acme::windowing::window *pacmewindowingwindow,
   //   ::draw2d::graphics * pdraw2dgraphics)
   //{

   //   ::gpu::compositor::on_gpu_context_placement_change(pointTarget, pointSource, size, pacmewindowingwindow, pdraw2dgraphics);

   //}


   ::geometry2d::matrix graphics::context_matrix(enum_transform_context etransformcontext)
   {

      //auto pcontext = gpu_context();
      
      ::geometry2d::matrix contextmatrix;

      //contextmatrix.translate(0.5, -0.5);

      contextmatrix.append(context_scale_matrix());

      return contextmatrix;

   }


   ::geometry2d::matrix graphics::context_scale_matrix()
   {
      
      auto pcontext = gpu_context();
      
      auto size = pcontext->size();

      ::geometry2d::matrix contextmatrix;

      contextmatrix.scale(2.0 / size.cx, 2.0 / size.cy);

      contextmatrix.translate(-2.0, -2.0);

      return contextmatrix;

   }


   ::image::image_pointer graphics::get_current_target_image()
   {

      auto pcontext = gpu_context();

      auto pgputexturesite = pcontext->get_gpu_renderer()->m_pgpurendertarget2->current_texture(::gpu::current_layer(), true);

      auto pgputexture = pgputexturesite->gpu_texture();

      auto pimage = draw2d()->image_from_gpu_texture(pgputexture, this);

      return pimage;

   }


   ::pool <::gpu::model_buffer >& graphics::model_buffer_pool(::draw2d::enum_model epool)
   {

      auto& pool = m_mapModelBufferPool[epool];

      if (!pool.m_ppoolgroup)
      {

         auto pcontext = gpu_context();

         auto pgpudevice = pcontext->m_pgpudevice;

         auto prenderer = pcontext->get_gpu_renderer();

         auto prendertarget = prenderer->render_target();
      (void) prendertarget;

         auto pgpuwindowattachment = ::gpu::window_attachment::get(pcontext);

         if (!pgpuwindowattachment)
         {

            throw ::exception(error_wrong_state,
               "GPU graphics model buffers require a window or offscreen frame attachment");

         }

         ::i32 iFrameIndex = pgpuwindowattachment->get_frame_index3();

         auto ppoolgroupFrame = pgpuwindowattachment->frame_pool_group(iFrameIndex);

         // Offscreen image drawing can request a model buffer before the
         // renderer's begin-frame path initializes this frame's pool group.
         ppoolgroupFrame->m_pallocator = pgpudevice;
         ppoolgroupFrame->m_pongoingparticlearraysource = prenderer;

         pool.m_ppoolgroup = ppoolgroupFrame;

      }

      return pool;

   }


   ::gpu::model_buffer * graphics::model_buffer(::draw2d::enum_model emodel)
   {

      auto & pool = model_buffer_pool(emodel);

      auto pbuffer = pool.get();

      return pbuffer;

   }


   void graphics::update_matrix()
   {

      ::draw2d::graphics::update_matrix();

   }


   void graphics::end_layer(bool bClosingLayer)
   {

      auto pcontext = gpu_context();

      pcontext->end_layer(bClosingLayer);

      m_bTargetRenderPassActive = false;

      ////auto pdraw2dgraphics = pgraphicscontext->draw2d_graphics();

      //// end_gpu_layer();
      //if (m_egraphics == e_graphics_draw)
      //{

      //   ::gpu::context_lock contextlock(pcontext);

      //   pcontext->defer_unbind_shader();

      //   //pcontext->on_end_draw_detach(this);

      //}
      if (m_egraphics == ::e_graphics_draw)
      {

         if (m_bBeginDraw && !bClosingLayer)
         {

            end_draw();

         }

      }

      gpu_context()->defer_unbind_shader(m_pgpucommandbufferGpuGraphics);

   }



   //void graphics::on_end_draw1()
   //{

   //   
   //   //end_gpu_layer();
   //   if (m_egraphics == e_graphics_draw)
   //   {

   //      auto pcontext = gpu_context();

   //      ::gpu::context_lock contextlock(pcontext);

   //      pcontext->defer_unbind_shader();

   //      pcontext->on_end_draw_detach(this);

   //   }

   //}


   //void graphics::start_gpu_layer()
   //{

   //   m_pgpucontextCompositor->m_pgpudevice->layer_start(m_pgpucontextCompositor->m_pgpurenderer);

   //}


   //void graphics::end_gpu_layer()
   //{

   //   auto prendererOutput = m_pgpucontextDraw2d->m_pgpurenderer;

   //   prendererOutput->end_layer();

   //}


   //void graphics::set_hint_window_output()
   //{

   //   m_eoutputOnEndDraw = ::gpu::e_output_swap_chain;

   //}



   void graphics::thread_select()
   {

      //if (thread_graphics() == this)
      //{

        // return;
      //}

      //wglMakeCurrent(m_hdc, m_hglrc);

      //m_pgpucontextCompositor->make_current();

      thread_graphics(this);

   }


   void graphics::_set(const ::geometry2d::matrix& matrix)
   {

      m_m1 = matrix;

   }


   //void graphics::send_on_context(::draw2d::graphics_context * pgraphicscontext, const ::procedure& procedure)
   void graphics::send(const ::procedure &procedure)
   {

      auto pgpucontext = m_pgpucontextOwned;

      pgpucontext->send(procedure);

      //auto pgpudevice = m_papplication->get_gpu_approach()->get_gpu_device(m_puserinteractionDraw2dGraphics->acme_windowing_window());

      //auto pcontextMain = pgpudevice->main_context();

      //// if (::is_null(pcontextMain) || !pcontextMain->m_bCreated)
      //// {
      ////
      ////    return;
      ////
      //// }

      //::cast < ::user::interaction > puserinteraction = m_puserinteractionDraw2dGraphics;

      //auto pwindow = puserinteraction->window();

      //auto rectangleWindow = pwindow->get_window_rectangle();

      //pcontextMain->set_placement(rectangleWindow);

      //auto pcontext = gpu_context();

      //pcontext->m_escene = ::gpu::e_scene_2d;

      //pcontextMain->top_send_on_context(
      //   pcontext,
      //   m_egraphics & e_graphics_draw,
      //   procedure);

      ////pcontextMain->top_post_to_context(
      //  // pcontext,
      //   ///m_egraphics & e_graphics_draw,
      //  // procedure);

      ////pgpudevice->start_stacking_layers();

      ////pgpucontextMainWindow->top_send_on_context([this, pgpucontextMainWindow, procedure]()
      ////   {

      ////      m_pgpucontextDraw2d->send_on_context([this, procedure]()
      ////         {

      ////            if (m_egraphics & e_graphics_draw)
      ////            {

      ////               m_pgpucontextDraw2d->get_gpu_renderer()->do_on_frame([procedure]()
      ////                  {

      ////                     procedure();

      ////                  });

      ////            }
      ////            else
      ////            {

      ////               procedure();

      ////            }

      ////         });

      ////   });

   }


   //void graphics::create_offscreen_graphics_for_swap_chain_blitting(::user::interaction* puserinteraction, const ::i32_size& size)
   //{

   //   create_memory_graphics(size);

   //}


   void graphics::create_for_window_draw2d(::user::interaction* puserinteraction, const ::i32_size& size)
   {

      m_puserinteractionTopic = puserinteraction;

      ::draw2d::graphics::create_for_window_draw2d(puserinteraction, size);
      ///create_offscreen_graphics_for_swap_chain_blitting(puserinteraction, size);

   }



   //void graphics::bind_draw2d_compositor(::gpu::layer * pgpulayer)
   //{

   //   auto pcontext = gpu_context();

   //   pcontext->__bind_draw2d_compositor(this, pgpulayer);

   //}



   void graphics::defer_create_swap_chain(::user::interaction* puserinteraction)
   {

      if (platform_application()->use_gpu_swap_chain())
      {

         //auto pgpucontext = m_pgpucontextOwned;

         //auto pgpudevice = pgpucontext->m_pgpudevice;

         auto pgpuwindowattachment = ::gpu::window_attachment::get(puserinteraction);

         auto pgpucontextWindow = pgpuwindowattachment->m_pgpucontextWindow;

         auto pswapchain = pgpucontextWindow->get_swap_chain();

         if (!pswapchain->m_bSwapChainInitialized)
         {

            pswapchain->initialize_swap_chain_window(pgpucontextWindow, puserinteraction->window());

         }

      }


   }



   //void graphics::defer_soft_unbind_draw2d_compositor(::gpu::layer * pgpulayer)
   //{

   //   auto pcontext = gpu_context();

   //   pcontext->__defer_soft_unbind_draw2d_compositor(this, pgpulayer);

   //}
   //
   //
   // void graphics::context_transform(::f64_point & p, enum_transform_context etransformcontext)
   // {
   //
   //    context_matrix().transform(p);
   //
   // }


   // ::f64_size graphics::size() const
   // {
   //
   //    auto pcontext = ((graphics*)this)->gpu_context();
   //
   //    if (pcontext)
   //    {
   //
   //       return pcontext->size();
   //
   //    }
   //
   //    return ::gpu::graphics::size();
   //
   // }

   
   ::gpu::shader* graphics::rectangle_shader()
   {
      
      auto pcontext = gpu_context();
      
      ::gpu::shader* pshader = nullptr;
#define RECTANGLE_SHADER_DEBUG 0

#if RECTANGLE_SHADER_DEBUG != 2
#if RECTANGLE_SHADER_DEBUG != 1
      if (m_ealphamode == ::draw2d::e_alpha_mode_set)
#endif
      {

         if (!m_pshaderSourceRectangle)
         {

            //auto pshadervertexinput = allocateø::gpu_vulkan::shader_vertex_input();

            //pshadervertexinput->m_bindings.add(
            //   {
            //      .binding = 0,
            //      .stride = sizeof(RectangleVertex),
            //      .inputRate = VK_VERTEX_INPUT_RATE_VERTEX,
            //   });

            //pshadervertexinput->m_attribs.add({ .location = 0, .binding = 0, .format = VK_FORMAT_R32G32B32_SFLOAT, .offset = offsetof(RectangleVertex, pos) });
            //pshadervertexinput->m_attribs.add({ .location = 1, .binding = 0, .format = VK_FORMAT_R32G32B32A32_SFLOAT, .offset = offsetof(RectangleVertex, color) });

            auto pshaderRectangle = createø<::gpu::shader>();

            m_pshaderSourceRectangle = pshaderRectangle;
            //m_pshaderBlendRectangle->m_bDisableDepthTest = true;
            pshaderRectangle->m_bDisableDepthTest = true;
            //m_pshaderRectangle->m_iColorAttachmentCount = 2;
            pshaderRectangle->m_bEnableBlend = false;
            pshaderRectangle->m_etopology = ::gpu::e_topology_triangle_list;
            pshaderRectangle->m_ecullmode = ::gpu::e_cull_mode_none;
            //m_pshaderRectangle->m_bAccumulationEnable = true;

            pcontext->initialize_rectangle_shader(pshaderRectangle);

         }

         pshader = m_pshaderSourceRectangle;

      }
#endif
#if RECTANGLE_SHADER_DEBUG != 1
#if RECTANGLE_SHADER_DEBUG != 2
      else
#endif
      {

         if (!m_pshaderBlendRectangle)
         {

            //auto pshadervertexinput = allocateø::gpu_vulkan::shader_vertex_input();

            //pshadervertexinput->m_bindings.add(
            //   {
            //      .binding = 0,
            //      .stride = sizeof(RectangleVertex),
            //      .inputRate = VK_VERTEX_INPUT_RATE_VERTEX,
            //   });

            //pshadervertexinput->m_attribs.add({ .location = 0, .binding = 0, .format = VK_FORMAT_R32G32B32_SFLOAT, .offset = offsetof(RectangleVertex, pos) });
            //pshadervertexinput->m_attribs.add({ .location = 1, .binding = 0, .format = VK_FORMAT_R32G32B32A32_SFLOAT, .offset = offsetof(RectangleVertex, color) });

            auto pshaderRectangle = createø<::gpu::shader>();

            m_pshaderBlendRectangle = pshaderRectangle;
            //m_pshaderBlendRectangle->m_bDisableDepthTest = true;
            pshaderRectangle->m_bDisableDepthTest = true;
            //m_pshaderRectangle->m_iColorAttachmentCount = 2;
            pshaderRectangle->m_bEnableBlend = true;
            //m_pshaderRectangle->m_bAccumulationEnable = true;
            pshaderRectangle->m_etopology = ::gpu::e_topology_triangle_list;
            pshaderRectangle->m_ecullmode = ::gpu::e_cull_mode_none;
            ///auto pcontext = gpu_context();

            pcontext->initialize_rectangle_shader(pshaderRectangle);

            //::cast < ::gpu_vulkan::device > pgpudevice = pgpucontext->m_pgpudevice;
            //pshaderRectangle->initialize_shader_with_block(
            //   pcontext->m_pgpurenderer,
            //   as_memory_block(g_uaRectangleVertexShader),
            //   //as_memory_block(g_uaAccumulationFragmentShader),
            //   as_memory_block(g_uaRectangleFragmentShader),
            //   { },
            //   m_psetdescriptorlayoutRectangle,
            //   {},
            //   pcontext->input_layout<::graphics3d::sequence2_color>());

         }

         pshader = m_pshaderBlendRectangle;

      }
#endif
   
      return pshader;

   }


   ::gpu::shader * graphics::sequence2_with_uniform_color_shader()
   {

      auto pcontext = gpu_context();

      ::gpu::shader * pshader = nullptr;
#define SEQUENCE2_WITH_UNIFORM_COLOR_SHADER_DEBUG 0

#if GENERIC_SHADER_DEBUG != 2
#if GENERIC_SHADER_DEBUG != 1
      if (m_ealphamode == ::draw2d::e_alpha_mode_set)
#endif
      {


         if (!m_pshaderSourceSequence2WithUniformColor)
         {

            //auto pshadervertexinput = allocateø::gpu_vulkan::shader_vertex_input();

            //pshadervertexinput->m_bindings.add(
            //   {
            //      .binding = 0,
            //      .stride = sizeof(RectangleVertex),
            //      .inputRate = VK_VERTEX_INPUT_RATE_VERTEX,
            //   });

            //pshadervertexinput->m_attribs.add({ .location = 0, .binding = 0, .format = VK_FORMAT_R32G32B32_SFLOAT, .offset = offsetof(RectangleVertex, pos) });
            //pshadervertexinput->m_attribs.add({ .location = 1, .binding = 0, .format = VK_FORMAT_R32G32B32A32_SFLOAT, .offset = offsetof(RectangleVertex, color) });

            auto pshaderSourceSequence2WithUniformColor = createø<::gpu::shader>();

            m_pshaderSourceSequence2WithUniformColor = pshaderSourceSequence2WithUniformColor;
            //pshaderSequence2WithUniformColor->m_bDisableDepthTest = true;
            pshaderSourceSequence2WithUniformColor->m_bDisableDepthTest = true;
            //pshaderSequence2WithUniformColor->m_iColorAttachmentCount = 2;
            pshaderSourceSequence2WithUniformColor->m_bEnableBlend = false;
            pshaderSourceSequence2WithUniformColor->m_etopology = ::gpu::e_topology_triangle_list;
            pshaderSourceSequence2WithUniformColor->m_ecullmode = ::gpu::e_cull_mode_none;
            //pshaderSequence2WithUniformColor->m_bAccumulationEnable = true;

            pshaderSourceSequence2WithUniformColor->m_propertiesPushShared.set_properties(::gpu_properties<::gpu::uniformFragmentColor>());

            pcontext->layout_push_constants(pshaderSourceSequence2WithUniformColor->m_propertiesPushShared, false);

            pcontext->initialize_sequence2_with_uniform_color_shader(pshaderSourceSequence2WithUniformColor);

         }

         pshader = m_pshaderSourceSequence2WithUniformColor;

      }
#endif
#if RECTANGLE_SHADER_DEBUG != 1
#if RECTANGLE_SHADER_DEBUG != 2
      else
#endif
      {

         if (!m_pshaderBlendSequence2WithUniformColor)
         {

            //auto pshadervertexinput = allocateø::gpu_vulkan::shader_vertex_input();

            //pshadervertexinput->m_bindings.add(
            //   {
            //      .binding = 0,
            //      .stride = sizeof(RectangleVertex),
            //      .inputRate = VK_VERTEX_INPUT_RATE_VERTEX,
            //   });

            //pshadervertexinput->m_attribs.add({ .location = 0, .binding = 0, .format = VK_FORMAT_R32G32B32_SFLOAT, .offset = offsetof(RectangleVertex, pos) });
            //pshadervertexinput->m_attribs.add({ .location = 1, .binding = 0, .format = VK_FORMAT_R32G32B32A32_SFLOAT, .offset = offsetof(RectangleVertex, color) });

            auto pshaderBlendSequence2WithUniformColor = createø<::gpu::shader>();

            m_pshaderBlendSequence2WithUniformColor = pshaderBlendSequence2WithUniformColor;
            //m_pshaderBlendRectangle->m_bDisableDepthTest = true;
            pshaderBlendSequence2WithUniformColor->m_bDisableDepthTest = true;
            //m_pshaderRectangle->m_iColorAttachmentCount = 2;
            pshaderBlendSequence2WithUniformColor->m_bEnableBlend = true;
            //m_pshaderRectangle->m_bAccumulationEnable = true;
            pshaderBlendSequence2WithUniformColor->m_etopology = ::gpu::e_topology_triangle_list;
            pshaderBlendSequence2WithUniformColor->m_ecullmode = ::gpu::e_cull_mode_none;
            ///auto pcontext = gpu_context();

            pshaderBlendSequence2WithUniformColor->m_propertiesPushShared.set_properties(::gpu_properties<::gpu::uniformFragmentColor>());

            pcontext->layout_push_constants(pshaderBlendSequence2WithUniformColor->m_propertiesPushShared, false);

            pcontext->initialize_sequence2_with_uniform_color_shader(pshaderBlendSequence2WithUniformColor);

            //::cast < ::gpu_vulkan::device > pgpudevice = pgpucontext->m_pgpudevice;
            //pshaderRectangle->initialize_shader_with_block(
            //   pcontext->m_pgpurenderer,
            //   as_memory_block(g_uaRectangleVertexShader),
            //   //as_memory_block(g_uaAccumulationFragmentShader),
            //   as_memory_block(g_uaRectangleFragmentShader),
            //   { },
            //   m_psetdescriptorlayoutRectangle,
            //   {},
            //   pcontext->input_layout<::graphics3d::sequence2_color>());

         }

         pshader = m_pshaderBlendSequence2WithUniformColor;

      }
#endif

      return pshader;

   }



   ::gpu::shader * graphics::circle_shader()
   {

      auto pcontext = gpu_context();

      ::gpu::shader * pshader = nullptr;
#define CIRCLE_SHADER_DEBUG 0

#if CIRCLE_SHADER_DEBUG != 2
#if CIRCLE_SHADER_DEBUG != 1
      if (m_ealphamode == ::draw2d::e_alpha_mode_set)
#endif
      {


         if (!m_pshaderSourceCircle)
         {

            //auto pshadervertexinput = allocateø::gpu_vulkan::shader_vertex_input();

            //pshadervertexinput->m_bindings.add(
            //   {
            //      .binding = 0,
            //      .stride = sizeof(RectangleVertex),
            //      .inputRate = VK_VERTEX_INPUT_RATE_VERTEX,
            //   });

            //pshadervertexinput->m_attribs.add({ .location = 0, .binding = 0, .format = VK_FORMAT_R32G32B32_SFLOAT, .offset = offsetof(RectangleVertex, pos) });
            //pshadervertexinput->m_attribs.add({ .location = 1, .binding = 0, .format = VK_FORMAT_R32G32B32A32_SFLOAT, .offset = offsetof(RectangleVertex, color) });

            auto pshaderSourceCircle = createø<::gpu::shader>();

            m_pshaderSourceCircle = pshaderSourceCircle;
            //pshaderCircle->m_bDisableDepthTest = true;
            pshaderSourceCircle->m_bDisableDepthTest = true;
            //pshaderCircle->m_iColorAttachmentCount = 2;
            pshaderSourceCircle->m_bEnableBlend = false;
            pshaderSourceCircle->m_etopology = ::gpu::e_topology_triangle_list;
            pshaderSourceCircle->m_ecullmode = ::gpu::e_cull_mode_none;
            //pshaderCircle->m_bAccumulationEnable = true;

            pshaderSourceCircle->m_propertiesPushShared.set_properties(::gpu_properties<::gpu::circle_uniform_set>());

            pcontext->layout_push_constants(pshaderSourceCircle->m_propertiesPushShared, false);

            pcontext->initialize_circle_shader(pshaderSourceCircle);

         }

         pshader = m_pshaderSourceCircle;

      }
#endif
#if RECTANGLE_SHADER_DEBUG != 1
#if RECTANGLE_SHADER_DEBUG != 2
      else
#endif
      {

         if (!m_pshaderBlendCircle)
         {

            //auto pshadervertexinput = allocateø::gpu_vulkan::shader_vertex_input();

            //pshadervertexinput->m_bindings.add(
            //   {
            //      .binding = 0,
            //      .stride = sizeof(RectangleVertex),
            //      .inputRate = VK_VERTEX_INPUT_RATE_VERTEX,
            //   });

            //pshadervertexinput->m_attribs.add({ .location = 0, .binding = 0, .format = VK_FORMAT_R32G32B32_SFLOAT, .offset = offsetof(RectangleVertex, pos) });
            //pshadervertexinput->m_attribs.add({ .location = 1, .binding = 0, .format = VK_FORMAT_R32G32B32A32_SFLOAT, .offset = offsetof(RectangleVertex, color) });

            auto pshaderBlendCircle = createø<::gpu::shader>();

            m_pshaderBlendCircle = pshaderBlendCircle;
            //m_pshaderBlendRectangle->m_bDisableDepthTest = true;
            pshaderBlendCircle->m_bDisableDepthTest = true;
            //m_pshaderRectangle->m_iColorAttachmentCount = 2;
            pshaderBlendCircle->m_bEnableBlend = true;
            //m_pshaderRectangle->m_bAccumulationEnable = true;
            pshaderBlendCircle->m_etopology = ::gpu::e_topology_triangle_list;
            pshaderBlendCircle->m_ecullmode = ::gpu::e_cull_mode_none;
            ///auto pcontext = gpu_context();

            pshaderBlendCircle->m_propertiesPushShared.set_properties(::gpu_properties<::gpu::circle_uniform_set>());

            pcontext->layout_push_constants(pshaderBlendCircle->m_propertiesPushShared, false);

            pcontext->initialize_circle_shader(pshaderBlendCircle);

            //::cast < ::gpu_vulkan::device > pgpudevice = pgpucontext->m_pgpudevice;
            //pshaderRectangle->initialize_shader_with_block(
            //   pcontext->m_pgpurenderer,
            //   as_memory_block(g_uaRectangleVertexShader),
            //   //as_memory_block(g_uaAccumulationFragmentShader),
            //   as_memory_block(g_uaRectangleFragmentShader),
            //   { },
            //   m_psetdescriptorlayoutRectangle,
            //   {},
            //   pcontext->input_layout<::graphics3d::sequence2_color>());

         }

         pshader = m_pshaderBlendCircle;

      }
#endif

      return pshader;

   }


   ::gpu::shader * graphics::_001ImageShader()
   {

      auto pcontext = gpu_context();

      ::gpu::shader * pshader = nullptr;
#define _001IMAGE_SHADER_DEBUG 0

#if _001IMAGE_SHADER_DEBUG != 2
#if _001IMAGE_SHADER_DEBUG != 1
      if (m_ealphamode == ::draw2d::e_alpha_mode_set)
#endif
      {


         if (!m_pshaderSourceImage)
         {

            //auto pshadervertexinput = allocateø::gpu_vulkan::shader_vertex_input();

            //pshadervertexinput->m_bindings.add(
            //   {
            //      .binding = 0,
            //      .stride = sizeof(RectangleVertex),
            //      .inputRate = VK_VERTEX_INPUT_RATE_VERTEX,
            //   });

            //pshadervertexinput->m_attribs.add({ .location = 0, .binding = 0, .format = VK_FORMAT_R32G32B32_SFLOAT, .offset = offsetof(RectangleVertex, pos) });
            //pshadervertexinput->m_attribs.add({ .location = 1, .binding = 0, .format = VK_FORMAT_R32G32B32A32_SFLOAT, .offset = offsetof(RectangleVertex, color) });

            auto pshaderSourceImage = createø<::gpu::shader>();

            m_pshaderSourceImage = pshaderSourceImage;
            //pshaderImage->m_bDisableDepthTest = true;
            pshaderSourceImage->m_bDisableDepthTest = true;
            //pshaderImage->m_iColorAttachmentCount = 2;
            pshaderSourceImage->m_bEnableBlend = false;
            pshaderSourceImage->m_etopology = image_draw_topology();
            pshaderSourceImage->m_ecullmode = ::gpu::e_cull_mode_none;
            //pshaderImage->m_bAccumulationEnable = true;

            auto pbindingSampler = pshaderSourceImage->binding();
            pbindingSampler->m_strUniform = "uTexture";
            pbindingSampler->m_ebinding = ::gpu::e_binding_sampler2d;
            pbindingSampler->m_iTextureUnit = 0;


            pshaderSourceImage->m_propertiesPushShared.set_properties(::gpu_properties<::gpu::quad>());

            pcontext->layout_push_constants(pshaderSourceImage->m_propertiesPushShared, false);

            pcontext->initialize_image_shader(pshaderSourceImage);

         }

         pshader = m_pshaderSourceImage;

      }
#endif
#if RECTANGLE_SHADER_DEBUG != 1
#if RECTANGLE_SHADER_DEBUG != 2
      else
#endif
      {

         if (!m_pshaderBlendImage)
         {

            //auto pshadervertexinput = allocateø::gpu_vulkan::shader_vertex_input();

            //pshadervertexinput->m_bindings.add(
            //   {
            //      .binding = 0,
            //      .stride = sizeof(RectangleVertex),
            //      .inputRate = VK_VERTEX_INPUT_RATE_VERTEX,
            //   });

            //pshadervertexinput->m_attribs.add({ .location = 0, .binding = 0, .format = VK_FORMAT_R32G32B32_SFLOAT, .offset = offsetof(RectangleVertex, pos) });
            //pshadervertexinput->m_attribs.add({ .location = 1, .binding = 0, .format = VK_FORMAT_R32G32B32A32_SFLOAT, .offset = offsetof(RectangleVertex, color) });

            auto pshaderBlendImage = createø<::gpu::shader>();

            m_pshaderBlendImage = pshaderBlendImage;
            //m_pshaderBlendRectangle->m_bDisableDepthTest = true;
            pshaderBlendImage->m_bDisableDepthTest = true;
            //m_pshaderRectangle->m_iColorAttachmentCount = 2;
            pshaderBlendImage->m_bEnableBlend = true;
            //m_pshaderRectangle->m_bAccumulationEnable = true;
            pshaderBlendImage->m_etopology = image_draw_topology();
            pshaderBlendImage->m_ecullmode = ::gpu::e_cull_mode_none;

            auto pbindingSampler = pshaderBlendImage->binding();
            pbindingSampler->m_strUniform = "uTexture";
            pbindingSampler->m_ebinding = ::gpu::e_binding_sampler2d;
            pbindingSampler->m_iTextureUnit = 0;


            pshaderBlendImage->m_propertiesPushShared.set_properties(::gpu_properties<::gpu::quad>());

            pcontext->layout_push_constants(pshaderBlendImage->m_propertiesPushShared, false);

            pcontext->initialize_image_shader(pshaderBlendImage);

            //::cast < ::gpu_vulkan::device > pgpudevice = pgpucontext->m_pgpudevice;
            //pshaderRectangle->initialize_shader_with_block(
            //   pcontext->m_pgpurenderer,
            //   as_memory_block(g_uaRectangleVertexShader),
            //   //as_memory_block(g_uaAccumulationFragmentShader),
            //   as_memory_block(g_uaRectangleFragmentShader),
            //   { },
            //   m_psetdescriptorlayoutRectangle,
            //   {},
            //   pcontext->input_layout<::graphics3d::sequence2_color>());

         }

         pshader = m_pshaderBlendImage;

      }
#endif

      return pshader;

   }


   ::gpu::enum_topology graphics::image_draw_topology() const
   {

      return ::gpu::e_topology_triangle_list;

   }


   ::i32 graphics::image_draw_vertex_count() const
   {

      return 3;

   }


   ::gpu::enum_topology graphics::text_draw_topology() const
   {

      return ::gpu::e_topology_triangle_strip;

   }


   ::i32 graphics::text_draw_vertex_count() const
   {

      return 4;

   }


   ::gpu::command_buffer * graphics::get_gpu_command_buffer()
   {

      if (!m_pgraphicsgraphics
         && m_pgraphicslease
         && m_pgputexturesiteTarget)
      {

         if (!m_pgpucommandbufferGpuGraphics)
         {

            auto pcontext = gpu_context();

            m_pgpucommandbufferGpuGraphics =
               pcontext->_beginSingleTimeCommands(
                  pcontext->m_pgpudevice->graphics_queue(),
                  ::gpu::e_command_buffer_graphics_no_layer);

         }

         return m_pgpucommandbufferGpuGraphics;

      }

      return ::gpu::current_command_buffer();

   }


   void graphics::_fill_quad(const ::f64_point points[4], const ::color::color& color)
   {

      if (m_bTargetRectangleModified)
      {

         defer_on_target_rectangle_update();

      }

      ::gpu::debug_scope debugscopeFillQuad(::gpu::current_command_buffer(),
         "ødebug123 _fill_quad",
         false
      );

      if (::get_task()->payload("debug").as_i32() == 123)
      {

         debugscopeFillQuad.start();

      }

      auto pgpucontext = gpu_context();

      ::gpu::context_lock contextlock(pgpucontext);

      auto pmodelbufferRectangle = model_buffer(::draw2d::e_model_fill_rectangle);

      if (pmodelbufferRectangle->is_new())
      {

         pmodelbufferRectangle->sequence2_color_create_rectangle(pgpucontext);

      }

      ::block_array < ::f64_point, 4 > quad;

      quad.add(points[0]);
      quad.add(points[1]);
      quad.add(points[2]);
      quad.add(points[3]);

      __transform(quad);

      context_matrix(e_transform_context_geometry).transform(quad);

      pmodelbufferRectangle->sequence2_color_set_rectangle(
         quad.data(),
         color);

      ::gpu::shader * pshader = rectangle_shader();

      auto pcommandbuffer = get_gpu_command_buffer();

      set_gpu_shader(pcommandbuffer, pshader);

      pcommandbuffer->draw(pmodelbufferRectangle);

      pgpucontext->defer_unbind(pcommandbuffer, pshader);

   }


   void graphics::fill_rectangle(const ::f64_rectangle& rectangle, const ::color::color& color)
   {

      auto r = rectangle;

      ::f64_point points[4] =
      {
         {r.top_left()},
         {r.top_right()},
         {r.bottom_right()},
         {r.bottom_left()}
      };

      _fill_quad(points, color);

   }


   void graphics::line(::f64 x1, ::f64 y1, ::f64 x2, ::f64 y2, ::draw2d::pen* pdraw2dpen)
   {

      if (m_bTargetRectangleModified)
      {

         defer_on_target_rectangle_update();

      }

      auto pcontext = gpu_context();

      auto prenderer = pcontext->m_pgpurenderer;

      ::gpu::context_lock contextlock(pcontext);

      //__USES_TRANSFORM(pcontext);

      auto pshader = rectangle_shader();

//      ::f32 g_z = 0.0f; // Assuming z is 0 for 2D rendering, adjust as needed

      ::f64_point points1[2];

      points1[0].x = x1;
      points1[0].y = y1;
      points1[1].x = x2;
      points1[1].y = y2;

      __transform(points1[0]);
      __transform(points1[1]);

      //auto size = pcontext->size();

      //::geometry2d::matrix m;
      //m.translate(0.5, -0.5);
      //m.scale(2.0 / size.cx, 2.0 / size.cy);
      //m.translate(-1.0, -1.0);

      ::f64_point_array pointa;

      ::f64_point pointPen(pdraw2dpen->m_dWidth * draw2d_domain()->get_density(), pdraw2dpen->m_dWidth * draw2d_domain()->get_density());

      ::draw2d::make_line_triangles_cap_butt_square(
         pointa,
         points1[0],
         points1[1],
         pointPen);

      context_matrix(e_transform_context_geometry).transform(pointa);

      auto color = m_pdraw2dpen->m_color;

      ::f32 fA = color.f32_opacity();
      ::f32 fR = color.f32_red() * fA;
      ::f32 fG = color.f32_green() * fA;
      ::f32 fB = color.f32_blue() * fA;

      ::array<::graphics3d::sequence2_color> quadVertices;
      for (auto& point : pointa)
         quadVertices.add({ {(::f32)point.x, (::f32)point.y}, {fR, fG, fB, fA} });

      auto pmodelbuffer = model_buffer(::draw2d::e_model_line);

      if (pmodelbuffer->is_new())
      {

         pmodelbuffer->initialize_gpu_context_object(pcontext);

         pmodelbuffer->create_vertexes< ::graphics3d::sequence2_color>(6, true);

      }

      pmodelbuffer->set_vertexes(quadVertices);


      ::gpu::debug_scope debugscopeLine(::gpu::current_command_buffer(),
         "ødebug line:" + pmodelbuffer->m_strDebugString,
         false
      );

      if (pmodelbuffer->m_strDebugString.has_character())
      {

         debugscopeLine.start();

      }

      //auto pcommandbuffer = prenderer->getCurrentCommandBuffer2(::gpu::current_layer());
      auto pcommandbuffer = get_gpu_command_buffer();
      //;
      //;
      //auto ptextureTarget = prenderer->m_pgpurendertarget->current_texture(::gpu::current_layer());

      set_gpu_shader(pcommandbuffer, pshader);

      //pcommandbuffer->set_model(pmodelbuffer);

      pcommandbuffer->draw(pmodelbuffer);

      pmodelbuffer->unbind(pcommandbuffer);

      pcontext->defer_unbind(pcommandbuffer, pshader);

      m_pointTarget.x = x2;
      m_pointTarget.y = y2;
   }


   
   ::f64_size graphics::_get_text_extent(const ::scoped_string& scopedstr)
   {

      auto pcontext = gpu_context();

      ::gpu::context_lock contextlock(pcontext);

      //return{};

      //if(lpszString.is_empty())
      //   return i32_size(0, 0);
      set(m_pwritetextfont);

      ::pointer<::write_text::font>pwritetextfont = m_pwritetextfont;

      ::pointer <::typeface::face> pface = get_face(pwritetextfont);

      //glBindVertexArray(pwritetextfont->m_VAO);

   // iterate through all characters
      ::string strChar;
      ::string str(scopedstr);
      auto psz = str.c_str();

      ::f32 x = 0.0f;
      ::f32 y = 0.0f;
      //glEnable(GL_CULL_FACE);
      //glEnable(GL_BLEND);
      //glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
      //::i32 xpos = 0;
      //::i32 ypos = 0;
      while (next_unicode_character(strChar, psz))
      {

         auto& ch = pface->get_character(strChar);

         //::f32 xpos = x + ch.Bearing.x * scale;
         //::f32 ypos = y - (ch.Size.y - ch.Bearing.y) * scale;

         //::f32 w = (::f32) ch.Size.x;
         ::f32 h = (::f32)ch.Size.y;
         y = maximum(h, y);
         //// update VBO for each character
         // render glyph texture over quad
         if (ch.m_memory.size() > 0)
         {

            // ch.m_ppixmap = m_pgpurenderer->m_pgpucontext->create_gpu_pixmap({ ch.Size.x, ch.Size.y });
            //
            // //ch.m_ppixmap->initialize_gpu_pixmap(m_pgpurenderer, { ch.Size.x, ch.Size.y });
            //
            // if (::is_set(p))
            // {
            //
            //    ch.m_ppixmap->set_pixels(p);
            //
            // }

            /* ::graphics3d::sequence2_uv vertexes[6] = {
                 {{xpos,     ypos + h},  { 0.0f, 0.0f } },
             { {xpos,     ypos    },     {  0.0f, 1.0f }},
                 {{xpos + w, ypos    },  {     1.0f, 1.0f }},
                 {{xpos,     ypos + h},  { 0.0f, 0.0f }},
                 {{xpos + w, ypos    },  {     1.0f, 1.0f }},
                 {{xpos + w, ypos + h},  { 1.0f, 0.0f }}
             };

             auto pmodelbuffer = m_poolmodelbufferCharacter.get();

             if (pmodelbuffer->is_null())
             {

                pmodelbuffer->create_vertex_buffer < ::graphics3d::sequence2_uv>(6);

             }

             pmodelbuffer->sequence2_uv_set_vertex(vertexes, 6)*/

             //glBindTexture(GL_TEXTURE_2D, ch.TextureID);
          //// update content of VBO memory
          //glBindBuffer(GL_ARRAY_BUFFER, pwritetextfont->m_VBO);
          //glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(vertexes), vertexes); // be sure to use glBufferSubData and not glBufferData

          //auto pcommandbuffer = gpu_context()->m_pgpurenderer->getCurrentCommandBuffer2(::gpu::current_layer());

          //pcommandbuffer->

          //pcommandbuffer->draw(ch.m_ppixmap);

          //ch.m_ppixmap;
          //glBindBuffer(GL_ARRAY_BUFFER, 0);
          //// render quad
          //glDrawArrays(GL_TRIANGLES, 0, 6);
          // now advance cursors for next glyph (note that advance is number of 1/64 pixels)
            x += ch.Advance; // bitshift by 6 to get value in pixels (2^6 = 64 (divide amount of 1/64th pixels by 64 to get amount of pixels))

         }

      }

      pcontext->defer_end_upload_command_buffer();

      return i32_size(x, y);

      //wstring wstr = lpszString;

      //character_count iRange = 0;
      //character_count i = 0;
      //character_count iLen;
      //const ::scoped_string & scopedstr = lpszString;
      //while(i < iIndex)
      //{
      //   iLen = ::str::get_utf8_char(scopedstr).length();
      //   iRange++;
      //   i += iLen;
      //   unicode_increment(psz);
      //   if(scopedstr == nullptr)
      //      break;
      //   if(*psz == '\0')
      //      break;
      //}

      //set(m_pwritetextfont);

      //::pointer<font>pwritetextfont = m_pwritetextfont;

      //::i32_size s = { 0 };

      //::GetTextExtentPointW(pwritetextfont->m_hdcFont, wstr, wstr.get_length(), &s);

      //return s;

   }


   void graphics::get_text_metrics(::write_text::text_metric* pmetrics)
   {

      set(m_pwritetextfont);

      ::pointer<::write_text::font>pwritetextfont = m_pwritetextfont;

      ::pointer <::typeface::face> pface = get_face(pwritetextfont);

      pface->get_text_metric(pmetrics);

   }


   ::typeface::face* graphics::get_face(::write_text::font* pwritetextfont)
   {


      ::cast < gpu::draw2d>pdraw2d = draw2d();

      auto pface = pdraw2d->_get_face(pwritetextfont, draw2d_domain());

      // if (!pface->m_pgpurenderer)
      // {
      //
      //    auto prenderer = gpu_context()->m_pgpurenderer;
      //
      //    pface->initialize_gpu_buffer(prenderer);
      //
      // }
      //
      return pface;

   }


   void graphics::text_out(::f64 x, ::f64 yParam, const ::scoped_string& scopedstr)
   {

      if (m_bTargetRectangleModified)
      {

         defer_on_target_rectangle_update();

      }

      //return;

      //text_out_2025_06(x, yParam, scopedstr);

      //::gpu::graphics::text_out(x, yParam, scopedstr);

      auto pcontext = gpu_context();

      //__USES_TRANSFORM(pcontext);

      ::gpu::context_lock contextlock(pcontext);

      //return;
      // activate corresponding render state	

      if (!m_pgpushaderTextOut)
      {

         constructø(m_pgpushaderTextOut);

         auto pcontext = gpu_context();

         m_pgpushaderTextOut->m_bEnableBlend = true;
         m_pgpushaderTextOut->m_bDisableDepthTest = true;
         // m_pgpushaderTextOut->binding(0, 0).set();
         // m_pgpushaderTextOut->m_bindingSampler.m_strUniform = "text";
         m_pgpushaderTextOut->m_etopology = text_draw_topology();
         m_pgpushaderTextOut->m_ecullmode = ::gpu::e_cull_mode_none;
         // m_pgpushaderTextOut->m_bindingSampler.set(0);
         m_pgpushaderTextOut->m_iPushConstants = 1;

         auto pbindingSampler = m_pgpushaderTextOut->binding();
         pbindingSampler->m_strUniform = "text";
         pbindingSampler->m_ebinding = ::gpu::e_binding_sampler2d;
         pbindingSampler->m_iTextureUnit = 0;

         // pcontext->white_to_color_sampler_shader_setup(m_pgpushaderTextOut);

         m_pgpushaderTextOut->m_propertiesPushShared.set_properties(
            ::gpu_properties<::gpu::quad_texcoords_textColor>());
         pcontext->layout_push_constants(m_pgpushaderTextOut->m_propertiesPushShared, false);

         m_pgpushaderTextOut->initialize_shader_with_block(
            pcontext->m_pgpurenderer, pcontext->white_to_color_sampler_vert(),
            pcontext->white_to_color_sampler_frag() //, {::gpu::shader::e_descriptor_set_slot_local}, {} //,
                                                                                                      //,
            // pcontext->input_layout<::graphics3d::sequence2_uv>()
         );

      }

      //pcontext->defer_bind(m_pgpushaderTextOut);

      //auto pcommandbuffer = pcontext->m_pgpurenderer->getCurrentCommandBuffer2(::gpu::current_layer());

      auto pcommandbuffer = get_gpu_command_buffer();

      //auto ptextureTarget = pcontext->m_pgpurenderer->m_pgpurendertarget->current_texture(::gpu::current_layer());

      set_gpu_shader(pcommandbuffer, m_pgpushaderTextOut);


      ::string strMessage;

      ::string str(scopedstr);

      strMessage.formatf("bound text out shader '%s'", str.c_str());
      ::gpu::debug_scope debugscopeBoundTextOutShader(pcommandbuffer, strMessage);
      //pcontext->gpu_debug_message(strMessage);

      // Text can be drawn before a caller selects a brush (for example after
      // a frame resize). Use the default foreground color in that state.
      if (!m_pdraw2dbrush)
      {

         set_solid_color(::color::black);

      }

      auto color = m_pdraw2dbrush->m_color;
      //shader.use();
      ::cast<::gpu::shader>pshader = m_pgpushaderTextOut;
      ::floating_sequence4 vec4TextColor{ __expand_f32_pre_rgba(color) };
      pshader->set_sequence4("textColor", vec4TextColor);
      // glUniform3f(glGetUniformLocation(shader.ID, "textColor"), color.x, color.y, color.z);
      //pshader->setup_sampler_and_texture("text", 0);
      //auto pcontext = gpu_context();
      // auto size = pcontext->size();
      // floating_matrix4 projection = glm::ortho(
      //    0.0f,
      //    static_cast<::f32>(size.width()),
      //    static_cast<::f32>(size.height()),
      //    0.0f);
      //pshader->push_properties();
      set(m_pwritetextfont);

      ::pointer<::write_text::font>pwritetextfont = m_pwritetextfont;

      auto pgpuface = get_face(pwritetextfont);
      ::cast < ::typeface::face>pface = pgpuface;

      //pcontext->set_topic_texture(0);


      //glEnable(GL_BLEND);
      //glBlendFunc(GL_ONE, GL_ONE_MINUS_SRC_ALPHA);

      //glDisable(GL_DEPTH_TEST);
      //glDepthMask(GL_FALSE);

      //glBindVertexArray(pface->m_FaceVAO);
      //::opengl::check_error("");
      //auto pcommandbuffer = pcontext->m_pgpurenderer->getCurrentCommandBuffer2(::gpu::current_layer());

      if (!m_pmodelbufferTextOutDummy)
      {

         m_pmodelbufferTextOutDummy = createø < ::gpu::model_buffer >();

         m_pmodelbufferTextOutDummy->initialize_dummy_model(
            pcontext,
            text_draw_vertex_count());

      }
      
      //pface->box_model_buffer()->bind(pcommandbuffer);

      // iterate through all characters
      ::string strChar;

      //if (str == "hello_multiverse")
      //{

      //   warning() << "hello_multiverse";

      //}

      auto psz = str.c_str();

      //if (str == "Options")
      //{

      //   warning() << "draw_text: " << str;

      //}
      //::f32 scale;
      //if (pwritetextfont->m_fontsize.eunit() == e_unit_point)
      //{
      //   scale = pwritetextfont->m_fontsize.as_f32() / FONT_POINT_DENOMINATOR;
      //}
      //else
      //{
      //   scale = pwritetextfont->m_fontsize.as_f32() / FONT_PIXEL_DENOMINATOR;
      //}
      //auto y = m_pgpucontextCompositor->m_rectangle.height() - yParam - pface->m_iPixelSize;
      auto y = yParam;


      ::i32_point point(x, y);
      ::i32 Δx = 0;
      //auto pcontext = gpu_context();

      //point.y = pcontext->height() - point.y - pface->m_iPixelSize;

      //pcontext->set_cull_face(::gpu::e_cull_mode_back);
      pcontext->set_cull_face(::gpu::e_cull_mode_none);

      //::gpu::texture* pgputexture = nullptr;
      ::gpu::pixmap* ppixmap = nullptr;

      //auto pcommandbuffer = gpu_context()->m_pgpurenderer->getCurrentCommandBuffer2(::gpu::current_layer());

      //pcommandbuffer->set_primitive_topology_triangle_strip();

      pcommandbuffer->set_model2(m_pmodelbufferTextOutDummy);

      //glEnable(GL_BLEND);
      //glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
      while (next_unicode_character(strChar, psz))
      {

         auto& ch = pface->get_character(strChar);
         //::f32 h2 = (::f32)(ch.Size.y - ch.Bearing.y);
         ::f32 xpos = (::f32) (point.x + Δx + ch.Bearing.x);
         //::f32 ypos = (::f32) (point.y + h2);
         ::f32 ypos = (::f32) (point.y);

         ::f32 sizex = (::f32) ch.Size.x;
         ::f32 sizey = (::f32) ch.Size.y;
         // update VBO for each character
         // render glyph texture over quad

         if (sizex > 0 && sizey > 0)
         {

            auto ppixmapFetch = ch.get_gpu_pixmap(gpu_context()->m_pgpurenderer);

            if (ppixmapFetch
            && ppixmapFetch->m_pgputexturesite->gpu_texture()
            && ppixmapFetch->m_bPixelsReadyForSampling
            && ppixmapFetch->m_pgputexturesite->gpu_texture()->is_in_shader_sampling_state())
            {
               // A cache miss above may allocate or upload an atlas texture.
               // Reassert the image destination afterwards: texture upload is
               // allowed to alter backend binding state, while this graphics
               // can be drawing into a nested image render target.
               set_gpu_shader(pcommandbuffer, m_pgpushaderTextOut);

               //if (pmodelbuffer->is_new())
               //{

               //   pmodelbuffer->initialize_gpu_context_object(pcontext);

               //   pmodelbuffer->bind(pcommandbuffer);

               //   pmodelbuffer->create_vertexes < ::graphics3d::sequence2_uv>(6, true);

               //   pmodelbuffer->unbind(pcommandbuffer);

               //   //pmodelbuffer->defer_set_input_layout(m_pgpushaderTextOut->m_pinputlayout);

               //}

               //pmodelbuffer->set_vertex_array(vertexes, 6);
               //ppixmap = ppixmap;

               //if (pshader->m_pgputextureBound != ppixmap->m_pgputexture)
               //{

               // pgputexture = ppixmap->m_pgputexture;

               ppixmap = ppixmapFetch;

               pcommandbuffer->set_source(ppixmap);
               //      pshader->bind_source(pcommandbuffer, ppixmap);
               ///   pshader->on_before_draw(pcommandbuffer);

               //}

               //pshader->set_matrix4("projection", projection);

               {

                  ::f64 l = (::f64) (xpos);
                  ::f64 t = (::f64) (ypos + ch.aHeight2);
                  ::f64 r = (::f64) (xpos + sizex);
                  ::f64 b = (::f64) (t + sizey);

                  ::f64_point p1(l, t);
                  ::f64_point p2(r, b);

                  __transform(p1);
                  __transform(p2);

                  context_matrix(e_transform_context_text).transform(p1);
                  context_matrix(e_transform_context_text).transform(p2);

                  ::floating_sequence4 quad(p1.x, p1.y, p2.x, p2.y
                     );


                  pshader->set_sequence4("quad", quad);

               }

               {

                  auto size = ppixmap->m_pgputexturesite->size();

                  auto w = (::f32)(size.width());
                  auto h = (::f32)(size.height());

                  ::f32_rectangle rectangle = ppixmap->m_rectangle;

                  ::f32 l = rectangle.left / w;
                  ::f32 t = rectangle.top / h;
                  ::f32 r = rectangle.right / w;
                  ::f32 b = rectangle.bottom / h;

                  ::floating_sequence4 texcoords(l, t, r, b);

                  pshader->set_sequence4("texcoords", texcoords);

               }

               pshader->push_properties(pcommandbuffer);

               //glBindTexture(GL_TEXTURE_2D, ch.TextureID);
               //::opengl::check_error("");
               //// update content of VBO memory
               //::i32 iVbo = pface->m_FaceVBO;
               //glBindBuffer(GL_ARRAY_BUFFER, iVbo);
               //::opengl::check_error("");
               //glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(vertexes), vertexes); // be sure to use glBufferSubData and not glBufferData
               //::opengl::check_error("");
               //glBindBuffer(GL_ARRAY_BUFFER, 0);
               //::opengl::check_error("");
               // render quad
               //
               //

               //pcommandbuffer->draw(ch.m_ppixmap);

               //pmodelbuffer->bind(pcommandbuffer);

               auto w = ppixmap->m_rectangle.width();

               auto h = ppixmap->m_rectangle.height();

               strMessage.formatf("::i8 bound '%s' (%d, %d)%s", strChar.c_str(), w, h, pshader->m_strPushConstantsDebugging.c_str());

               ::gpu::debug_scope debugscope(pcommandbuffer, strMessage);

               //pcontext->gpu_debug_message(strMessage);

               //pmodelbuffer->m_pbufferVertex->bind();



               /* ::array < ::graphics3d::sequence2_uv > vertexes = {
                 {{xpos,     ypos + h},{   l, t }},
                 {{xpos,     ypos   }, {   l, b }},
                 {{xpos + w, ypos   }, {   r, b }},
                 {{xpos,     ypos + h},{   l, t }},
                 {{xpos + w, ypos   }, {   r, b }},
                 {{xpos + w, ypos + h},{   r, t} }
                };*/


               //pmodelbuffer->_set_vertexes(vertexes);

               m_pmodelbufferTextOutDummy->m_bNew = false;
               pcommandbuffer->draw(m_pmodelbufferTextOutDummy);

               //pmodelbuffer->unbind(pcommandbuffer);

               //glDrawArrays(GL_TRIANGLES, 0, 6);
               //::opengl::check_error("");
               // now advance cursors for next glyph (note that advance is number of 1/64 pixels)

            }
            else
            {

               // Vulkan atlas uploads are committed at the frame boundary.
               // The offscreen text cache must retry after that upload rather
               // than permanently caching this resource-preparation pass.
               payload("gpu_text_out_has_pending_resources") = true;

            }

         }

         Δx += ch.Advance; // bitshift by 6 to get value in pixels (2^6 = 64 (divide amount of 1/64th pixels by 64 to get amount of pixels))

      }

      if (m_pmodelbufferTextOutDummy)
      {

         m_pmodelbufferTextOutDummy->unbind(pcommandbuffer);

      }

      if (ppixmap)
      {

         ppixmap->unbind_texture(pshader);

      }

      //glBindVertexArray(0);
      //::opengl::check_error("");


      //glBindTexture(GL_TEXTURE_2D, 0);
      //::opengl::check_error("");
      //glDisable(GL_CULL_FACE);
      //::opengl::check_error("");

      pcontext->set_cull_face(::gpu::e_cull_mode_none);
      
      pcontext->defer_unbind(pcommandbuffer, m_pgpushaderTextOut);

   }


   void graphics::defer_set_size(const ::i32_size &size) 
   {

      //gpu_context()->set_size(size);
   
   }


} // namespace gpu



