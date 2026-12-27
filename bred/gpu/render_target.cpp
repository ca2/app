// Created by camilo on 2025-06-12 12:38 <3ThomasBorregaardSørensen!!
#include "platform.h"
#include "command_buffer.h"
#include "context.h"
#include "device.h"
#include "frame.h"
#include "layer.h"
#include "renderer.h"
//#include "layer_state.h"
#include "render_target.h"
#include "semaphore.h"
#include "texture.h"
#include "texture_site.h"
#include "texture_synchronization.h"
#include "acme/platform/application.h"
#include "bred/gpu/context_lock.h"
#include "bred/gpu/window_attachment.h"


#include <assert.h>
#include "swap_chain.h"

namespace gpu
{


   interlocked_count g_iGpuRenderTarget;


   render_target::render_target()
   {

      m_iGpuRenderTarget = ++g_iGpuRenderTarget;

      m_bRenderTargetInit = false;
      m_bBackBuffer = false;
      m_bWithDepth = false;

   }


   render_target::~render_target()
   {


   }


   void render_target::on_new_frame()
   {



   }


   ::gpu::texture_site * render_target::do_render()
   {


      // auto iFrameIndex = prendertargetBackBuffer->get_frame_index();

      //ptextureBackBuffer = prendertargetBackBuffer->current_texture(pgpulayer);
      auto ptextureBackBuffer = this->current_texture(nullptr, true);
      //
      // for (auto player : layera)
      // {
      //
      //    if (pgpulayer->getCurrentCommandBuffer4())
      //    {
      //
      //       pgpulayer->getCurrentCommandBuffer4()->wait_commands_to_execute();
      //
      //    }
      //
      // }

      auto pgpuwindowattachment = ::gpu::window_attachment::get(m_pgpurenderer);

      auto iFrameIndex =
         pgpuwindowattachment->get_frame_index3();


      //{

         ::pointer_array<::gpu::layer> gpulayera;

         auto pgpulayera2 = pgpuwindowattachment->m_pgpulayera;

         if (pgpulayera2)
         {

            auto iLayerCount = minimum(
               (::collection::count) pgpuwindowattachment->m_iLayerCount,
               pgpulayera2->get_count());

            for (::collection::index iLayer = 0; iLayer < iLayerCount; iLayer++)
            {

               auto pgpulayer = pgpulayera2->element_at(iLayer);

               if (pgpulayer
                  && pgpulayer->m_iGpuLayerFrameIndex == iFrameIndex
                  && pgpulayer->m_bIncludeInFrameComposition)
               {

                  gpulayera.add(pgpulayer);

               }

            }

            auto timeStart = ::time::now();

            while (timeStart.elapsed() < 5_s)
            {

               bool bAnyFailed = false;

               for (auto pgpulayer : gpulayera)
               {

                  if (!pgpulayer->finished_manual_reset_happening()->_wait(0_s))
                  {

                     bAnyFailed = true;

                     break;

                  }

               }

               if (!bAnyFailed)
               {

                  break;

               }

               preempt(1_ms);

            }

            auto fMilliseconds = timeStart.elapsed().floating_millisecond();

            information("it took {} ms waiting for layers to finish drawing", fMilliseconds);

         }

         if (gpulayera.has_element())
         {

            //::pointer_array<::gpu::semaphore> semaphoreaMergeLayersReady;
            //::array<::gpu::enum_pipeline_stage> epipelinestageaMergeLayersReady;

            //texture * ptextureBackBuffer = nullptr;



         // ::i32 iLayer = 0;
         //
         // for (auto player: layera)
         // {
         //
         //    if (iLayer == 2)
         //    {
         //       // information("What happened to the 3D Layer?");
         //    }
         //
         //
         //    //::cast<::gpu_opengl::texture> ptextureSrc = pgpulayer->texture();
         //
         //    auto pgpufence = pgpulayer->m_pgpufence;
         //
         //    if (::is_set(pgpufence))
         //    {
         //
         //       pgpufence->wait_gpu_fence();
         //
         //    }
         //
         //    // m_pshaderBlend3->bind_source(nullptr, ptextureSrc, 0);
         //    iLayer++;
         // }

         //::gpu::context_lock contextlock(this);

         auto pqueueGraphics = m_pgpurenderer->m_pgpucontext->m_pgpudevice->graphics_queue();

         auto pgpucommandbuffer = m_pgpurenderer->m_pgpucontext->beginSingleTimeCommands(pqueueGraphics);

         auto iFrame2 = (::i32) pgpuwindowattachment->m_iCurrentFrame3;

         pgpucommandbuffer->m_iCommandBufferFrameIndex2 = iFrame2;
         //auto pgpucommandbuffer = m_pgpucontext->m_pgpurenderer->getCurrentCommandBuffer2(::gpu::current_layer());

         //m_pgpucontext->begin_render();

         m_pgpurenderer->m_pgpucontext->merge_layers(pgpucommandbuffer, ptextureBackBuffer, &gpulayera);

         //if (defer_constructø(m_pgpucontext->m_gpusemaphoreaMergeLayersReady.atø(iFrameIndex)))
         //{

         //   m_pgpucontext->m_gpusemaphoreaMergeLayersReady[iFrameIndex]->initialize_gpu_semaphore(
         //      m_pgpucontext);
         //}

         //semaphoreaMergeLayersReady.add(m_pgpucontext->m_gpusemaphoreaMergeLayersReady[iFrameIndex]);

         if (ptextureBackBuffer->gpu_texture()->synchronization())
         {

            auto pgpusemaphoreRenderFinished = ptextureBackBuffer->gpu_texture()->synchronization()->m_pgpusemaphoreRenderFinished;

            if (pgpusemaphoreRenderFinished)
            {

               pgpucommandbuffer->m_semaphoreaSignal.add_unique(pgpusemaphoreRenderFinished);

               //if (semaphoreaReady.add_unique(pgpusemaphoreRenderFinished))
               //{
               //
               //   epipelinestageaReady.add(::gpu::e_pipeline_stage_fragment_shader_bit);
               //
               //}

            }

         }

         pgpucommandbuffer.commit();

         //pgpucommandbuffer->m_semaphoreaSignal.append_unique(semaphoreaReady);

         //m_pgpurenderer->m_pgpucontext->endSingleTimeCommands(pgpucommandbuffer);

         //                 m_pgpucontext->m_pgpurenderer->

         //m_pgpucontext->end_render(pgpucommandbuffer);
      //}
      }

      //::cast<swap_chain> pswapchain = m_pgpucontext->get_swap_chain();

      //if (!pswapchain->m_bSwapChainInitialized)
      //{

      //   pswapchain->initialize_gpu_swap_chain(prendererBackBuffer);
      //}

      //::cast<gpu::render_target> pgpurendertarget = pswapchain;

      //if (pgpurendertarget)
      //{

      //   if (!pgpurendertarget->m_pgpurenderer)
      //   {

      //      pgpurendertarget->initialize_render_target(this, m_pgpucontext->size(), nullptr);
      //   }
      //}

      // for (auto player : *playera)
      // {
      //
      //    if (pgpulayer->getCurrentCommandBuffer4())
      //    {
      //
      //       pgpulayer->getCurrentCommandBuffer4()->wait_commands_to_execute();
      //
      //    }
      //
      // }

      // #if !defined(__APPLE__)

      if (pgpuwindowattachment->m_pgpucontextWindow == m_pgpurenderer->m_pgpucontext)
      {

         information("we are in the renderer of the context that owns the swap chain????");

      }
      else
      {

         information("we aren't in the renderer of the context that owns the swap chain????");

      }

      return ptextureBackBuffer;

   }




   void render_target::do_output(::gpu::texture_site * pgputexture)
   {



   }


   ::pointer_array < ::gpu::texture_site >* render_target::texturea2()
   {

      if (!m_ptexturesitea)
      {

         auto iFrameCount = m_pgpurenderer->m_iDefaultFrameCount;

         defer_construct_newø(m_ptexturesitea);

         m_ptexturesitea->set_size(iFrameCount);

      }

      return m_ptexturesitea;

   }

     
   ::gpu::texture_site *render_target::texture(::collection::index i) 
   {

      auto &texturesitea = *this->texturea2();

      auto &ptexturesite = texturesitea[i];

      if (!ptexturesite)
      {

         defer_construct_newø(ptexturesite);

         defer_constructø(ptexturesite->m_pgputextureSite);

      }

      auto pgpucontext = m_pgpurenderer->m_pgpucontext;
      auto bMultisample = pgpucontext->platform_application()->m_gpu.m_bMultisample2.is_set();
      auto iRequestedSampleCount = bMultisample
         ? pgpucontext->platform_application()->m_gpu.m_iSampleCount
         : 1;

      auto sizeRaw = pgpucontext->m_sizeRaw;

      if (!sizeRaw.is_empty()
         && (ptexturesite->m_pgputextureSite->raw_size() != sizeRaw
            || ptexturesite->m_pgputextureSite->m_bMultisample != bMultisample
            || ptexturesite->m_pgputextureSite->m_iSampleCount != iRequestedSampleCount))
      {

         create_render_target_image(ptexturesite->m_pgputextureSite);

         //::gpu::texture_attributes textureattributes(::i32_rectangle{m_size});

         //::gpu::texture_flags textureflags;

         // on_create_render_target_texture(textureattributes, textureflags);

         //// ptexture->m_pgpurendertarget = this;

         // textureflags.m_bWithDepth = m_bWithDepth;

         // ptexture->initialize_texture(m_pgpurenderer->m_pgpucontext, textureattributes, textureflags);
      }

      ptexturesite->m_pgputextureSite->m_textureattributes.m_size = m_pgpurenderer->m_pgpucontext->size();
      ptexturesite->m_pointInput = m_pgpurenderer->m_pgpucontext->input_origin();
      ptexturesite->m_pointOutput = m_pgpurenderer->m_pgpucontext->output_origin();

      return ptexturesite;

   }


   ::gpu::texture *render_target::depth_texture(::collection::index i)
   {

      return nullptr;

   }



   //::pointer_array < ::gpu::texture >* render_target::depth_texturea2()
   //{

   //   return m_ptextureaDepth;

   //}


   void render_target::initialize_render_target(::gpu::renderer* pgpurenderer, const ::i32_size& size, ::pointer <::gpu::render_target>previous)
   {

      set_fail_flag();
      m_bRenderTargetInit = false;
      m_pgpurenderer = pgpurenderer;
      m_size = size;
      m_prendertargetOld = previous;

   }


   void render_target::init()
   {

      if (m_size.is_empty())
      {

         return;

      }

      if (m_bRenderTargetInit)
      {

         return;

      }

      ::gpu::context_lock contextlock(m_pgpurenderer->m_pgpucontext);

      m_bRenderTargetInit = true;

      //if (!m_ptexturea)
      //{

      //   create_images();

      //}

      //if (!m_bBackBuffer)
      //{

      //   restart_frame_counter();

      //}

      if (m_pgpurenderer->m_pgpucontext->m_escene == ::gpu::e_scene_3d)
      {

         m_bWithDepth = true;

      }

      on_init();

      set_ok_flag();

   }



   //void render_target::create_images()
   //{

   //   if (m_ptexturea && m_ptexturea->has_element())
   //   {

   //      return;

   //   }

   //   defer_construct_newø(m_ptexturea);

   //   m_ptexturea->set_size(m_pgpurenderer->m_iDefaultFrameCount);

   //   auto pcontext = m_pgpurenderer->m_pgpucontext;

   //   for (::i32 i = 0; i < m_ptexturea->size(); i++)
   //   {

   //      auto& ptexture = m_ptexturea->element_at(i);

   //      defer_constructø(ptexture);

   //      ptexture->initialize_image_texture(
   //         m_pgpurenderer,
   //         pcontext->m_rectangle, false);

   //   }


   //}


   //void render_target::restart_frame_counter()
   //{

   //   if (m_pgpurenderer->m_pgpucontext->m_pgpudevice->get_frame_count() > 1)
   //   {

   //      m_pgpurenderer->m_pgpucontext->m_pgpudevice->restart_frame_counter();

   //      //m_pgpurenderer->m_prenderstate->on_happening(e_happening_reset_frame_counter);

   //   }

   //}


//   ::i32 render_target::get_frame_index()
//   {
//
//      if (m_pgpurenderer->m_pgpucontext->m_iOverrideFrame >= 0)
//      {
//
//         return m_pgpurenderer->m_pgpucontext->m_iOverrideFrame;
//
//      }
//
//      if (get_frame_count() > 1)
//      {
//         
//#ifdef _DEBUG
//
//         auto iFrameSerial2 = m_pgpurenderer->m_pgpucontext->m_pgpudevice->m_iFrameSerial2;
//
//         auto iCurrentFrame3 = m_pgpurenderer->m_pgpucontext->m_pgpudevice->m_iCurrentFrame3;
//
//         auto egpuframestate = m_pgpurenderer->m_prenderstate->m_egpuframestate;
//
//         assert(
//            iFrameSerial2 >= 0 
//            && iCurrentFrame3 >= 0 
//            && egpuframestate != e_gpu_frame_state_initial
//            && "Cannot get frame index when frame not in progress");
//
//#endif
//         return (::i32)m_pgpurenderer->m_pgpucontext->m_pgpudevice->m_iCurrentFrame3;
//
//      }
//      else
//      {
//
//         return 0;
//
//      }
//
//   }
//
//
//   ::i32 render_target::get_frame_count()
//   {
//
//      if (m_pgpurenderer->m_pgpucontext->m_eoutput ==::gpu:: e_output_swap_chain)
//      {
//         return m_pgpurenderer->m_pgpucontext->get_swap_chain()->swap_chain_frame_count();
//      }
//
//      return (::i32)texturea2()->size();
//
//   }





   void render_target::on_init()
   {

      //create_images();

   }


   void render_target::on_resize(const ::i32_size& size)
   {

      if (m_size == size)
      {

         return;

      }

      m_size = size;

      //create_images();

   }


   //void render_target::create_images()
   //{

   //   auto iFrameCount = m_pgpurenderer->m_iDefaultFrameCount;

   //   defer_construct_newø(m_ptexturea);

   //   m_ptexturea->set_size(iFrameCount);

   //   auto& texturea = *this->texturea();

   //   for (auto& ptexture : texturea)
   //   {

   //      defer_constructø(ptexture);

   //      if (ptexture->size() != m_size && !m_size.is_empty())
   //      {

   //         ::gpu::texture_attributes textureattributes(::i32_rectangle{m_size});

   //         ::gpu::texture_flags textureflags;

   //         on_create_render_target_texture(textureattributes, textureflags);

   //         //ptexture->m_pgpurendertarget = this;

   //         textureflags.m_bWithDepth =m_bWithDepth;

   //         ptexture->initialize_texture(m_pgpurenderer->m_pgpucontext, textureattributes, textureflags);

   //      }

   //   }

   //}


   void render_target::on_create_render_target_texture(::gpu::texture_attributes &textureattributes,
                                                       ::gpu::texture_flags &textureflags)
   {

      textureflags.m_bRenderTarget = true;

   }


   ::i32 render_target::imageCount() 
   {
      
      return (::i32) m_ptexturesitea->size(); 
   
   }


   ::i32 render_target::width() 
   {
      
      return m_size.cx; 
   
   }


   ::i32 render_target::height() 
   {
      
      return m_size.cy; 
   
   }


   void render_target::create_render_target_image(::gpu::texture *pgputexture)
   {

      auto size = m_pgpurenderer->m_pgpucontext->size();

      auto sizeRaw = m_pgpurenderer->m_pgpucontext->m_sizeRaw;

      auto escene = m_pgpurenderer->m_pgpucontext->m_escene;

      ::gpu::texture_attributes textureattributes(size);

      ::gpu::texture_flags textureflags;

      textureflags.m_bRenderTarget = true;

      textureflags.m_bTransferTarget = true;

      textureflags.m_bTransferSource = true;

      textureattributes.m_sizeRaw = sizeRaw;

      textureflags.m_bWithDepth =
         escene == ::gpu::e_scene_3d;
      //   m_pgpurenderer->m_pgpucontext->m_pgpucompositor != nullptr;

      auto bMultisample =
         m_pgpurenderer->m_pgpucontext->platform_application()->m_gpu.m_bMultisample2;

      auto iRequestedSampleCount = bMultisample
         ? m_pgpurenderer->m_pgpucontext->platform_application()->m_gpu.m_iSampleCount
         : 1;

      if (bMultisample && iRequestedSampleCount < 2)
      {

         throw ::exception(
            error_bad_argument,
            "Application MSAA requires a sample count of at least 2.");

      }

      pgputexture->m_iSampleCount = iRequestedSampleCount;
      pgputexture->m_bMultisample = bMultisample;

      pgputexture->create_texture(m_pgpurenderer->m_pgpucontext, textureattributes, textureflags);

      pgputexture->m_textureattributes.m_size = m_pgpurenderer->m_pgpucontext->size();
      //pgputexture->m_rectangleSource = m_pgpurenderer->m_pgpucontext->source_placement();
      //pgputexture->m_rectangleTarget = m_pgpurenderer->m_pgpucontext->target_placement();


   }


   texture_site * render_target::current_texture(::gpu::layer* pgpulayer, bool bRenderTarget)
   {

      if (::is_set(pgpulayer))
      {

         return pgpulayer->texture(bRenderTarget);

      }

      auto pgpucontext = m_pgpurenderer->m_pgpucontext;

      //auto etype = pgpucontext->m_etype;

      auto pgpuwindowattachment = ::gpu::window_attachment::get(m_pgpurenderer);

      ::i32 iFrameIndex = pgpuwindowattachment->get_frame_index3();
      
      //auto size = m_ptexturea->size();

      auto ptexture = this->texture(iFrameIndex);

      return ptexture;

   }


   texture* render_target::current_depth_texture(::gpu::layer * pgpulayer)
   {

      if (::is_set(pgpulayer))
      {

         auto ptexturesite = pgpulayer->texture(true);

         if (ptexturesite.nok())
         {

            throw ::exception(error_wrong_state, "No source texture in layer");

         }

         auto ptextureDepth = ptexturesite->gpu_texture()->get_depth_texture();

         if(!ptextureDepth)
         {
          
            throw ::exception(error_wrong_state, "No depth texture in source texture");

         }

         return ptextureDepth;

      }

      auto pgpucontext = m_pgpurenderer->m_pgpucontext;

      //auto etype = pgpucontext->m_etype;

      auto pgpuwindowattachment = ::gpu::window_attachment::get(m_pgpurenderer);

      ::i32 iFrameIndex = pgpuwindowattachment->get_frame_index3();

      //auto size = m_ptexturea->size();

      auto ptexturesite = m_ptexturesitea->element_at(iFrameIndex);

      if (ptexturesite.nok())
      {

         throw ::exception(error_wrong_state, "No source texture in layer");

      }

      auto ptextureDepth = ptexturesite->gpu_texture()->get_depth_texture();

      //if (!ptextureDepth)
      //{

      //   throw ::exception(error_wrong_state, "No depth texture in source texture");

      //}

      return ptextureDepth;

   }


   void render_target::on_before_begin_draw_frame(::gpu::graphics* pdraw2dgraphics)
   {


   }


   void render_target::on_after_end_draw_frame(::gpu::graphics* pdraw2dgraphics)
   {


   }




   //void render_target::on_end_render(::gpu::frame* pgpurender)
   //{



   //}


   //void render_target::on_new_frame()
   //{

   //   auto iFrameCount = get_frame_count();

   //   m_iFrameSerial2++;

   //   m_iCurrentFrame2 = (m_iCurrentFrame2 + 1) % iFrameCount;

   //}




} // namespace gpu



