// Created by camilo on 2026-08-03 17:37 <3ThomasBorregaardSørensen!! Mummi!! Bilbo!!
#include "platform.h"
#include "bred_approach.h"
#include "context.h"
#include "context_lock.h"
#include "device.h"
#include "frame.h"
#include "frame_ephemeral.h"
#include "frame_storage.h"
#include "layer.h"
#include "renderer.h"
#include "render_target.h"
#include "texture.h"
#include "window_attachment.h"
#include "aura/graphics/draw2d/frame.h"
#include "aura/graphics/graphics/graphics.h"
#include "aura/windowing/window.h"
#include "bred/graphics3d/engine_instance.h"
#include <atomic>


#ifdef WINDOWS_DESKTOP
#include <dwmapi.h>
#pragma comment(lib, "Dwmapi.lib")
#endif


namespace gpu
{


   window_attachment::window_attachment()
   {

      m_iCurrentImage = 0;

   }


   window_attachment::~window_attachment()
   {


   }


   void window_attachment::initialize_gpu_window_attachment(::acme::windowing::window * pacmewindowingwindow)
   {

      ::apex::gpu::window_attachment::initialize_gpu_window_attachment(pacmewindowingwindow);

      // GPU contexts resolve their window attachment through the Aura
      // windowing::window associated with this Acme window. Publish this
      // attachment before creating the window context, whose initialization
      // can immediately perform that lookup.
      ::cast < ::windowing::window > pwindow = pacmewindowingwindow;

      if (!pwindow)
      {

         throw ::exception(error_wrong_state);

      }

      information() << "GPU window attachment initialize: this="
         << static_cast<void *>(this)
         << " acmeWindow=" << static_cast<void *>(pacmewindowingwindow)
         << " auraWindow=" << static_cast<void *>(pwindow.operator->())
         << " interaction=" << static_cast<void *>(pacmewindowingwindow->m_pacmeuserinteraction);

      pwindow->m_papexgpuwindowattachment = this;

      if (platform_application()->use_gpu_swap_chain())
      {
         //::direct2d::get() -> d2d1_factory1()->CreateHwndRenderTarget(rendertargetproperties,
           // hwndrendertargetproperties)
      }

      if (platform_application()->is_using_gpu())
      {

         auto pgpuapproach = platform_application()->get_gpu_approach();

         //pgpuapproach->gpu_on_create_window(pwindow);

         ::string strType;

         strType = ::type(pacmewindowingwindow->m_pacmeuserinteraction).name();

         const_char_pointer pszType = strType.c_str();

         information("gpu::approach::gpu_on_create_window for type {}", pszType);
         
         ::cast < ::windowing::window > pwindow = pacmewindowingwindow;

         auto pgpudevice = pgpuapproach->get_gpu_device(pwindow->draw2d_domain());

         m_pgpucontextWindow = pgpudevice->allocate_gpu_context();

         m_pgpucontextWindow->m_etype = ::gpu::context::e_type_window;

         ::gpu::enum_output eoutput = ::gpu::e_output_none;

         auto sizeWindow = pacmewindowingwindow->m_sizeWindow;
         (void) sizeWindow;

         auto rectangleTarget = pacmewindowingwindow->get_window_rectangle();

         auto pointTarget = rectangleTarget.origin();

         auto size = rectangleTarget.size();

         auto sizeRaw = pacmewindowingwindow->get_raw_buffer_size();

         m_pgpucontextWindow->m_sizeRaw = sizeRaw;

         m_pgpucontextWindow->m_puserinteractionTopic = pacmewindowingwindow->m_pacmeuserinteraction;

         ::gpu::enum_scene escene = ::gpu::e_scene_2d;

         if (platform_application()->use_gpu_swap_chain())
         {

            eoutput = ::gpu::e_output_swap_chain;

            m_pgpucontextWindow->create_window_gpu_context(pgpudevice, eoutput, escene, pacmewindowingwindow, nullptr, {}, pointTarget, size, sizeRaw);

         }
         else
         {

            eoutput = ::gpu::e_output_draw2d_bitmap;

            m_pgpucontextWindow->create_gpu_context(pgpudevice, eoutput, escene, pacmewindowingwindow, nullptr, {}, pointTarget, size, sizeRaw);

         }

         //::cast<::gpu_opengl::approach> papproach = m_papplication->get_gpu_approach();
         //_gpu_on_create_window(pacmewindowingwindow);
         //::draw2d_gpu::draw2d::on_create_window(pwindowParam);


         //void approach::_gpu_on_create_window(::acme::windowing::window * pwindowParam)
         //{

            #if defined(WINDOWS_DESKTOP) && !defined(__REACTOS__)



            auto hwnd= ::as_HWND(pacmewindowingwindow->operating_system_window());

            //auto pHWND = pwin32window->_HWND();

            //opengl_on_create_window(hwnd, (HINSTANCE) ::system()->m_hinstanceThis);

            DWM_BLURBEHIND bb = { 0 };
            HRGN hRgn = CreateRectRgn(0, 0, -1, -1);
            bb.dwFlags = DWM_BB_ENABLE | DWM_BB_BLURREGION;
            bb.hRgnBlur = hRgn;
            bb.fEnable = TRUE;
            DwmEnableBlurBehindWindow((HWND)hwnd, &bb);
            ::DeleteObject(hRgn);

            #endif

//         }

         //::cast < ::windowing_win32::window > pwindow = pwindowParam;

         // auto hwnd = pwindow->m_hwnd;

         // HRGN hRgn = CreateRectRgn(0, 0, -1, -1);
         // bb.dwFlags = DWM_BB_ENABLE | DWM_BB_BLURREGION;
         // bb.hRgnBlur = hRgn;
         // bb.fEnable = TRUE;
         // DwmEnableBlurBehindWindow(hwnd, &bb);


      }

   }



   void window_attachment::initialize_offscreen_frame(::gpu::context * pcontext)
   {

      m_pgpucontextOffscreen = pcontext;
      m_iFrameCount = 1;
      defer_create_synchronization();

   }


   ::gpu::context * window_attachment::window_context()
   {

      return m_pgpucontextWindow;

      //if(!m_pgpucontextMainWindow)
      //{

      //   ::cast < ::user::interaction > puserinteractionMain = m_pacmeuserinteractionMain;

      //   auto pwindowMain = puserinteractionMain->window();

      //   m_pgpucontextMainWindow = create_window_context(pwindowMain);

      //}

      //return m_pgpucontextMainWindow;

   }


   ::gpu::context * window_attachment::draw2d_context()
   {

      if (!m_pgpucontextDraw2d)
      {

         constructø(m_pgpucontextDraw2d);

         m_pgpucontextDraw2d->m_etype = ::gpu::context::e_type_draw2d;

         m_pgpucontextDraw2d->m_eoutput = ::gpu::e_output_gpu_buffer;

         m_pgpucontextDraw2d->m_pgpudevice = m_pgpucontextWindow->m_pgpudevice;

         auto pacmeuserinteractionWindow = m_pgpucontextWindow->m_puserinteractionTopic;

         ::cast < ::user::interaction > puserinteraction = pacmeuserinteractionWindow;

         m_pgpucontextDraw2d->m_puserinteractionTopic = puserinteraction;

         if (!m_pgpucontextDraw2d->m_itask
            && puserinteraction->m_pacmewindowingwindow)
         {

            //m_pgpucontextDraw2d->branch_synchronously();

            //m_pgpucontextDraw2d->sendø() << [this, puserinteraction]()
              // {

                  auto pinteraction = (::user::interaction *)puserinteraction.m_p;

                  auto eoutput = m_pgpucontextDraw2d->m_eoutput;
                  (void) eoutput;

                  auto pwindow = pinteraction->window();

                  auto rectangleTarget = pwindow->get_window_rectangle();

                  auto pointTarget = rectangleTarget.origin();

                  auto size = rectangleTarget.size();

                  ::i32_rectangle rectangleSource(rectangleTarget.size());

                  auto sizeRaw = pwindow->get_raw_buffer_size();

                  //                  m_pgpucontextMainDraw2d->create_draw2d_context(
                  m_pgpucontextDraw2d->create_draw2d_gpu_context(
m_pgpucontextWindow->m_pgpudevice,
pwindow->draw2d_domain(),
nullptr,
{},
pointTarget,
size,
sizeRaw
);

                  //m_pgpucontextMainDraw2d->initialize_gpu_context(
                  //   this,
                  //   eoutput,
                  //   pwindow,
                  //   size
                  //);

               //};

         }

      }

      return m_pgpucontextDraw2d;

   }


   ::pointer<::gpu::context> window_attachment::create_work_context()
   {

      auto pgpucontext = createø<::gpu::context>();

      pgpucontext->m_etype = ::gpu::context::e_type_generic;

      pgpucontext->m_eoutput = ::gpu::e_output_none;

      pgpucontext->m_escene = ::gpu::e_scene_3d;

      pgpucontext->m_pgpudevice = m_pgpucontextWindow->m_pgpudevice;

      auto pacmeuserinteractionMain = platform_application()->main_acme_user_interaction();

      ::cast<::user::interaction> puserinteraction = pacmeuserinteractionMain;

      if (!pgpucontext->m_itask && puserinteraction->m_pacmewindowingwindow)
      {

         pgpucontext->branch_synchronously();

         pgpucontext->sendø() << [this, puserinteraction, pgpucontext]()
            {

               auto pinteraction = (::user::interaction *)puserinteraction.m_p;

               auto eoutput = pgpucontext->m_eoutput;

               auto escene = pgpucontext->m_escene;

               auto pwindow = pinteraction->window();

               auto rectangleTarget = pwindow->get_window_rectangle();

               ::i32_point pointTarget(rectangleTarget.origin());

               ::i32_size size(rectangleTarget.size());

               auto sizeRaw = pwindow->get_raw_buffer_size();

               pgpucontext->create_gpu_context(m_pgpucontextWindow->m_pgpudevice, eoutput, escene, pwindow, nullptr, {}, pointTarget, size, sizeRaw);

            };

      }

      return pgpucontext;

   }


   ::gpu::context * window_attachment::work_context()
   {

      if (!m_pgpucontextWork)
      {

         m_pgpucontextWork = create_work_context();

      }

      return m_pgpucontextWork;

   }

   ::gpu::frame * window_attachment::current_frame()
   {

      _synchronous_lock lock(this->synchronization());

      auto iFrameIndex = get_frame_index3();

      auto & pframe = m_framea.atø(iFrameIndex);

      if (defer_construct_newø(pframe))
      {

         pframe->initialize_gpu_frame();

      }

      return pframe;


   }


   void window_attachment::register_frame_context(::gpu::context * pcontext, ::gpu::layer * player)
   {

      _synchronous_lock lock(this->synchronization());

      m_postframecontextregistry.register_context(pcontext, player);

   }


   void window_attachment::dispatch_post_frame_contexts()
   {

      post_frame_context_registry_t::entry_array entrya;
      ::pointer<::gpu::context> pcontextMain;

      {

         _synchronous_lock lock(this->synchronization());

         entrya = m_postframecontextregistry.take_entries();
         pcontextMain = m_pgpucontextWindow;

      }

      post_frame_context_registry_t::dispatch(
         std::move(entrya),
         pcontextMain,
         []()
         {

            return ::pointer<::gpu::layer>(::gpu::current_layer());

         },
         [](const ::pointer<::gpu::layer> & player)
         {

            ::gpu::set_current_layer(player);

         },
         [](const ::pointer<::gpu::context> & pcontext)
         {

            pcontext->on_end_frame();

         });

   }


   frame_storage * window_attachment::current_frame_storage()
   {

      return m_framestoragea.atø(m_iCurrentFrame3);

   }


   ::gpu::frame_ephemeral * window_attachment::current_frame_ephemeral()
   {

      return m_frameephemerala.atø(m_iCurrentFrame3);

   }




   void window_attachment::on_start_frame()
   {

   }


   void window_attachment::on_end_frame()
   {

      {

         _synchronous_lock synchronouslock(this->synchronization(), DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);

         auto procedureaOnTopFrameEnd = ::transfer(m_procedureaOnTopFrameEnd);

         for (auto & procedure : procedureaOnTopFrameEnd)
         {

            procedure();
         }
      }

      auto pframestorage = current_frame_storage();

      if (::is_set(pframestorage))
      {

         try
         {

            pframestorage->on_end_frame();

         }
         catch (...)
         {

         }

      }

      if (m_timeLast5s.elapsed() > 5_s)
      {

         m_timeLast5s.Now();

         if (m_pgpucontextWindow)
         {

            platform_application()->post(
               [this]()
               {
                     m_pgpucontextWindow->m_pgpudevice->manage_retired_objects();
               });

         }

      }

   }


   void window_attachment::start_stacking_layers()
   {

      m_iLayerCount = 0;

   }


   layer * window_attachment::create_gpu_layer(renderer * pgpurenderer)
   {

      m_iLayer = m_iLayerCount;
      m_iLayerCount++;

      defer_construct_newø(m_pgpulayera);

      auto & player = m_pgpulayera->element_at_grow(m_iLayer);

      int occurrence = 0;
      for (int i = 0; i < m_iLayer; ++i)
      {
         const auto & previous = (*m_pgpulayera)[i];
         if (previous && previous->m_pgpurenderer == pgpurenderer)
            ++occurrence;
      }

      player = m_rendererlayercache.acquire(pgpurenderer, occurrence, [this]()
      {
         ::pointer<::gpu::layer> playerNew;
         constructø(playerNew);
         return playerNew;
      });

      auto iFrameIndex = get_frame_index3();

      player->initialize_gpu_layer(pgpurenderer, iFrameIndex, m_iLayer);

      pgpurenderer->defer_update_renderer();

      //if (pgpurenderer->m_pgpurendertarget)
      //{

      //   player->m_pgputextureSource = pgpurenderer->m_pgpurendertarget->current_texture();

      //}

      return player;

   }


   void window_attachment::layer_end()
   {

      auto & layera = *m_pgpulayera;

      auto & player = layera[m_iLayer];

      player->layer_end();
      //player->take_snapshot();

      //return pgpulayer->texture()->m_pgpurenderer->m_pgpucontext->rectangle();

   }


   layer * window_attachment::current_layer()
   {

      if (m_iLayer < 0 || m_iLayer >= m_pgpulayera->get_count())
      {

         throw ::exception(error_wrong_state);

      }

      auto & layera = *m_pgpulayera;

      auto & player = layera[m_iLayer];

      return player;

   }


   void window_attachment::do_output(::gpu::texture_site * pgputexturesite)
   {

      if (platform_application()->use_gpu_swap_chain())
      {

         ::cast<gpu::render_target> pgpurendertarget = m_pgpucontextWindow->output_render_target();

         pgpurendertarget->do_output(pgputexturesite);

      }
      else
      {

         //constructø(m_pgputextureOutput);

         //m_pgputextureOutput->initialize_texture()

      }


   }


   void window_attachment::present()
   {

      auto pgpucontext = this->window_context();

      //if (pgpuwindowattachment->window_context() == m_pgpucontext)
      //{

         //auto eoutput = pgpuwindowattachment->window_context()->m_eoutput;

            //      if (bClosingLayer)
         //::pointer_array<::gpu::semaphore> semaphoreaReady;
         //::array<::gpu::enum_pipeline_stage> epipelinestageaReady;
         //if (pgpuwindowattachment->window_context() == m_pgpucontext)
         //{

           // auto prendererBackBuffer = pgpuwindowattachment->draw2d_context()->m_pgpurenderer;

            //auto pgpulayer = ::gpu::current_layer();
            // prendererBackBuffer->frame_prefix();
            //
            // prendererBackBuffer->frame_prefix();
            // on_new_frame();


               //{

         ::gpu::context_lock contextlock(pgpucontext);

         //auto pgpuwindowattachment = ::gpu::window_attachment::get(m_pgpucontext);



         //auto prendertargetBackBuffer = prendererBackBuffer->render_target();

         auto prendertarget = render_target();

         if (!prendertarget)
         {

            static std::atomic_bool s_bLoggedMissingRenderTarget = false;

            if (!s_bLoggedMissingRenderTarget.exchange(true))
            {

               information("gpu::window_attachment::present skipped: compositor render target is not attached yet");

            }

            return;

         }

         //auto ptextureBackBuffer = prendertarget->do_render(semaphoreaReady,
           // epipelinestageaReady);
         auto ptextureBackBuffer = prendertarget->do_render();

         if (!ptextureBackBuffer)
         {

            information("gpu::window_attachment::present skipped: compositor render target returned no texture");

            return;

         }



         //pgpuwindowattachment->do_output(ptextureBackBuffer, semaphoreaReady, epipelinestageaReady);
         do_output(ptextureBackBuffer);

   }


   ::gpu::render_target * window_attachment::render_target()
   {

      return m_pgpurendertargetRender;

   }


   void window_attachment::set_render_target(::gpu::render_target * pgpurendertarget)
   {

      m_pgpurendertargetRender = pgpurendertarget;

   }


   void window_attachment::start_frame()
   {

      {

         _synchronous_lock lock(this->synchronization());

         m_postframecontextregistry.clear();

      }

      start_stacking_layers();

      m_iFrameSerial2++;

      if (m_pgpucontextWindow)
      {

         m_pgpucontextWindow->on_new_frame();

      }
      else if (m_pgpucontextOffscreen)
      {

         m_pgpucontextOffscreen->on_new_frame();

      }

         // m_iCurrentFrame3 = (m_iCurrentFrame3 + 1) % iFrameCount;

         auto & pframestorage = m_framestoragea.atø(m_iCurrentFrame3);

         if (!pframestorage)
         {

            constructø(pframestorage);

            ::gpu::device * pgpudevice = nullptr;

            if (m_pgpucontextWindow)
            {

               pgpudevice = m_pgpucontextWindow->m_pgpudevice;

            }
            else if (m_pgpucontextOffscreen)
            {

               pgpudevice = m_pgpucontextOffscreen->m_pgpudevice;

            }
            else if (m_pgraphics3dengineinstance)
            {

               pgpudevice = m_pgraphics3dengineinstance->gpu_context()->m_pgpudevice;

            }

            pframestorage->initialize_gpu_frame_storage(pgpudevice);

         }

         pframestorage->m_iBuffer = 0;

         pframestorage->m_iBufferOffset = 0;

         auto & pframeephemeral = m_frameephemerala.atø(m_iCurrentFrame3);

         constructø(pframeephemeral);

      //}

      _synchronous_lock lock(this->synchronization());

      auto pframe = current_frame();

      pframe->start_frame();

   }




   


   pool_group * window_attachment::frame_pool_group(::i32 iFrameIndex)
   {

      auto & ppoolgroupFrame = m_poolgroupaFrame.element_at_grow(iFrameIndex);

      defer_construct_newø(ppoolgroupFrame);

      ppoolgroupFrame->m_pallocator = this;

      return ppoolgroupFrame;

   }


   ::pointer_array<::particle > * window_attachment::frame_particle_array(::i32 iFrameIndex)
   {

      auto & pparticleaFrame = m_particleaFrame.element_at_grow(iFrameIndex);

      if (!pparticleaFrame)
      {

         construct_newø(pparticleaFrame);

      }

      return pparticleaFrame;

   }



   ::gpu::layer * window_attachment::get_previous_layer(::gpu::layer * pgpulayer)
   {

      if (!m_pgpulayera)
      {

         return nullptr;

      }

      auto iFind = m_pgpulayera->find_first(pgpulayer);

      if (iFind <= 0)
      {

         return nullptr;

      }

      for (::i32 i = (::i32)iFind - 1; i >= 0; i--)
      {

         if (m_pgpulayera->element_at(i)->m_pgpurenderer == pgpulayer->m_pgpurenderer)
         {

            return m_pgpulayera->element_at(i);

         }

      }

      return nullptr;

   }



   void window_attachment::end_frame()
   {

      static std::atomic_bool s_bLoggedFirstEndFrame = false;

      if (!s_bLoggedFirstEndFrame.exchange(true))
      {

         informationf("gpu::window_attachment first end_frame attachment=%p context=%p offscreen=%d swap_chain=%d",
            this, m_pgpucontextWindow.m_p, m_pgpucontextOffscreen != nullptr,
            platform_application() ? platform_application()->use_gpu_swap_chain() : false);

      }

      on_end_frame();

      {

         _synchronous_lock lock(this->synchronization());

         auto pframe = current_frame();

         pframe->end_frame();

      }

      dispatch_post_frame_contexts();


      // auto pgpuwindowattachment = ::gpu::window_attachment::get(m_pgpucontext);

      //pgpuwindowattachment->present();

      if (!m_pgpucontextOffscreen && platform_application()->use_gpu_swap_chain())
      {

         present();

      }


   }


   window_attachment * window_attachment::get(::gpu::render_target * pgpurendertarget)
   {

      if (::is_null(pgpurendertarget))
      {

         return nullptr;

      }

      auto pgpurenderer = pgpurendertarget->m_pgpurenderer;

      if (::is_null(pgpurenderer))
      {

         return nullptr;

      }

      return ::gpu::window_attachment::get(pgpurenderer);

   }


   window_attachment * window_attachment::get(::gpu::renderer * pgpurenderer)
   {

      if (::is_null(pgpurenderer))
      {

         return nullptr;

      }

      auto pgpucontext = pgpurenderer->m_pgpucontext;

      if (::is_null(pgpucontext))
      {

         return nullptr;

      }

      return ::gpu::window_attachment::get(pgpucontext);

   }


   window_attachment * window_attachment::get(::gpu::context * pgpucontext)
   {

      if (::is_null(pgpucontext))
      {

         return nullptr;

      }

      if (pgpucontext->m_pgpuwindowattachmentOffscreen)
      {

         return pgpucontext->m_pgpuwindowattachmentOffscreen;

      }

      auto pacmeuserinteractionAffinity = pgpucontext->m_puserinteractionTopic;

      if (::is_null(pacmeuserinteractionAffinity))
      {

         return nullptr;

      }

      return ::gpu::window_attachment::get(pacmeuserinteractionAffinity);

   }


   ::gpu::window_attachment * window_attachment::get(::acme::user::interaction * pacmeuserinteraction)
   {

      if (::is_null(pacmeuserinteraction))
      {

         return nullptr;

      }

      auto pacmewindowingwindow = pacmeuserinteraction->acme_windowing_window();

      if (::is_null(pacmewindowingwindow))
      {

         return nullptr;

      }

      return ::gpu::window_attachment::get(pacmewindowingwindow);

   }


   ::gpu::window_attachment * window_attachment::get(::draw2d::frame * pdraw2dframe)
   {

      if (::is_null(pdraw2dframe))
      {

         return nullptr;

      }

      auto puserinteractionAffinity = pdraw2dframe->m_puserinteractionAffinity;

      if (!puserinteractionAffinity)
      {

         return nullptr;

      }

      return ::gpu::window_attachment::get(puserinteractionAffinity);

   }


   ::gpu::window_attachment * window_attachment::get(::acme::windowing::window * pacmewindowingwindow)
   {

      if (::is_null(pacmewindowingwindow))
      {

         return nullptr;

      }

      ::cast < ::windowing::window > pwindow = pacmewindowingwindow;

      if (!pwindow)
      {

         std::printf("GPU window attachment lookup cannot cast Acme window to Aura window: acmeWindow=%p\n",
            static_cast<void *>(pacmewindowingwindow));
         std::fflush(stdout);

         return nullptr;

      }

      ::cast< ::gpu::window_attachment > pgpuwindowattachment = pwindow->m_papexgpuwindowattachment;

      if (!pgpuwindowattachment)
      {

         std::printf("GPU window attachment lookup found no attachment: acmeWindow=%p auraWindow=%p\n",
            static_cast<void *>(pacmewindowingwindow),
            static_cast<void *>(pwindow.operator->()));
         std::fflush(stdout);

         return nullptr;

      }

      return pgpuwindowattachment;

   }


} // namespace draw2d_direct2d



