#include "platform.h"
#include "binding.h"
#include "block.h"
#include "bred_approach.h"
#include "buffer.h"
#include "context.h"
#include "debug_scope.h"
#include "device.h"
#include "fence.h"
#include "graphics_context.h"
#include "guard.h"
#include "input_layout.h"
#include "memory_buffer.h"
#include "model_buffer.h"
#include "queue.h"
#include "render.h"
#include "renderable.h"
#include "renderer.h"
//#include "layer_state.h"
#include "render_target.h"
#include "layer.h"
#include "swap_chain.h"
#include "texture.h"
#include "texture_site.h"
#include "types.h"
#include "acme/exception/interface_only.h"
#include "acme/parallelization/synchronous_lock.h"
#include "aura/platform/application.h"
#include "aura/platform/system.h"
#include "aura/graphics/image/image.h"
#include "acme/filesystem/filesystem/file_context.h"
#include "aura/windowing/window.h"
#include "aura/graphics/image/context.h"
#include "aura/user/user/interaction_thread.h"
#include "acme/windowing/windowing.h"
#include "bred/gpu/command_buffer.h"
#include "bred/gpu/context_lock.h"
#include "bred/gpu/window_attachment.h"
#include "bred/gpu/graphics.h"
#include "bred/platform/timer.h"
#include "bred/graphics3d/engine_instance.h"
#include "bred/graphics3d/immersion_layer.h"
#include <atomic>
#include "bred/graphics3d/renderable.h"
#include "bred/graphics3d/scene_base.h"
#include "bred/graphics3d/types.h"
#include "ibl/_.h"


struct rgba_from_b_g_push_constants
{

   ::i32 mipLevel;
};


DECLARE_GPU_PROPERTIES(CLASS_DECL_BRED, rgba_from_b_g_push_constants);


namespace gpu
{


   viewport_scissor_restore::viewport_scissor_restore()
   {

   }
   viewport_scissor_restore::~viewport_scissor_restore()
   {
   }


   void viewport_scissor_restore::initialize(
      ::gpu::command_buffer * pgpucommandbuffer)
   {

   }


   interlocked_count g_iGpuContext;

   //extern thread_local device *t_pgpudevice;

   context::context()
   {

      m_bInNonOwnedLease = false;

      m_iGpuContext = ++g_iGpuContext;
      // m_pdraw2dgraphics = nullptr;

      m_eoutput = ::gpu::e_output_none;

      m_etype = e_type_undefined;

      m_escene = e_scene_none;

      m_bCreated = false;

   }


   context::~context() {}


   void context::draw() {}


   void context::prepare_for_gpu_read()
   {

      // swap_buffers();
   }


   //void context::start_drawing() {}


   void context::global_transform() {}


   void context::render() {}


   void context::set_bitmap_1(::image::image *pimage) {}


   // void context::swap_buffers()
   //{

   //   ::cast < swap_chain > pswapchain = m_pgpurenderer->m_pgpurendertarget;

   //   if (pswapchain)
   //   {

   //      pswapchain->present();

   //   }

   //}


   //void context::create_window_gpu_context(::gpu::device* pgpudevice, const ::gpu::enum_output& eoutput, const ::gpu::enum_scene& escene, ::acme::windowing::window* pwindow, const ::i32_size& size)
   //{


   //   m_etype = ::gpu::context::e_type_window;

   //   //::cast<device> pgpudevice = m_pgpudevice;

   //   //if (::is_null(pgpudevice))
   //   //{

   //   //   throw ::exception(error_null_pointer);
   //   //}

   //   //_create_window_buffer(pwindow);
   //}


   //void context::_create_window_buffer(::windowing::window *pwindow) {}


   void context::create_cpu_buffer(const ::i32_size &size)
   {

      if (size.is_empty())
      {

         return;

      }

      sendø()<<
         [this, size]()
         {

            ::cast<device> pgpudevice = m_pgpudevice;

            if (::is_null(pgpudevice))
            {

               throw ::exception(error_null_pointer);

            }

            defer_constructø(m_pbuffer);

            m_pbuffer->initialize_buffer(this);

            m_pbuffer->set_size(size);

            //throw todo;

            _create_cpu_buffer(size);

            m_bCreated = true;

         };

   }


   //void context::defer_create_window_context(::acme::windowing::window *pwindow)
   //{

   //   //send(
   //     // [this, pwindow]()
   //      //{
   //   _defer_create_window_context(pwindow);

   //   auto pswapchain = get_swap_chain();

   //   if (!pswapchain->m_bSwapChainInitialized)
   //   {

   //      pswapchain->initialize_swap_chain_window(this, pwindow);

   //   }

      //throw todo;

      //_create_cpu_buffer21(pwindow->get_window_rectangle().size());
   //   throw todo;

   //   _create_cpu_buffer21(pwindow->get_window_rectangle().size());

   //   m_bCreated = true;

   //   //});

   //}


   void context::_create_cpu_buffer(const ::i32_size &size) {}


   //void context::_defer_create_window_context(::acme::windowing::window *pwindow) {}


   void context::resize_cpu_buffer(const ::i32_size &size)
   {

      send(
         [this, size]()
         {

            if (!m_pbuffer)
            {

               return create_cpu_buffer(size);

            }

            _synchronous_lock synchronouslock(m_pbuffer->synchronization(), DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);

            m_pbuffer->set_size(size);

         });

   }


   //::pointer<::graphics::context> context::create_graphics_context()
   //{

   //   auto pgraphicscontext = create_newø<::gpu::graphics_context>();

   //   pgraphicscontext->m_pgpucontext = this;

   //   return pgraphicscontext;

   //}




   void context::send(const ::procedure & procedure)
   {

      if (m_bInNonOwnedLease)
      {

         procedure();

         return;

      }

      ::procedure procedureForward = [this, procedure]()
      {

         //_synchronous_lock(this->synchronization());

         //defer_make_current();

         procedure();

      };

      // rear_guard rearguard(this);

      if (procedure.timeout().is_set())
      {

         procedureForward.set_timeout(procedure.timeout());

      }

      if (m_eoutput == e_output_swap_chain)
      {

       //  m_pacmewindowingwindowWindowSurface->_user_send(procedure);
         m_puserinteractionTopic->main_send(procedure);

      }
      else
      {

         ::thread::send(procedureForward);

      }

   }


   // void context::_post(const ::procedure& procedure)
   //{

   //   //throw ::error_not_supported;

   //   ////auto procedureForward = [this, procedure]()
   //   ////   {

   //   ////      _synchronous_lock(this->synchronization());

   //   ////      procedure();


   //   ////   };

   //   ::thread::_post(procedureForward);

   //}


   ::gpu::texture_site *context::current_target_texture(::gpu::layer * pgpulayer)
   {

      auto pgpuwindowattachment = ::gpu::window_attachment::get(this);

      if (pgpuwindowattachment && pgpuwindowattachment->m_pgraphics3dengineinstance)
      {

         auto pinstance = pgpuwindowattachment->m_pgraphics3dengineinstance;

         //return pinstance->current_target_texture();

      }

      if (m_pgpucompositor)
      {

         auto ptexture = m_pgpucompositor->current_target_texture(pgpulayer);

         if (ptexture)
         {

            return ptexture;
         }
      }

      return m_pgpurenderer->current_render_target_texture(pgpulayer);
   }


   void context::construct(::pointer<::gpu::shader> &pgpushader)
   {

      _synchronous_lock synchronouslock(this->synchronization(), DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);

      try
      {

         if (::is_set(pgpushader))
         {

            pgpushader->m_timeRetire.Now();

            m_pgpudevice->m_shaderaRetire.add(pgpushader);
         }
      }
      catch (...)
      {
      }

      constructø(pgpushader);
   }


   //void context::manage_retired_objects()
   //{

   //   _synchronous_lock synchronouslock(this->synchronization(), DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);

   //   for (::collection::index i = 0; i < m_shaderaRetire.size();)
   //   {

   //      auto &pshader = m_shaderaRetire[i];

   //      if (pshader->m_timeRetire.elapsed() > 15_s)
   //      {

   //         ::release(pshader);

   //         m_shaderaRetire.erase_at(i);
   //      }
   //      else
   //      {

   //         i++;
   //      }
   //   }
   //}


   void context::start_debug_happening(::gpu::command_buffer *pgpucommandbuffer,
                                       const ::scoped_string &scopedstrDebugHappening)
   {
   }


   void context::end_debug_happening(::gpu::command_buffer *pgpucommandbuffer) {}
   
   void context::on_cube_map_face_pixmap(::pixmap * ppixmap)
   {


   }

   ::gpu::texture *context::texture(const ::file::path &path)
   {

      _synchronous_lock synchronouslock(this->synchronization(), DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);

      auto &ptexture = m_texturemap[path];

      if (!ptexture)
      {

         load_texture(ptexture, path, false);
      }

      return ptexture;
   }


   ::memory context::_001BlendVertexShaderMemory()
   {

      throw ::interface_only();

      return {};

   }


   ::memory context::_001BlendFragmentShaderMemory()
   {

      throw ::interface_only();

      return {};

   }



   void context::_001InitializeBlendShader(::gpu::shader * pgpushader)
   {

      ::memory memoryVert;
      ::memory memoryFrag;
      memoryVert = _001BlendVertexShaderMemory();
      memoryFrag = _001BlendFragmentShaderMemory();
      pgpushader->initialize_shader_with_block(m_pgpurenderer, memoryVert, memoryFrag);


   }


   ::memory context::_001ImageVertexShaderMemory()
   {

      throw ::interface_only();

      return {};

   }


   ::memory context::_001ImageFragmentShaderMemory()
   {

      throw ::interface_only();

      return {};

   }



   void context::_001InitializeImageShader(::gpu::shader * pgpushader)
   {

      ::memory memoryVert;
      ::memory memoryFrag;
      memoryVert = _001ImageVertexShaderMemory();
      memoryFrag = _001ImageFragmentShaderMemory();
      pgpushader->initialize_shader_with_block(m_pgpurenderer, memoryVert, memoryFrag);


   }



   ::memory context::merge_layer_vertex_shader()
   {

      throw ::interface_only();

      return {};

   }


   ::memory context::merge_layer_fragment_shader()
   {

      throw ::interface_only();

      return {};

   }


   ::pointer<::gpu::texture_site> context::create_empty_texture()
   {

      auto ptexturesiteEmpty = create_newø<::gpu::texture_site>();

      auto ptextureEmpty = createø<::gpu::texture>();

      ptexturesiteEmpty->m_pgputextureSite = ptextureEmpty;

      ::gpu::texture_attributes textureattributes(::i32_size{1, 1});

      ::gpu::texture_flags textureflags;

      textureflags.m_bShaderResource = true;

      ptextureEmpty->create_texture(this, textureattributes, textureflags);

      return ptexturesiteEmpty;

   }


   void context::load_texture(::pointer<::gpu::texture> &ptexture, const ::file::path &path, bool bIsSrgb)
   {

      if (defer_constructø(ptexture))
      {

         ptexture->create_texture_from_file_path(this, path, bIsSrgb);

      }

   }


   void context::on_new_frame()
   {

      auto pswapchain = get_swap_chain();

      if (::is_set(pswapchain))
      {

         pswapchain->on_new_frame();

         auto pgpuwindowattachment = ::gpu::window_attachment::get(this);

         auto iFrameCount = pgpuwindowattachment->get_frame_count();
         (void) iFrameCount;

         ///         pgpuwindowattachment->m_iCurrentFrame3 = (pgpuwindowattachment->m_iCurrentFrame3 + 1) % iFrameCount;

         auto iCurrentFrame3 = pswapchain->m_iCurrentSwapChainFrame;

         pgpuwindowattachment->m_iCurrentFrame3 = iCurrentFrame3;
         //         auto pgpuwindowattachment = ::gpu::window_attachment::get(m_pgpurenderer->m_pgpucontext);

         auto iSwapChainIndex = pswapchain->m_iSwapChainIndex;

         pgpuwindowattachment->m_iCurrentImage = iSwapChainIndex;

         //pgpuwindowattachment->m_iCurrentFrame3 = m_iCurrentSwapChainFrame;



      }
      
      if (m_eoutput == e_output_aaa_cpu_buffer || m_eoutput == e_output_gpu_buffer)
      {

//         auto pgpuwindowattachment = ::gpu::window_attachment::get(this);
//
//         auto iFrameCount = pgpuwindowattachment->get_frame_count();
//
/////         pgpuwindowattachment->m_iCurrentFrame3 = (pgpuwindowattachment->m_iCurrentFrame3 + 1) % iFrameCount;
//
//         auto iCurrentFrame3 = get_swap_chain()->m_iCurrentSwapChainFrame;
//
//         pgpuwindowattachment->m_iCurrentFrame3 = iCurrentFrame3;


      }

   }


   ::pointer < ::gpu::fence > context::create_gpu_fence(bool bCreateSignaled)
   {

      auto pgpufence = createø<::gpu::fence>();

      //pgpufence->m_uFence = uFence;

      pgpufence->initialize_gpu_fence(this, bCreateSignaled);

      //::cast < ::gpu_directx12::fence > pfence = pgpufence;

      //HRESULT hrCreateFeence =
      //   m_pd3d12device->CreateFence(uInitialPayload, D3D12_FENCE_FLAG_NONE,
      //      __interface_of(pfence->m_pfence));

      //::defer_throw_hresult(hrCreateFeence);

      return pgpufence;

   }


   ::gpu::texture *context::generic_texture(const ::file::path &path, bool bSrgb)
   {

      _synchronous_lock synchronouslock(this->synchronization(), DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);

      auto pnode = m_texturemapGeneric.find(path);

      if (!pnode)
      {

         pnode = m_texturemapGeneric.get(path);

         try
         {

            load_generic_texture(pnode->element2(), path, bSrgb);

         }
         catch (...)
         {

            pnode->element2() = nullptr;
         }
      }

      return pnode->element2();
   }


   void context::load_generic_texture(::pointer<::gpu::texture> &ptexture, const ::file::path &path,
                                      bool bSrgb)
   {

      throw interface_only();

      // if (defer_constructø(ptexture))
      // {
      //
      //    ptexture->initialize_image_texture(m_pgpurenderer, path);
      //
      // }
   }


   void context::load_ktx_texture_from_file_path(::gpu::texture * ptexture, const ::file::path & pathImage)
   {



   }


   void context::load_ktx_texture_from_memory(::gpu::texture * ptexture, const void * data, memsize size)
   {



   }


   void context::layout_input_layout_properties(::gpu::properties *pproperties)
   {

      layout_properties_default(*pproperties);

      // auto &properties = *pproperties;

      // auto pproperty = properties.m_pproperties;

      //::collection::index i = 0;

      // ::i32 iSizeWithSamplers = 0;

      // ::i32 iSizeWithoutSamplers = 0;

      // while (pproperty->m_pszName)
      //{

      //   ::i32 iItemSize = pproperty->get_item_size(true);

      //   ::i32 iSize = iItemSize;

      //   //if (pproperty->m_etype == ::gpu::e_type_seq3)
      //   //{

      //   //   if (iSizeWithSamplers % 16 != 0)
      //   //   {

      //   //      iSizeWithSamplers += 16 - iSizeWithSamplers % 16;
      //   //   }

      //   //   // iSize = 16;
      //   //}

      //   ::gpu::property_data data;

      //   data.m_iOffset = iSizeWithSamplers;

      //   properties.m_propertydataa.set_at_grow(i, data);

      //   i++;

      //   iSizeWithSamplers += iSize;

      //   ::string strName(pproperty->m_pszName);

      //   if (!strName.begins("sampler:"))
      //   {

      //      iSizeWithoutSamplers = iSizeWithSamplers;
      //   }

      //   pproperty++;
      //}

      // properties.m_memory.set_size(iSizeWithSamplers);
      // properties.m_blockWithoutSamplers = properties.m_memory(0, iSizeWithoutSamplers);
      // properties.m_blockWithSamplers = properties.m_memory;
   }


   void context::layout_global_ubo(::gpu::properties * pproperties)
   {

      layout_properties_default(*pproperties);
      
   }


   void context::layout_properties_default(::gpu::properties &properties)
   {

      auto pproperty = properties.m_pproperties;

      ::collection::index i = 0;

      ::i32 iSizeWithSamplers = 0;

      ::i32 iSizeWithoutSamplers = 0;

      while (pproperty->m_pszName)
      {

         ::i32 iItemSize = pproperty->get_item_size(true);

         ::i32 iSize = iItemSize;

         // if (pproperty->m_etype == ::gpu::e_type_seq3)
         //{

         //   if (iSizeWithSamplers % 16 != 0)
         //   {

         //      iSizeWithSamplers += 16 - iSizeWithSamplers % 16;
         //   }

         //   // iSize = 16;
         //}

         ::gpu::property_data data;

         data.m_iOffset = iSizeWithSamplers;

         properties.m_propertydataa.set_at_grow(i, data);

         i++;

         iSizeWithSamplers += iSize;

         ::string strName(pproperty->m_pszName);

         if (!strName.begins("sampler:"))
         {

            iSizeWithoutSamplers = iSizeWithSamplers;
         }

         pproperty++;
      }


      properties.memory().set_size(iSizeWithSamplers);
      properties.m_blockWithoutSamplers = properties.memory()(0, iSizeWithoutSamplers);
      properties.m_blockWithSamplers = properties.memory();
   }


   void context::layout_push_constants(::gpu::properties &properties, bool bGlobalUbo)
   {

      layout_properties_default(properties);
   }


   void context::_layout_std140_or_std430(::gpu::properties &properties, enum_layout elayout)
   {

      auto pproperty = properties.m_pproperties;

      ::collection::index i = 0;

      ::i32 iSizeWithSamplers = 0;

      ::i32 iSizeWithoutSamplers = 0;

      while (pproperty->m_pszName)
      {

         ::i32 iItemSize = pproperty->get_item_size(true);

         ::i32 iSize = iItemSize;

         if (pproperty->m_etype == ::gpu::e_type_array)
         {

            if (iSizeWithSamplers % 16 != 0)
            {

               iSizeWithSamplers += 16 - iSizeWithSamplers % 16;

            }

            //for (::i32 i = 0; i < pproperty->m_iArraySize; i++)
            //{

               
               //_layout_std140_or_std430(*pproperty->m_pproperties, elayout)

            //}



         }
         else if (iItemSize == 4)
         {

            if (iSizeWithSamplers % 4 != 0)
            {

               iSizeWithSamplers += 4 - iSizeWithSamplers % 4;
            }
         }
         else if (iItemSize == 8)
         {

            if (iSizeWithSamplers % 8 != 0)
            {

               iSizeWithSamplers += 8 - iSizeWithSamplers % 8;
            }
         }
         else if (iItemSize == 12)
         {

            if (iSizeWithSamplers % 16 != 0)
            {

               iSizeWithSamplers += 16 - iSizeWithSamplers % 16;
            }

            if (elayout == ::gpu::e_layout_std140) // layout 140
            {

               iSize = 16;
            }
         }
         else
         {

            if (iSizeWithSamplers % 16 != 0)
            {

               iSizeWithSamplers += 16 - iSizeWithSamplers % 16;
            }

            // iSize = 16;
         }


         ::gpu::property_data data;

         data.m_iOffset = iSizeWithSamplers;
         data.m_iItemSize = iItemSize;

         properties.m_propertydataa.set_at_grow(i, data);

         i++;

         iSizeWithSamplers += iSize;

         ::string strName(pproperty->m_pszName);

         if (!strName.begins("sampler:"))
         {

            iSizeWithoutSamplers = iSizeWithSamplers;
         }

         pproperty++;
      }

      properties.memory().set_size(iSizeWithSamplers);
      properties.m_blockWithoutSamplers = properties.memory()(0, iSizeWithoutSamplers);
      properties.m_blockWithSamplers = properties.memory();
   }


   void context::_layout_hlsl(::gpu::properties & properties)
   {

   auto pproperty = properties.m_pproperties;

   ::collection::index i = 0;

   memsize iSizeWithSamplers = 0;

   memsize iSizeWithoutSamplers = 0;

   while (pproperty->m_pszName)
   {

      ::collection::count iItemSize;

      if (pproperty->m_etype == ::gpu::e_type_array)
      {
         ::gpu::properties propertiesNested;

         propertiesNested.m_pproperties = pproperty->m_pproperties;

         //layout_push_constants(propertiesNested, bGlobalUbo);
         _layout_hlsl(propertiesNested);

         iItemSize = propertiesNested.m_blockWithoutSamplers.size();
         iItemSize *= pproperty->m_iArraySize;
      }
      else
      {
         iItemSize = ::gpu::get_type_size(pproperty->m_etype);
      }

      auto iSize = iItemSize;

      if (iItemSize == 4)
      {

         /*if (iSizeWithSamplers % 16 != 0)
         {

            iSizeWithSamplers += 16 - iSizeWithSamplers % 16;
         }*/

         // iSize = (iSize + 15) & ~15;


         ::gpu::property_data data;

         data.m_iOffset = iSizeWithSamplers;

         properties.m_propertydataa.set_at_grow(i, data);

         i++;

         iSizeWithSamplers += 4;

         //if (!pproperty[1].m_pszName)
         //{
         //   break;
         //}
         //if (pproperty[1].m_etype != ::gpu::e_type_array && ::gpu::get_type_size(pproperty[1].m_etype) != 4)
         //{
         //   goto iteration1;
         //}

         //pproperty++;

         ////         ::gpu::property_data data;

         //data.m_iOffset = iSizeWithSamplers;

         //properties.m_propertydataa.set_at_grow(i, data);

         //i++;

         //iSizeWithSamplers += 4;

         //if (!pproperty[1].m_pszName)
         //{
         //   break;
         //}
         //if (pproperty[1].m_etype != ::gpu::e_type_array && ::gpu::get_type_size(pproperty[1].m_etype) != 4)
         //{
         //   goto iteration1;
         //}

         //pproperty++;

         ////::gpu::property_data data;

         //data.m_iOffset = iSizeWithSamplers;

         //properties.m_propertydataa.set_at_grow(i, data);

         //i++;

         //iSizeWithSamplers += 4;

         //if (!pproperty[1].m_pszName)
         //{
         //   break;
         //}
         //if (pproperty[1].m_etype != ::gpu::e_type_array && ::gpu::get_type_size(pproperty[1].m_etype) != 4)
         //{
         //   goto iteration1;
         //}

         //pproperty++;

         ////::gpu::property_data data;

         //data.m_iOffset = iSizeWithSamplers;

         //properties.m_propertydataa.set_at_grow(i, data);

         //i++;

         //iSizeWithSamplers += 4;
      }
      else if (iItemSize == 8)
      {

         if (iSizeWithSamplers % 8 != 0)
         {
            iSizeWithSamplers += 8 - iSizeWithSamplers % 8;
         }

         ::gpu::property_data data;

         data.m_iOffset = iSizeWithSamplers;

         properties.m_propertydataa.set_at_grow(i, data);

         i++;

         iSizeWithSamplers += 8;

         //if (!pproperty[1].m_pszName)
         //{
         //   break;
         //}
         //if (pproperty[1].m_etype != ::gpu::e_type_array && ::gpu::get_type_size(pproperty[1].m_etype) != 8)
         //{
         //   goto iteration1;
         //}

         //pproperty++;

         ////::gpu::property_data data;

         //data.m_iOffset = iSizeWithSamplers;

         //properties.m_propertydataa.set_at_grow(i, data);

         //i++;

         //iSizeWithSamplers += 8;
      }
      else if (iItemSize == 12)
      {

         if (iSizeWithSamplers % 16 > 4)
         {
            
            iSizeWithSamplers += 16 - iSizeWithSamplers % 16;

         }

         ::gpu::property_data data;

         data.m_iOffset = iSizeWithSamplers;

         properties.m_propertydataa.set_at_grow(i, data);

         i++;

         iSizeWithSamplers += 12;

         // if (!pproperty[1].m_pszName)
         //{
         //    break;
         // }
         // if (pproperty[1].m_etype != ::gpu::e_type_array && ::gpu::get_type_size(pproperty[1].m_etype) != 8)
         //{
         //    goto iteration1;
         // }

         // pproperty++;

         ////::gpu::property_data data;

         // data.m_iOffset = iSizeWithSamplers;

         // properties.m_propertydataa.set_at_grow(i, data);

         // i++;

         // iSizeWithSamplers += 8;
      }
      else
      {

         if (iSizeWithSamplers % 16 != 0)
         {

            iSizeWithSamplers += 16 - iSizeWithSamplers % 16;
         }

         iSize = (iSize + 15) & ~15;


         ::gpu::property_data data;

         data.m_iOffset = iSizeWithSamplers;

         properties.m_propertydataa.set_at_grow(i, data);

         i++;

         iSizeWithSamplers += iSize;
      }

      ::string strName(pproperty->m_pszName);

      if (!strName.begins("sampler:"))
      {

         iSizeWithoutSamplers = iSizeWithSamplers;
      }

      pproperty++;
   }

   iSizeWithSamplers = (iSizeWithSamplers + 15) & ~15;
   iSizeWithoutSamplers = (iSizeWithoutSamplers + 15) & ~15;

   properties.memory().set_size(iSizeWithSamplers);
   properties.m_blockWithoutSamplers = properties.memory()(0, iSizeWithoutSamplers);
   properties.m_blockWithSamplers = properties.memory();


}

   //
   // void context::defer_make_current()
   // {
   //
   //
   // }

   ::floating_matrix4 context::defer_transpose(const ::floating_matrix4 & m)
   {

      return m;

   }


   ::floating_matrix4 context::defer_clip_remap_projection(const ::floating_matrix4 & m)
   { return m;

   }


   ::floating_matrix4 context::defer_remap_impact_matrix(const ::floating_matrix4 &m) {
   
      return m;
   
   }



   ::pointer < ::gpu::command_buffer > context::_beginSingleTimeCommands(::gpu::queue * pqueue, ::gpu::enum_command_buffer ecommandbuffer)
   {

      ::pointer < command_buffer > pcommandbuffer;

      defer_constructø(pcommandbuffer);

      pcommandbuffer->initialize_command_buffer(get_gpu_renderer()->render_target(),
         ::is_set(pqueue) ? pqueue : m_pgpudevice->graphics_queue(),
         ecommandbuffer);

      pcommandbuffer->begin_command_buffer(true);

      pcommandbuffer->m_iCommandBufferImageIndex = -1;

      return { pcommandbuffer };

   }


   ::gpu::command_buffer_lease context::beginSingleTimeCommands(::gpu::queue * pqueue, ::gpu::enum_command_buffer ecommandbuffer)
   {

      return {_beginSingleTimeCommands(pqueue, ecommandbuffer)};

   }


   void context::_endSingleTimeCommands(::gpu::command_buffer *pcommandbuffer)
   {

      pcommandbuffer->submit_command_buffer(nullptr);

      pcommandbuffer->wait_commands_to_execute();

   }


   //::pointer<::graphics3d::renderable> context::load_wavefront_obj_renderable(const ::gpu::renderable_t & model)
   //{
   //   // // 1) cache check
   //   // if (auto it = m_mapObjectModel.find(name); it != m_mapObjectModel.end())
   //   //    return it->element2();

   //   // 2) load

   //   ASSERT(model.m_erenderabletype == ::gpu::e_renderable_type_wavefront_obj);

   //   auto prenderable = _load_wavefront_obj_renderable(model);

   //   
   //   // // 3) cache & return
   //   // m_mapObjectModel[name] = model;
   //   return prenderable;

   //}


   //::pointer<::graphics3d::renderable> context::_load_wavefront_obj_renderable(const ::gpu::renderable_t & model)
   //{

   //   auto prenderable = m_pgraphics3dengineinstance->_load_wavefront_obj_renderable(model);

   //   return prenderable;

   //}


   //::pointer<::graphics3d::renderable> context::load_model(const ::gpu::renderable_t & model)
   //{
   //   //ASSERT(model.m_erenderabletype == ::gpu::e_renderable_type_gltf);
   //   auto prenderable = _load_model(model);
   //   return prenderable;

   //   // //if (auto it = m_mapGltfModel.find(name); it != m_mapGltfModel.end())
   //   //   // return it->element2();
   //   //
   //   // auto model = øcreate_pointer<gltf::Model>();
   //   //
   //   // model->loadFromFile(filepath, &m_pgpudevice, m_pgpudevice->graphicsQueue(), gltfFlags, scale);
   //   //
   //   // //m_mapGltfModel[name] = model;
   //   // return model;

   //}


//    ::pointer<::graphics3d::renderable> context::_load_model(const ::gpu::renderable_t & model)
//    {
//
// return {};
//
//    }


   void context::set_viewport(::gpu::command_buffer * pgpucommandbuffer, const ::i32_rectangle & rectangle, const ::i32_size & sizeRaw)
   {

      pgpucommandbuffer->set_viewport(rectangle, sizeRaw);

   }


   void context::set_scissor(::gpu::command_buffer *pgpucommandbuffer, const ::i32_rectangle &rectangle, const ::i32_size & sizeRaw)
   {

      pgpucommandbuffer->set_scissor(rectangle, sizeRaw);

   }


   floating_matrix4 context::ortho(::f32 left, ::f32 right, ::f32 bottom, ::f32 top, ::f32 zNear,
                           ::f32 zFar)
   {

      throw ::interface_only();

      return {1.0f};

   }


   //floating_matrix4 context::rotateFromAxes(const ::floating_sequence3 & right, const ::floating_sequence3 & up,
   //                                        const ::floating_sequence3 & forward) // OpenGL forward = -f
   //{

   //   return {1.0f};
   //}


   //floating_matrix4 context::lookAt(const f32_sequence3 & eye, const f32_sequence3 & center,

   //                         const f32_sequence3 & up)
   //{


   //   return {1.0f};
   //       }



   ::gpu::command_buffer* context::defer_get_upload_command_buffer()
   {

      if (!m_pcommandbufferUpload)
      {

         m_pcommandbufferUpload = _beginSingleTimeCommands(m_pgpudevice->transfer_queue());

      }

      return m_pcommandbufferUpload;

   }


   void context::defer_end_upload_command_buffer()
   {

      if (m_pcommandbufferUpload)
      {

         _endSingleTimeCommands(m_pcommandbufferUpload);

         m_pcommandbufferUpload.release();

      }

   }


   void context::begin_render(::gpu::command_buffer * pgpucommandbuffer,::gpu::texture_site * pgputexturesite)
   {


   }


   void context::end_render(::gpu::command_buffer * pgpucommandbuffer)
   {


   }



   floating_sequence3 context::front(const ::graphics3d::floating_rotation & rotation)
   {

      throw ::interface_only();
      //sequence_type<FLOATING, 3> front() const
      //{

      //   floating_sequence3 front(m_anglePitch.cos() * m_angleYaw.cos(), m_anglePitch.sin(),
      //                            m_anglePitch.cos() * m_angleYaw.sin());

      //   front.normalize();

      //   return front;
      //}


      return {};

   }


   void context::_context_lock()
   {


   }


   void context::_context_unlock()
   {



   }


   bool context::defer_bind2(::gpu::command_buffer *pgpucommandbuffer, ::gpu::shader *pgpushader,
                             ::gpu::texture_site *pgputexturesite)
   {

      auto iImageIndex = pgpucommandbuffer->m_iCommandBufferImageIndex;

      auto bShaderAlreadyBound =
         iImageIndex >= 0
         && pgpushader == m_pshaderBound
         && pgpushader->m_iFrameBound == iImageIndex;

      if (::gpu::trace_flags().m_bVulkanPipelineTrace)
      {

         information(
            "VULKAN_PIPELINE_TRACE defer_bind2 command_buffer_object={} shader={} cached_shader={} "
            "image_index={} shader_frame_bound={} already_bound={}",
            (::uptr)pgpucommandbuffer,
            (::uptr)pgpushader,
            (::uptr)m_pshaderBound.m_p,
            iImageIndex,
            pgpushader->m_iFrameBound,
            bShaderAlreadyBound);

      }

      
      if (bShaderAlreadyBound)
      {

         if (::gpu::trace_flags().m_bVulkanPipelineTrace)
         {


            information(
               "VULKAN_PIPELINE_TRACE defer_bind2_skip command_buffer_object={} shader={}",
               (::uptr)pgpucommandbuffer,
               (::uptr)pgpushader);

         }

         pgpushader->on_bind_already_bound(pgpucommandbuffer, pgputexturesite);

         return false;

      }

      //auto pgpucommandbuffer = ::gpu::current_command_buffer();

      if (m_pshaderBound && m_pshaderBound != pgpushader)
      {

         end_debug_happening(pgpucommandbuffer);

         m_pshaderBound->unbind(pgpucommandbuffer);

      }

      start_debug_happening(pgpucommandbuffer, "shader changing");

      //auto ptexture = m_pgpurenderer->m_pgpurendertarget->current_texture(::gpu::current_layer());

      if (::gpu::trace_flags().m_bVulkanPipelineTrace)
      {

         information(
            "VULKAN_PIPELINE_TRACE defer_bind2_bind command_buffer_object={} shader={} target_site={}",
            (::uptr)pgpucommandbuffer,
            (::uptr)pgpushader,
            (::uptr)pgputexturesite);

      }

      pgpushader->bind(pgpucommandbuffer, pgputexturesite);

      m_pshaderBound = pgpushader;

      return true;

   }


   bool context::defer_bind3(::gpu::command_buffer *pgpucommandbuffer, ::gpu::shader *pgpushader)
   {

      if (pgpushader == m_pshaderBound)
      {


         return false;
      }

      // auto pgpucommandbuffer = ::gpu::current_command_buffer();

      if (m_pshaderBound)
      {

         end_debug_happening(pgpucommandbuffer);

         m_pshaderBound->unbind(pgpucommandbuffer);
      }

      start_debug_happening(pgpucommandbuffer, "shader changing");
      
      auto ptexturesite = pgpucommandbuffer->m_pgpurendertarget->current_texture(::gpu::current_layer(), false);

      pgpushader->bind(pgpucommandbuffer, ptexturesite);

      m_pshaderBound = pgpushader;

      return true;

   }


   void context::defer_unbind(::gpu::command_buffer * pgpucommandbuffer, ::gpu::shader* pgpushader)
   {


   }


   void context::defer_unbind_shader(::gpu::command_buffer * pgpucommandbuffer)
   {

      if (m_pshaderBound)
      {

         ::gpu::context_lock contextlock(this);

         auto pshaderBound = m_pshaderBound;

         m_pshaderBound.release();

         pshaderBound->unbind(pgpucommandbuffer);

         end_debug_happening(pgpucommandbuffer);

      }

   }


   //bool context::defer_construct_new(::pointer < ::gpu::memory_buffer >& pmemorybuffer, memsize size, memory_buffer::enum_type etype)
   //{

   //   if (defer_constructø(pmemorybuffer))
   //   {

   //      pmemorybuffer->initialize_memory_buffer_with_conext(this, size, etype);

   //      return true;

   //   }

   //   return false;

   //}


   //bool context::defer_construct_new(::pointer < ::gpu::memory_buffer >& pmemorybuffer, const ::block& block, memory_buffer::enum_type etype)
   //{

   //   if (defer_construct_new(pmemorybuffer, block.size(), etype))
   //   {

   //      pmemorybuffer->assign(block.data(), block.size());

   //      return true;

   //   }

   //   return false;

   //}


   void context::create_window_gpu_context(::gpu::device* pgpudevice, const ::gpu::enum_output& eoutput, const ::gpu::enum_scene& escene, ::acme::windowing::window* pacmewindowingwindow, ::draw2d::graphics * pdraw2dgraphics, const ::i32_point & pointInput, const ::i32_point & pointOutput, const ::i32_size & size, const ::i32_size & sizeRaw)
   {

      m_etype = ::gpu::context::e_type_window;

      m_puserinteractionTopic = pacmewindowingwindow->m_pacmeuserinteraction;

      //if (m_etype != e_type_window)
      //{

      //   throw ::exception(error_wrong_state);

      //}

      //m_escene = escene;

      m_puserinteractionTopic = pacmewindowingwindow->m_pacmeuserinteraction;

      if (m_htask.is_null())
      {

//#if defined(WINDOWS)
//
//         auto pwindow = pacmewindowingwindow->windowing_window();
//
//         m_htask = pwindow->m_puserthread->m_htask;
//
//         m_itask = pwindow->m_puserthread->m_itask;
//
//#else

         branch_synchronously();

//#endif

         m_pgpudevice = pgpudevice;

         // rear_guard guard(this);

         sendø() <<
            [this, eoutput, escene, pacmewindowingwindow]()
            {

               ::cast <::acme::windowing::window > pwindowWindow = pacmewindowingwindow;

               auto rectangleTarget = pwindowWindow->get_window_rectangle();

               auto sizeRaw = pwindowWindow->get_raw_buffer_size();

               ::i32_point pointTarget(rectangleTarget.origin());

               ::i32_size size(rectangleTarget.size());

               _create_gpu_context(m_pgpudevice, eoutput, escene, m_puserinteractionTopic->draw2d_domain(), nullptr, {}, pointTarget, size, sizeRaw);

               if (platform_application()->use_gpu_swap_chain())
               {

                  auto pgpuwindowattachment = ::gpu::window_attachment::get(this);

                  if (!pgpuwindowattachment)
                  {

                     error() << "Window swap-chain context has no GPU window attachment";

                     throw ::exception(error_wrong_state);

                  }

                  auto pgpucontextWindow = pgpuwindowattachment->m_pgpucontextWindow;

                  if (pgpucontextWindow != this)
                  {

                     throw ::exception(error_wrong_state);

                  }

                  auto pswapchain = pgpucontextWindow->get_swap_chain();

                  if (!pswapchain->m_bSwapChainInitialized)
                  {

                     pswapchain->initialize_swap_chain_window(pgpucontextWindow, pacmewindowingwindow);

                     auto pgpurenderer = pgpucontextWindow->get_gpu_renderer();

                     pswapchain->initialize_gpu_swap_chain(pgpurenderer);

                     pswapchain->on_new_swap_chain();

                  }

               }

            };
      }

   }


   void context::create_gpu_context(::gpu::device* pgpudevice, const ::gpu::enum_output& eoutput, const ::gpu::enum_scene& escene, ::acme::windowing::window* pacmewindowingwindow, ::draw2d::graphics * pdraw2dgraphics, const ::i32_point & pointInput, const ::i32_point & pointOutput, const ::i32_size & size, const ::i32_size & sizeRaw)
   {

      if (size.is_empty())
      {

         throw ::exception(error_bad_argument);

      }

      m_eoutput = eoutput;

      m_escene = escene;

      m_puserinteractionTopic = pacmewindowingwindow->m_pacmeuserinteraction;

      branch_synchronously();

      m_pgpudevice = pgpudevice;

      //rear_guard guard(this);

      sendø() <<[this, pgpudevice, eoutput, escene, pointInput, pointOutput, size, sizeRaw, pdraw2dgraphics]()
         {

            _create_gpu_context(pgpudevice, eoutput, escene, m_puserinteractionTopic->draw2d_domain(), pdraw2dgraphics, pointInput, pointOutput, size, sizeRaw);

         };

   }


  // void context::create_draw2d_context(::gpu::device* pgpudevice, const ::gpu::enum_output& eoutput, ::acme::windowing::window * pwindow, const ::i32_size& size)
   void context::create_draw2d_gpu_context(::gpu::device* pgpudevice, ::draw2d::domain * pdraw2ddomain,  ::draw2d::graphics * pdraw2dgraphics, const ::i32_point & pointInput, const ::i32_point & pointOutput, const ::i32_size & size, const ::i32_size & sizeRaw)
   {

      if (::is_null(pgpudevice))
      {

         throw ::exception(error_bad_argument);

      }

      //if (::is_null(pgpudevice->m_pwindow))
      //{

      //   throw ::exception(error_wrong_state);

      //}

      if (!pgpudevice->_is_ok())
      {

         throw ::exception(error_wrong_state);

      }

      m_etype = e_type_draw2d;

      m_escene = e_scene_2d;

      if (pdraw2dgraphics)
      {

         m_puserinteractionTopic = pdraw2dgraphics->m_puserinteractionTopic;

      }

      branch_synchronously();

      m_pgpudevice = pgpudevice;

      //rear_guard guard(this);

      auto pgpucontext = ::as_pointer(this);

      sendø() << [this, pgpucontext, pdraw2ddomain,pgpudevice, pointInput, pointOutput, size, sizeRaw, pdraw2dgraphics]()
         {

            pgpucontext->_create_gpu_context(pgpudevice, ::gpu::e_output_draw2d_bitmap, ::gpu::e_scene_2d, pdraw2ddomain, pdraw2dgraphics, pointInput, pointOutput, size, sizeRaw);

         };

   }


   void context::_create_gpu_context(::gpu::device* pgpudevice, const ::gpu::enum_output& eoutput, const ::gpu::enum_scene& escene, ::draw2d::domain * pdraw2ddomain, ::draw2d::graphics * pdraw2graphics, const ::i32_point & pointInput, const ::i32_point & pointOutput, const ::i32_size & size, const ::i32_size & sizeRaw)
   {

      m_sizeRaw = sizeRaw.maximum(size);

      m_pointInput = pointInput;

      m_pointOutput = pointOutput;

      m_size = size;

      m_pgpudevice = pgpudevice;

      m_eoutput = eoutput;
      
      m_escene = escene;

      //m_puserinteractionTopic = pacmewindowingwindow->m_pacmeuserinteraction;

      if (m_etype == e_type_window)
      {

         //         task_set_name("gctx::window");

      }
      else if (m_etype == e_type_graphics3d)
      {

         ASSERT(is_current_task());

         task_set_name("gctx::3d");

      }
      else if (m_etype == e_type_draw2d)
      {

         ASSERT(is_current_task());

         task_set_name("gctx::draw2d");

      }
      else if (m_etype == e_type_generic)
      {

         ASSERT(is_current_task());

         task_set_name("gctx::generic");

      }
      else
      {

         ASSERT(is_current_task());

         task_set_name("gctx::unknown");

      }

      m_pgpudevice = pgpudevice;

      //t_pgpudevice = m_pgpudevice;

      m_eoutput = eoutput;

      

      //on_create_context(pgpudevice, eoutput, pwindow, size);

   }


   //void context::create_draw2d_window_context(::gpu::device* pgpudevice, const ::gpu::enum_output & eoutput,  ::windowing::window* pwindow)
   //{

   //   m_etype = e_type_draw2d;

   //   branch_synchronously();

   //   m_pgpudevice = pgpudevice;

   //   rear_guard guard(this);

   //   sendø() << [this, pgpudevice, eoutput, pwindow]()
   //      {

   //         initialize_gpu_context(pgpudevice, eoutput, pwindow, {});

   //      });

   //}


   //void context::create_draw2d_off_screen_context(::gpu::device* pgpudevice, const ::gpu::enum_output & eoutput, const::i32_size& size)
   //{

   //   m_etype = e_type_draw2d;

   //   branch_synchronously();

   //   m_pgpudevice = pgpudevice;

   //   rear_guard guard(this);

   //   sendø() << [this]()
   //      {

   //         initialize_gpu_context(startcontext);

   //      });

   //}


   //void context::start_gpu_context(const start_context_t& startcontext)
   //{

   //   branch_synchronously();

   //   m_pgpudevice = startcontext.m_pgpudevice;

   //   rear_guard guard(this);

   //   sendø() << [this, &startcontext]()
   //      {

   //         initialize_gpu_context(startcontext);

   //      });

   //}


//   void context::initialize_gpu_context(::gpu::device* pgpudevice, const ::gpu::enum_output& eoutput, ::acme::windowing::window* pwindow, const ::i32_size& size)
//   {
//
//      if (size.is_empty())
//      {
//
//         throw ::exception(error_bad_argument);
//
//      }
//
//      if (m_etype == e_type_window)
//      {
//
////         task_set_name("gctx::window");
//
//      }
//      else if (m_etype == e_type_graphics3d)
//      {
//
//         ASSERT(is_current_task());
//
//         task_set_name("gctx::3d");
//
//      }
//      else if (m_etype == e_type_draw2d)
//      {
//
//         ASSERT(is_current_task());
//
//         task_set_name("gctx::draw2d");
//
//      }
//      else if (m_etype == e_type_generic)
//      {
//
//         ASSERT(is_current_task());
//
//         task_set_name("gctx::generic");
//
//      }
//      else
//      {
//
//         ASSERT(is_current_task());
//
//         task_set_name("gctx::unknown");
//
//      }
//
//      m_pgpudevice = pgpudevice;
//
//      //t_pgpudevice = m_pgpudevice;
//
//      m_eoutput = eoutput;
//
//      m_rectangle.top_left() = { 0, 0 };
//
//      m_rectangle.set_size(size);
//
//      on_create_context(pgpudevice, eoutput, pwindow, size);
//
//   }


   //void context::on_create_context(::gpu::device* pgpudevice, const ::gpu::enum_output& eoutput, ::acme::windowing::window* pwindow, const ::i32_size& size)
   //{

   //   if (size.is_empty())
   //   {

   //      throw ::exception(error_wrong_state);

   //   }

   //   //if (eoutput == ::gpu::e_output_aaa_cpu_buffer)
   //   //{

   //   //   //if (startcontext.m_callbackImage32CpuBuffer
   //   //   //   && !startcontext.m_rectanglePlacement.is_empty())
   //   //   //{

   //   //   //   ASSERT(startcontext.m_callbackImage32CpuBuffer);
   //   //   //   ASSERT(!startcontext.m_rectanglePlacement.is_empty());

   //   //   throw todo;

   //   //   create_cpu_buffer21(size);

   //   //   //}

   //   //}
   //   //else 
   //   if (eoutput == ::gpu::e_output_swap_chain)
   //   {

   //      defer_create_window_context(pwindow);

//      }
//      else if(eoutput == ::gpu::e_output_gpu_buffer)
//      {
//
//         create_gpu_context(pgpudevice, eoutput, ::gpu::e_scene_none, size);
//
//         //auto r = ::i32_rectangle(::i32_point{}, size);
//         ////
//         ////       ::gpu::rear_guard guard(this);
//
//         //send([this, r]()
//         //{
//
//         //   throw todo;
//
//         //   _create_cpu_buffer21(r.size());
//
//         //   //::gpu::context_guard guard(this);
//
//         //});
//
//      }
//      else
//      {
//
//         throw ::exception(error_wrong_state, "not expected/implemented output for this gpu context");
//   //   }
//   //   else
//   //   {
//
//   //      defer_create_gpu_context(pgpudevice, pwindow);
//
//   //   }
//
//   //   //else
//   //   //{
//
//   //   //   auto r = ::i32_rectangle(::i32_point{}, size);
//   //   //   //
//   //   //   //       ::gpu::rear_guard guard(this);
//
//   //   //   send([this, r]()
//   //   //   {
//
//   //   //      throw todo;
//
//   //   //      _create_cpu_buffer21(r.size());
//
//   //   //      //::gpu::context_guard guard(this);
//
//   //   //   });
//
//   //   //}
//
//   //}
//

   void context::engine_on_frame_context_initialization()
   {



   }


   void context::on_before_initialize_scene()
   {

      onBeforePreloadGlobalAssets();

   }


   void context::onBeforePreloadGlobalAssets()
   {


   }


   //bool context::task_iteration()
   //{

   //   if (!::thread::task_iteration())
   //   {

   //      return false;

   //   }

   //   for (auto prender : m_rendera)
   //   {

   //      if (!prender->render_step())
   //      {

   //         return false;

   //      }

   //   }

   //   return true;

   //}


   void context::lock_context()
   {

      //return ::success;

   }


   void context::unlock_context()
   {

      //return ::success;

   }


   ::gpu::enum_output context::get_eoutput()
   {

      return m_eoutput;

   }


   ::pointer<::gpu::input_layout> context::input_layout(const ::gpu::property *pproperties)
   {

      auto pinputlayout = createø<::gpu::input_layout>();

      pinputlayout->initialize_input_layout(this, pproperties);

      return pinputlayout;

   }


   ::gpu::buffer* context::get_cpu_buffer()
   {

      //throw todo;

      if (!m_pbuffer)
      {

         create_cpu_buffer(size());

      }

      return m_pbuffer;

   }


   //void context::make_current()
   //{

   //   m_pgpudevice->make_current(this);

   //}


   //void context::release_current()
   //{

   //   m_pgpudevice->release_current(this);

   //}


   void context::destroy_cpu_buffer()
   {

      //return ::success_none;

   }


   //void context::set_topic_texture(::i32 iIndex)
   //{

   //   m_iTopicTexture = iIndex;

   //}


   void context::set_cull_face(::gpu::enum_cull_mode ecullmode)
   {

      m_ecullmode = ecullmode;

   }


   ::i32_rectangle context::input_placement()
   {

      return { m_pointInput, m_size};

   }


   ::i32_rectangle context::output_placement()
   {

      return { m_pointOutput, m_size };

   }


   void context::set_input_placement(const ::i32_rectangle & rectangleInput)
   {

      m_pointInput = rectangleInput.origin();

      m_size = rectangleInput.size();

   }


   void context::set_output_placement(const ::i32_rectangle & rectangleOutput)
   {

      m_pointOutput = rectangleOutput.origin();

      m_size = rectangleOutput.size();

   }


   ::i32_size context::size()
   {

      return m_size;

   }


   ::i32_point context::input_origin()
   {

      return m_pointInput;

   }


   ::i32_point context::output_origin()
   {

      return m_pointOutput;

   }


   ::i32 context::input_left()
   {

      return m_pointInput.x;

   }


   ::i32 context::output_left()
   {

      return m_pointOutput.x;

   }

   ::i32 context::input_top()
   {


      return m_pointInput.y;

   }


   ::i32 context::output_top()
   {

      return m_pointOutput.y;

   }


   ::i32 context::input_right()
   {

      return m_pointInput.x + m_size.cx;

   }


   ::i32 context::output_right()
   {

      return m_pointOutput.x + m_size.cx;

   }


   ::i32 context::input_bottom()
   {


      return m_pointInput.y + m_size.cy;

   }


   ::i32 context::output_bottom()
   {

      return m_pointOutput.y + m_size.cy;

   }


   //::i32 context::left()
   //{

   //   return m_rectangleGpuContext.left;

   //}


   //::i32 context::top()
   //{

   //   return m_rectangleGpuContext.top;

   //}


   ::i32 context::width()
   {

      return m_size.width();

   }


   ::i32 context::height()
   {

      return m_size.height();

   }


   ::i32_size context::raw_size()
   {

      if (m_sizeRaw.is_empty())
      {

         return this->size();

      }

      return m_sizeRaw;

   }


   ::i32 context::raw_width()
   {

      return raw_size().width();

   }


   ::i32 context::raw_height()
   {

      return raw_size().height();

   }


   void context::set_input_origin(const ::i32_point & pointInput)
   {

      m_pointInput = pointInput;

   }


   void context::set_output_origin(const ::i32_point & pointOutput)
   {

      m_pointOutput = pointOutput;

   }


   void context::set_size(const ::i32_size & sizeGpuContext)
   {

      m_size = sizeGpuContext;

   }


   void context::on_resize(const ::i32_size& size, ::draw2d::domain * pdraw2ddomain, ::draw2d::graphics * pdraw2dgraphics)
   {

      set_size(size);

      if (m_pgpurenderer)
      {

         m_pgpurenderer->on_resize(size);

      }

      if (m_pgpucompositor)
      {

         m_pgpucompositor->on_gpu_context_placement_change(
            m_pointOutput,
            m_pointInput,
            size,
            pdraw2ddomain,
            pdraw2dgraphics);

      }

   }


   void context::assert_there_is_current_context()
   {



   }


   void context::do_on_context(const ::procedure& procedure)
   {

      ///context_guard contextguard(this);

      procedure();

   }


   //void context::send_on_context(bool bForDrawing, const ::procedure& λprocedureParam)
   //{

   //   //::gpu::rear_guard rear_guard(this);

   //   ::procedure λprocedure = λprocedureParam;

   //   λprocedure.set_timeout(5_min);

   //   do_on_frame(bForDrawing,
   //               [this, λprocedure](::gpu::frame *pframe)
   //      {

   //         λprocedure();

   //      });

   //}


   ////void context::gpu_debug_message(const ::scoped_string& scopedstrMessage)
   //void context::gpu_debug_message(const ::scoped_string& scopedstrMessage)
   //{

   //   //{

   //   //   ::string strMessage(scopedstrMessage);

   //   //   glDebugMessageInsert(GL_DEBUG_SOURCE_APPLICATION,
   //   //      GL_DEBUG_TYPE_MARKER,
   //   //      0,
   //   //      GL_DEBUG_SEVERITY_NOTIFICATION,
   //   //      -1,
   //   //      strMessage);

   //   //}

   //}


   ::pointer < ::gpu::pixmap > context::create_gpu_pixmap(const ::i32_size& size)
   {

      ::pointer < ::gpu::pixmap > ppixmap;

      if (m_textureaAtlas.is_empty()
         || (!(ppixmap = m_textureaAtlas.last()->create_gpu_pixmap(size))))
      {

         auto ptextureNewAtlas = createø<::gpu::texture >();

         ::gpu::texture_attributes textureattributes(::i32_size{4096, 4096});

         textureattributes.m_sizeRaw = { 4096, 4096 };

         ::gpu::texture_flags textureflags;

         textureflags.m_bTransferTarget = true;

         ptextureNewAtlas->create_texture(this, textureattributes, textureflags);

         m_textureaAtlas.add(ptextureNewAtlas);

         ppixmap = m_textureaAtlas.last()->create_gpu_pixmap(size);

         if (!ppixmap)
         {

            throw ::exception(error_failed);

         }

      }

      return ppixmap;

   }


   ::gpu::swap_chain* context::get_swap_chain()
   {

      if (!platform_application()->use_gpu_swap_chain())
      {

         return nullptr;

      }

      if (m_etype != e_type_window)
      {

         auto pgpuwindowattachment = ::gpu::window_attachment::get(this);

         if (!pgpuwindowattachment || !pgpuwindowattachment->m_pgpucontextWindow)
         {

            return nullptr;

         }

         if (pgpuwindowattachment->m_pgpucontextWindow == this)
         {

            return nullptr;

         }

         //throw ::exception(error_failed);

         return pgpuwindowattachment->m_pgpucontextWindow->get_swap_chain();

//         return nullptr;

      }

      if (!m_pgpuswapchain)
      {

         //auto pgpurenderer = get_gpu_renderer();

         defer_constructø(m_pgpuswapchain);

      }

      return m_pgpuswapchain;

   }


   ::gpu::render_target * context::output_render_target()
   {

      if (m_eoutput == e_output_swap_chain)
      {

         return get_swap_chain();

      }
      else
      {

         return get_gpu_renderer()->m_pgpurendertarget2;

      }

   }


   //void context::top_do_on_frame(bool bForDrawing, const ::function<void(::gpu::frame *)> &on_frame)
   //{

   //   // if (!bForDrawing)
   //   //{

   //   //   frame_prefix();

   //   //   on_frame(::gpu::current_layer());

   //   //   return;

   //   //}

   //   sendø()
   //      <<[this, on_frame]()
   //      {
   //         //if (bForDrawing)
   //         //{
   //         //   frame_prefix();
   //         //}

   //         on_frame(::gpu::current_layer());

   //         //if (bForDrawing)
   //         //{
   //         //   frame_suffix();
   //         //}
   //      };
   //}

   //// aaaxyz
   ////void context::do_on_frame(bool bForDrawing, const ::function<void(::gpu::frame *)> &on_frame)
   //void context::draw_layer(const ::function<void(::gpu::frame *)> &λon_draw_layer)
   //{

   //   // if (!bForDrawing)
   //   //{

   //   //   frame_prefix();

   //   //   on_frame(::gpu::current_layer());

   //   //   return;

   //   //}

   //   //sendø()<<
   //   //   [this, on_frame, bForDrawing]()
   //   //   {
   //   //      if (bForDrawing)
   //   //      {
   //   //         frame_prefix();
   //   //      }

   //   //      on_frame(::gpu::current_layer());

   //   //      if (bForDrawing)
   //   //      {
   //   //         frame_suffix();
   //   //      }
   //   //   };

   //   auto pgpulayer = ::gpu::current_layer();

   //   start_123_layer();

   //   λon_draw_layer(pgpulayer);

   //   end_123_layer();

   //}



//   void context::top_send_on_context(::gpu::context* pcontextInnerStart, ::i32_boolean bForDrawing, const ::procedure& procedure)
//   {
//
////      auto etype = this->m_etype;
////
////      auto eoutput = this->m_eoutput;
////
////      auto rectangleContext = this->rectangle();
//
//      if (m_etype != e_type_window)
//      {
//
//         throw ::exception(error_wrong_state);
//
//      }
//
//      if (bForDrawing)
//      {
//
//         m_pgpudevice->on_new_frame();
//
//         //auto pgpudevice = m_papplication->get_gpu_approach()->get_gpu_device();
//
//         m_pgpudevice->start_stacking_layers();
//
//      }
//
//
//      ::i32 iGpuContextInnerStart = pcontextInnerStart->m_iGpuContext;
//      //::procedure procedureOnContext = [this, pcontextInnerStart, bForDrawing, procedure]()
//        // {
//
//          //  auto pgpurenderer = get_gpu_renderer();
//
//      send([this, pcontextInnerStart, bForDrawing, procedure]()
//      {
//
//            auto pgpulayer = ::gpu::current_layer();
//
//            procedure();
//            //   pcontextInnerStart->do_on_frame(bForDrawing, [this, pcontextInnerStart, bForDrawing, procedure](::gpu::layer* pgpulayer)
//            //   {
//            //procedure();
//
//            //      });
//
//
//                                                   if (bForDrawing)
//                  {
//                     // while (!m_pgpudevice->m_playera ||
//                     //    m_pgpudevice->m_playera->count() < 3)
//                     //{
//
//                     //   preempt(10_ms);
//
//                     //}
//
//                     auto prendererBackBuffer = get_gpu_renderer();
//
//
//                     //prendererBackBuffer->frame_prefix();
//                                                                              // prendererBackBuffer->frame_prefix();
//                                                                              //on_new_frame();
//                                                                              
//
//                     ::pointer_array<layer> layera;
//
//                     auto playera2 = m_pgpudevice->m_playera;
//
//                     if (playera2)
//                     {
//
//                        layera = *playera2;
//
//                        auto timeStart = ::time::now();
//
//                        while (timeStart.elapsed() < 5_s)
//                        {
//
//                           bool bAnyFailed = false;
//
//                           for (auto player: layera)
//                           {
//
//                              if (!player->finished_manual_reset_happening()->_wait(0_s))
//                              {
//
//                                 bAnyFailed = true;
//
//                                 break;
//                              }
//                           }
//
//                           if (!bAnyFailed)
//                           {
//
//                              break;
//                           }
//
//                           preempt(1_ms);
//                        }
//
//                        auto fMilliseconds = timeStart.elapsed().floating_millisecond();
//
//                        information("it took {} ms waiting for layers to finish drawing", fMilliseconds);
//                     }
//
//                     if (layera.has_element())
//                     {
//
//                        auto prendertargetBackBuffer = prendererBackBuffer->render_target();
//
//                        // auto iFrameIndex = prendertargetBackBuffer->get_frame_index();
//
//                        auto ptextureBackBuffer = prendertargetBackBuffer->current_texture(pgpulayer);
//                        //
//                        // for (auto player : layera)
//                        // {
//                        //
//                        //    if (pgpulayer->getCurrentCommandBuffer4())
//                        //    {
//                        //
//                        //       pgpulayer->getCurrentCommandBuffer4()->wait_commands_to_execute();
//                        //
//                        //    }
//                        //
//                        // }
//
//                        auto iFrameIndex = prendertargetBackBuffer->get_frame_index();
//
//
//                        ::pointer_array<::gpu::semaphore> semaphoreaMergeLayersReady;
//
//                        {
//
//                           // ::i32 iLayer = 0;
//                           //
//                           // for (auto player: layera)
//                           // {
//                           //
//                           //    if (iLayer == 2)
//                           //    {
//                           //       // information("What happened to the 3D Layer?");
//                           //    }
//                           //
//                           //
//                           //    //::cast<::gpu_opengl::texture> ptextureSrc = pgpulayer->texture();
//                           //
//                           //    auto pgpufence = pgpulayer->m_pgpufence;
//                           //
//                           //    if (::is_set(pgpufence))
//                           //    {
//                           //
//                           //       pgpufence->wait_gpu_fence();
//                           //
//                           //    }
//                           //
//                           //    // m_pshaderBlend3->bind_source(nullptr, ptextureSrc, 0);
//                           //    iLayer++;
//                           // }
//
//                           ::gpu::context_lock contextlock(this);
//
//                           auto pqueueGraphics = m_pgpudevice->graphics_queue();
//
//                           auto pgpucommandbuffer = beginSingleTimeCommands(pqueueGraphics);
//
//                           merge_layers(pgpucommandbuffer, ptextureBackBuffer, &layera);
//
//                           ::pointer_array<::gpu::semaphore> semaphoreaWait;
//
//                           for (auto &player: layera)
//                           {
//
//                              if (player)
//                              {
//
//                                 if (player->m_pgpusemaphoreSignal)
//                                 {
//
//                                    semaphoreaWait.add(player->m_pgpusemaphoreSignal);
//                                 }
//                              }
//                           }
//
//                           if (defer_constructø(m_gpusemaphoreaMergeLayersReady.atø(iFrameIndex)))
//                           {
//
//                              m_gpusemaphoreaMergeLayersReady[iFrameIndex]->initialize_gpu_semaphore(this);
//                           }
//
//                           semaphoreaMergeLayersReady.add(m_gpusemaphoreaMergeLayersReady[iFrameIndex]);
//
//                           pgpucommandbuffer->m_semaphoreaWait.append_unique(semaphoreaWait);
//
//                           pgpucommandbuffer->m_semaphoreaSignal.append_unique(semaphoreaMergeLayersReady);
//
//                           endSingleTimeCommands(pgpucommandbuffer);
//                        }
//
//                        ::cast<swap_chain> pswapchain = get_swap_chain();
//
//                        if (!pswapchain->m_bSwapChainInitialized)
//                        {
//
//                           pswapchain->initialize_gpu_swap_chain(prendererBackBuffer);
//                        }
//
//                        ::cast<gpu::render_target> pgpurendertarget = pswapchain;
//
//                        if (pgpurendertarget)
//                        {
//
//                           if (!pgpurendertarget->m_pgpurenderer)
//                           {
//
//                              pgpurendertarget->initialize_render_target(m_pgpurenderer, m_rectangle.size(), nullptr);
//                           }
//                        }
//
//                        // for (auto player : *playera)
//                        // {
//                        //
//                        //    if (pgpulayer->getCurrentCommandBuffer4())
//                        //    {
//                        //
//                        //       pgpulayer->getCurrentCommandBuffer4()->wait_commands_to_execute();
//                        //
//                        //    }
//                        //
//                        // }
//
//                        // #if !defined(__APPLE__)
//
//
//                        auto pgpucontext = pswapchain->m_pgpucontext;
//
//                        ::cast<renderer> pgpurenderer = pgpucontext->m_pgpurenderer;
//
//                        ::cast<command_buffer> pcommandbuffer =
//                           pgpurenderer->getCurrentCommandBuffer2(::gpu::current_layer());
//
//                        pcommandbuffer->begin_command_buffer(false);
//                        if (defer_constructø(m_gpusemaphoreaPresentReady.atø(iFrameIndex)))
//                        {
//
//                           m_gpusemaphoreaPresentReady[iFrameIndex]->initialize_gpu_semaphore(this);
//                        }
//
//                        auto &framesync = pswapchain->frame(iFrameIndex);
//
//                        if (::is_set(framesync.m_pgpusemaphoreImageAvailable))
//                        {
//
//                           pcommandbuffer->m_semaphoreaWait.add_unique(framesync.m_pgpusemaphoreImageAvailable);
//                        }
//                        if (semaphoreaMergeLayersReady.has_element())
//                        {
//
//                           pcommandbuffer->m_semaphoreaWait.append_unique(semaphoreaMergeLayersReady);
//                        }
//                        pcommandbuffer->m_semaphoreaSignal.add_unique(m_gpusemaphoreaPresentReady.atø(iFrameIndex));
//
//                        // pswapchain->m_pwindowSwapChain->_main_send([pswapchain, ptextureBackBuffer]()
//                        //  system()->acme_windowing()
//                        //  ->_main_send([pswapchain, ptextureBackBuffer]()
//                        //{
//
//
//
//                        pswapchain->present(ptextureBackBuffer);
//
//                        // pcommandbuffer->m_semaphoreaWait.add_unique(pswapchain->m_fr->m_semaphoreaSignal);
//                        //}
//
//                        //});
//
//                                                                        prendererBackBuffer->frame_suffix();
//
//
//                        // #endif
//                        pcommandbuffer->submit_command_buffer(nullptr);
//
//                        if (pcommandbuffer->m_semaphoreaSignal.has_element())
//                        {
//
//                           pswapchain->m_gpusemaphoreaWait.append_unique(pcommandbuffer->m_semaphoreaSignal);
//                        }
//
//                        
//                        pswapchain->swap_buffers();
//                     }
//                  }
//                  //if (bForDrawing)
//                  //{
//
//                  //   pcontextInnerStart->send_on_context([this, pcontextInnerStart, bForDrawing, procedure]()
//                  //      {
//
//                  //         //if (bForDrawing)
//                  //         {
//
//                  //            auto prenderer = pcontextInnerStart->get_gpu_renderer();
//
//                  //            prenderer->defer_update_renderer();
//
//                  //            auto λ = [procedure](::gpu::layer* pgpulayer)
//                  //               {
//
//                  //                  procedure();
//
//                  //               };
//                  //            
//                  //            ::gpu::context_lock contextlock(pcontextInnerStart);
//
//                  //            prenderer->do_on_frame(bForDrawing, λ);
//
//                  //         }
//                  //         //else
//                  //         //{
//
//                  //         //   procedure();
//
//                  //         //}
//
//                  //      });
//
//
//
//         });
//
//
//
//   //}
//   //else
//   //{
//
//   //   pcontextInnerStart->send_on_context(
//   //      [this, pcontextInnerStart, bForDrawing, procedure]()
//   //      {
//   //         // if (bForDrawing)
//   //         {
//
//   //            auto prenderer = pcontextInnerStart->get_gpu_renderer();
//
//   //            prenderer->defer_update_renderer();
//
//   //            auto λ = [procedure](::gpu::layer * pgpulayer)
//   //            {
//   //               procedure();
//   //            };
//
//   //            prenderer->do_on_frame(bForDrawing, λ);
//   //         }
//   //         // else
//   //         //{
//
//   //         //   procedure();
//
//   //         //}
//   //      });
//   //}
//
//
//
//
//         //if (procedure.timeout().is_set())
//         //{
//
//         //   procedureOnContext.set_timeout(procedure.timeout());
//
//         //}
//
//         //send_on_context(procedureOnContext);
//
//         //if (bForDrawing)
//         //{
//
//         //   m_pgpudevice->on_end_frame();
//
//         //}
//
//
//
//
//   }


//    void context::top_post_to_context(::gpu::context* pcontextInnerStart, const ::procedure& procedure)
//    {
//
//       auto etype = this->m_etype;
//
//       auto eoutput = this->m_eoutput;
//
//       auto rectangleContext = this->rectangle();
//
//       if (m_etype != e_type_window)
//       {
//
//          throw ::exception(error_wrong_state);
//
//       }
//
//       ::procedure procedureOnContext = [this, pcontextInnerStart, procedure]()
//          {
//
//          //if (!bForDrawing)
//          //{
//
//             m_pgpudevice->on_new_frame();
//
//             //auto pgpudevice = m_papplication->get_gpu_approach()->get_gpu_device();
//
//             m_pgpudevice->start_stacking_layers();
//
//          //}
//
//
//
//             // auto pgpurenderer = get_gpu_renderer();
//             //
//             // pgpurenderer->do_on_frame(bForDrawing, [this, pcontextInnerStart, bForDrawing, procedure](::gpu::layer* pgpulayer)
//             //    {
//             //
//             //       if (bForDrawing)
//             //       {
//             //
//             //          pcontextInnerStart->send_on_context([this, pcontextInnerStart, bForDrawing, procedure]()
//             //             {
//             //
//             //                //if (bForDrawing)
//             //                {
//
//                               auto prenderer = pcontextInnerStart->get_gpu_renderer();
//
//                               prenderer->defer_update_renderer();
//
//                               //auto λ = [procedure](::gpu::layer* pgpulayer)
//                                 // {
//
//                                     procedure();
//
//                                  //};
//
// //                              ::gpu::context_lock contextlock(pcontextInnerStart);
//
//   //                            prenderer->do_on_frame(bForDrawing, λ);
//
//     //                       }
//                            //else
//                            //{
//
//                            //   procedure();
//
//                            //}
//
//                         //});
//
//                      //if (bForDrawing)
//                      //{
//                         //while (!m_pgpudevice->m_playera ||
//                         //   m_pgpudevice->m_playera->count() < 3)
//                         //{
//
//                         //   preempt(10_ms);
//
//                         //}
//
//                         ::pointer_array < layer > layera;
//
//                         auto playera2 = m_pgpudevice->m_playera;
//
//                         if (playera2)
//                         {
//
//                            for (auto player : *playera2)
//                            {
//
//                               if (player->m_bFinished)
//                               {
//
//                                  layera.add(player);
//
//                               }
//                               else
//                               {
//
//                                  information("didn't schedule for merge an unfinished layer");
//
//                               }
//
//                            }
//
//                         }
//
//                         if (layera.has_element())
//                         {
//
//                            auto prendererBackBuffer = get_gpu_renderer();
//
//                            auto prendertargetBackBuffer = prendererBackBuffer->render_target();
//
//                            //auto iFrameIndex = prendertargetBackBuffer->get_frame_index();
//
//                            auto ptextureBackBuffer = prendertargetBackBuffer->current_texture(pgpulayer);
//
//                            for (auto player : layera)
//                            {
//
//                               if (pgpulayer->getCurrentCommandBuffer4())
//                               {
//
//                                  pgpulayer->getCurrentCommandBuffer4()->wait_commands_to_execute();
//
//                               }
//
//                            }
//
//                            {
//
//                               ::i32 iLayer = 0;
//
//                               for (auto player: layera)
//                               {
//
//                                  if (iLayer == 2)
//                                  {
//                                     // information("What happened to the 3D Layer?");
//                                  }
//
//
//                                  //::cast<::gpu_opengl::texture> ptextureSrc = pgpulayer->texture();
//
//                                  auto pgpufence = pgpulayer->m_pgpufence;
//
//                                  if (::is_set(pgpufence))
//                                  {
//
//                                     pgpufence->wait_gpu_fence();
//
//                                  }
//
//                                  // m_pshaderBlend3->bind_source(nullptr, ptextureSrc, 0);
//                                  iLayer++;
//                               }
//
//                               ::gpu::context_lock contextlock(this);
//
//                               merge_layers(ptextureBackBuffer, &layera);
//
//                            }
//
//                            ::cast < swap_chain > pswapchain = get_swap_chain();
//
//                            if (!pswapchain->m_bSwapChainInitialized)
//                            {
//
//                               pswapchain->initialize_gpu_swap_chain(prendererBackBuffer);
//
//                            }
//
//                            ::cast < gpu::render_target > pgpurendertarget = pswapchain;
//
//                            if (pgpurendertarget)
//                            {
//
//                               if (!pgpurendertarget->m_pgpurenderer)
//                               {
//
//                                  pgpurendertarget->initialize_render_target(
//                                  m_pgpurenderer,
//                                     m_rectangle.size(),
//                                     nullptr);
//
//                               }
//
//                            }
//
//                            // for (auto player : *playera)
//                            // {
//                            //
//                            //    if (pgpulayer->getCurrentCommandBuffer4())
//                            //    {
//                            //
//                            //       pgpulayer->getCurrentCommandBuffer4()->wait_commands_to_execute();
//                            //
//                            //    }
//                            //
//                            // }
//
// //#if !defined(__APPLE__)
//
//                            pswapchain->m_pwindowSwapChain->_main_send([pswapchain, ptextureBackBuffer]()
//                            // system()->acme_windowing()
//                            // ->_main_send([pswapchain, ptextureBackBuffer]()
//                            {
//
//                               pswapchain->present(ptextureBackBuffer);
//
//                            });
//
// //#endif
//
//                         }
//
//                      }
//
//                   }
//                   else
//                   {
//
//                      pcontextInnerStart->send_on_context([this, pcontextInnerStart, bForDrawing, procedure]()
//                         {
//
//                            //if (bForDrawing)
//                            {
//
//                               auto prenderer = pcontextInnerStart->get_gpu_renderer();
//
//                               prenderer->defer_update_renderer();
//
//                               auto λ = [procedure](::gpu::layer* pgpulayer)
//                                  {
//
//                                     procedure();
//
//                                  };
//
//                               prenderer->do_on_frame(bForDrawing, λ);
//
//                            }
//                            //else
//                            //{
//
//                            //   procedure();
//
//                            //}
//
//                         });
//
//                   }
//
//                });
//
//          };
//
//
//          if (procedure.timeout().is_set())
//          {
//
//             procedureOnContext.set_timeout(procedure.timeout());
//
//          }
//
//          send_on_context(procedureOnContext);
//
//          if (bForDrawing)
//          {
//
//             m_pgpudevice->on_end_frame();
//
//          }
//
//
//
//
//    }



   bool context::create_offscreen_graphics_for_swap_chain_blitting(::gpu::graphics* pdraw2dgraphics, const ::i32_size& size)
   {

      return false;

   }


   ::gpu::renderer* context::get_gpu_renderer()
   {

      if (!m_pgpurenderer)
      {

         constructø(m_pgpurenderer);

         m_pgpurenderer->initialize_gpu_renderer(this);

         m_pgpurenderer->defer_update_renderer();

      }

      return m_pgpurenderer;

   }


   //::gpu::renderer* context::back_buffer_gpu_renderer()
   //{

   //   if (!m_pgpurendererBackBuffer)
   //   {

   //      constructø(m_pgpurendererBackBuffer);

   //      m_pgpurendererBackBuffer->initialize_gpu_renderer(this);

   //      //m_pgpurendererBackBuffer->m_pgpurendertarget->m_iFrameCountRequest = 1;

   //      m_pgpurendererBackBuffer->m_prenderstate->m_estate = ::gpu::e_state_single_frame;

   //      m_pgpurendererBackBuffer->defer_update_renderer();

   //   }

   //   return m_pgpurenderer;

   //}


   //::gpu::renderer* context::draw2d_renderer()
   //{

   //   if (!m_pgpucontextDraw2d->m_pgpurenderer)
   //   {

   //      ::gpu::enum_scene escene = m_escene;

   //      constructø(m_pgpucontextDraw2d->m_pgpurenderer);

   //      auto eoutputDraw2d = m_papplication->m_gpu.m_eoutputDraw2d;

   //      m_pgpucontextDraw2d->m_pgpurenderer->initialize_renderer(this, eoutputDraw2d, escene);

   //      m_pgpucontextDraw2d->m_pgpurenderer->set_single_frame();

   //      m_pgpucontextDraw2d->m_pgpurenderer->defer_update_renderer();

   //   }

   //   return m_pgpucontextDraw2d->m_pgpurenderer;

   //}


   //::gpu::renderer* context::graphics3d_renderer()
   //{

   //   if (!m_pgpurendererEngine)
   //   {

   //      ::gpu::enum_scene escene = m_escene;

   //      constructø(m_pgpurendererEngine);

   //      auto eoutputEngine = m_papplication->m_gpu.m_eoutputEngine;

   //      m_pgpurendererEngine->initialize_renderer(this, eoutputEngine, escene);

   //      //m_pgpurendererEngine->set_single_frame();

   //      m_pgpurendererEngine->m_iFrameCount2 = ::gpu::render_target::MAX_FRAMES_IN_FLIGHT;

   //      m_pgpurendererEngine->defer_update_renderer();

   //   }

   //   return m_pgpurendererEngine;

   //}


   //::gpu::renderer* context::new_draw2d_renderer()
   //{

   //   ::pointer < ::gpu::renderer > pgpurendererDraw2d;

   //   ::gpu::enum_scene escene = m_escene;

   //   constructø(pgpurendererDraw2d);

   //   //auto eoutputDraw2d = m_papplication->m_gpu.m_eoutputDraw2d;

   //   auto eoutputDraw2d = ::gpu::e_output_gpu_buffer;

   //   pgpurendererDraw2d->initialize_renderer(this, eoutputDraw2d, escene);

   //   m_gpurendereraDraw2d.add(pgpurendererDraw2d);

   //   return pgpurendererDraw2d;

   //}



   string context::_001GetIntroProjection()
   {

      string strVersion = get_shader_version_text();


      string strProjection =
         "layout(floating_sequence3 = 0) in floating_sequence3 aPos;\n"
         "layout(floating_sequence3 = 1) in floating_sequence3 aColor;\n"
         "/* out floating_sequence3 ourColor; */\n"
         "out floating_sequence3 ourPosition;\n"
         "\n"
         "void main()\n"
         "{\n"
         "   gl_Position = floating_sequence4(aPos, 1.0);\n"
         "   /* ourColor = aColor;*/\n"
         "   ourPosition = aPos;\n"
         "}\n";

      return strProjection;
   }


   string context::_001GetIntroFragment()
   {

      string strVersion = get_shader_version_text();

      string strFragment =
         "uniform floating_sequence2 resolution;\n"
         "uniform float time;\n"
         "uniform floating_sequence2 mouse;\n"
         "uniform sampler2D backbuffer;\n"
         "\n"
         "void main(void) {\n"
         "floating_sequence2 uv = (gl_FragCoord.xy * 2.0 - resolution.xy) / minimum(resolution.x, resolution.y);\n"
         "\n"
         "gl_FragColor = floating_sequence4(uv, uv/2.0);\n"
         "}\n";

      return strFragment;

   }


   bool context::is_mesa()
   {

      return false;

   }


   string context::load_fragment(const ::scoped_string & scopedstrPath, enum_shader_source& eshadersource)
   {

      ::file::path path(scopedstrPath);

      string strFragment = file()->as_string(path);

      string strExtension = path.all_extensions();

      string strVersion = get_shader_version_text();

      if (strExtension.case_insensitive_begins("shadertoy"))
      {

         eshadersource = e_shader_source_shadertoy;

         strFragment =
            //"#" + strVersion + "\n"
            //"\n"
            //"precision highp ::f32;\n"
            "\n"
            "uniform vec3 iResolution;\n"
            "uniform float iTime;\n"
            "uniform vec4 iMouse;\n"
            "uniform sampler2D backbuffer;\n"
            "\n"
            "\n"
            + strFragment;


         strFragment +=
            "\n\n"
            "void main(void)\n"
            "{\n"
            "   mainImage(gl_FragColor, gl_FragCoord.xy);\n"
            "}\n";

      }
      else
      {

         strFragment =
            //            "#" + strVersion + "\n"
            //            "\n"
            +strFragment;

         eshadersource = e_shader_source_neort;

      }

      return strFragment;

   }


   string context::get_shader_version_text()
   {

      return "version 330 core";

   }


   void context::set_matrix_uniform(const ::gpu::payload& payloadMatrix)
   {

      throw interface_only();

   }


   void context::translate_shader(string& strFragment)
   {

      string_array_base stra;

      stra.add_lines(strFragment);

      auto iFind = stra.case_insensitive_find_first_begins("#version ");

      if (found(iFind))
      {

         stra[iFind] = get_shader_version_text();

      }
      else
      {

         stra.insert_at(0, get_shader_version_text());

      }

      _translate_shader(stra);

      strFragment = stra.implode("\n");

   }


   void context::_translate_shader(string_array_base& stra)
   {

   }


   // image_data context::image32(const ::payload& payloadFile)
   // {
   //
   //    auto pimage = image()->get_image(payloadFile, { .sync = true, .cache = false });
   //
   //    class image_data image32;
   //
   //    image32.m_memory.set_size(pimage->area() * 4);
   //
   //    {
   //
   //
   //       auto p = image32.m_memory.data();
   //
   //       for (auto y = 0; y < pimage->height(); y++)
   //       {
   //
   //          auto psource = pimage->line_data(pimage->height() - y - 1);
   //          for (auto x = 0; x < pimage->width(); x++)
   //          {
   //
   //             *p++ = psource->u8_red(pimage->color_indexes());
   //             *p++ = psource->u8_green(pimage->color_indexes());
   //             *p++ = psource->u8_blue(pimage->color_indexes());
   //             *p++ = psource->u8_opacity(pimage->color_indexes());
   //
   //             psource++;
   //
   //          }
   //
   //       }
   //
   //    }
   //
   //    image32.m_iWidth = pimage->width();
   //    image32.m_iHeight = pimage->height();
   //
   //    return ::transfer(image32);
   //
   //
   // }
   //
   //
   // image_data context::image24(const ::payload& payloadFile)
   // {
   //
   //    auto pimage = image()->get_image(payloadFile, { .sync = true, .cache = false });
   //
   //    class image_data image24;
   //
   //    image24.m_memory.set_size(pimage->area() * 3);
   //
   //    {
   //
   //
   //       auto p = image24.m_memory.data();
   //
   //       for (auto y = 0; y < pimage->height(); y++)
   //       {
   //
   //          auto psource = pimage->line_data(pimage->height() - y - 1);
   //          for (auto x = 0; x < pimage->width(); x++)
   //          {
   //
   //             *p++ = psource->u8_red(pimage->color_indexes());
   //             *p++ = psource->u8_green(pimage->color_indexes());
   //             *p++ = psource->u8_blue(pimage->color_indexes());
   //
   //             psource++;
   //
   //          }
   //
   //       }
   //
   //    }
   //
   //    image24.m_iWidth = pimage->width();
   //    image24.m_iHeight = pimage->height();
   //
   //    return ::transfer(image24);
   //
   // }


   void context::clear(::gpu::texture * pgputexture, const ::color::color& color)
   {


   }

   
   ::gpu::binding_set *context::global_ubo1_binding_set()
   {

      if (!m_pbindingsetGlobalUbo1)
      {

         constructø(m_pbindingsetGlobalUbo1);

         auto pbindingGlobalUbo = m_pbindingsetGlobalUbo1->binding(0);

         pbindingGlobalUbo->m_ebinding = ::gpu::e_binding_global_ubo1;

         pbindingGlobalUbo->m_strUniform = "GlobalUbo";

         pbindingGlobalUbo->m_iBindingPoint2 = 0;

      }

      return m_pbindingsetGlobalUbo1;
   }


   ::gpu::binding_set *context::ibl1_binding_set()
   {

      if (!m_pbindingsetIbl1)
      {

         constructø(m_pbindingsetIbl1);

         auto pbindingIrradiance = m_pbindingsetIbl1->binding(0);
         pbindingIrradiance->m_ebinding = ::gpu::e_binding_cube_sampler;
         pbindingIrradiance->m_strUniform = "diffuseIrradianceMap";
         pbindingIrradiance->m_iTextureUnit = ::gpu::ibl::TEXTURE_UNIT_DIFFUSE_IRRADIANCE_MAP;

         auto pbindingPrefiltered = m_pbindingsetIbl1->binding(1);
         pbindingPrefiltered->m_strUniform = "prefilteredEnvMap";
         pbindingPrefiltered->m_ebinding = ::gpu::e_binding_cube_sampler;
         pbindingPrefiltered->m_iTextureUnit = ::gpu::ibl::TEXTURE_UNIT_PREFILTERED_ENV_MAP;

         auto pbindingBrdf = m_pbindingsetIbl1->binding(2);
         pbindingBrdf->m_strUniform = "brdfConvolutionMap";
         pbindingBrdf->m_ebinding = ::gpu::e_binding_sampler2d;
         pbindingBrdf->m_iTextureUnit = ::gpu::ibl::TEXTURE_UNIT_BRDF_CONVOLUTION_MAP;

      }

      return m_pbindingsetIbl1;
   }


   ::gpu::binding_set *context::gltf_pbr_binding_set()
   {

      if (!m_pbindingsetGltfPbr)
      {

         constructø(m_pbindingsetGltfPbr);

         auto pbindingAlbedo = m_pbindingsetGltfPbr->binding(0);
         pbindingAlbedo->m_ebinding = ::gpu::e_binding_sampler2d;
         pbindingAlbedo->m_strUniform = "textureAlbedo";
         pbindingAlbedo->m_iTextureUnit = ::gpu::ibl::TEXTURE_UNIT_ALBEDO;

         auto pbindingNormal = m_pbindingsetGltfPbr->binding(1);
         pbindingNormal->m_strUniform = "textureNormal";
         pbindingNormal->m_ebinding = ::gpu::e_binding_sampler2d;
         pbindingNormal->m_iTextureUnit = ::gpu::ibl::TEXTURE_UNIT_NORMAL;

         auto pbindingMetallicRoughness = m_pbindingsetGltfPbr->binding(2);
         pbindingMetallicRoughness->m_strUniform = "textureMetallicRoughness";
         pbindingMetallicRoughness->m_ebinding = ::gpu::e_binding_sampler2d;
         pbindingMetallicRoughness->m_iTextureUnit = ::gpu::ibl::TEXTURE_UNIT_METALLIC_ROUGHNESS;

         auto pbindingAmbientOcclusion = m_pbindingsetGltfPbr->binding(3);
         pbindingAmbientOcclusion->m_strUniform = "textureAmbientOcclusion";
         pbindingAmbientOcclusion->m_ebinding = ::gpu::e_binding_sampler2d;
         pbindingAmbientOcclusion->m_iTextureUnit = ::gpu::ibl::TEXTURE_UNIT_AMBIENT_OCCLUSION;

         auto pbindingEmissive = m_pbindingsetGltfPbr->binding(4);
         pbindingEmissive->m_strUniform = "textureEmissive";
         pbindingEmissive->m_ebinding = ::gpu::e_binding_sampler2d;
         pbindingEmissive->m_iTextureUnit = ::gpu::ibl::TEXTURE_UNIT_EMISSIVE;
      }

      return m_pbindingsetGltfPbr;
   }


   ::gpu::binding_set *context::scene_gltf_pbr_binding_set()
   {

      if (!m_pbindingsetSceneGltfPbr)
      {

         constructø(m_pbindingsetSceneGltfPbr);

         auto pbindingAlbedo = m_pbindingsetSceneGltfPbr->binding(0);
         pbindingAlbedo->m_ebinding = ::gpu::e_binding_sampler2d;
         pbindingAlbedo->m_strUniform = "textureAlbedo";
         pbindingAlbedo->m_iTextureUnit = ::gpu::ibl::TEXTURE_UNIT_ALBEDO;

         auto pbindingNormal = m_pbindingsetSceneGltfPbr->binding(1);
         pbindingNormal->m_strUniform = "textureNormal";
         pbindingNormal->m_ebinding = ::gpu::e_binding_sampler2d;
         pbindingNormal->m_iTextureUnit = ::gpu::ibl::TEXTURE_UNIT_NORMAL;
      }

      return m_pbindingsetSceneGltfPbr;
   }


   //::gpu::block *context::global_ubo1_block(::gpu::context *pgpucontext)
   //{

   //   if (!m_pblockGlobalUbo)
   //   {

   //      create_global_ubo(pgpucontext);
   //   }

   //   return m_pblockGlobalUbo;
   //}

   void context::update_global_ubo1(::gpu::block * pblockGlobalUbo1)
   {

      pblockGlobalUbo1->update_frame(m_pgpurenderer);

   }


   ::pointer < ::gpu::block > context::create_global_ubo1(const ::gpu::property * ppropertyProperties)
   {

      auto pblock = createø<::gpu::block>();

      pblock->set_properties(ppropertyProperties);

      layout_global_ubo(pblock);

      pblock->create_gpu_block(this);

      return pblock;

   }


   void context::update_current_scene()
   {

      auto pscene = m_pgraphics3dengineinstance->m_pimmersionlayer->m_pscene;

      if (pscene->global_ubo1(this)->size(true) > 0)
      {

         pscene->on_update(this);

         update_global_ubo1(pscene->global_ubo1(this));

      }

   }


   //void context::copy(::gpu::texture* ptexture)
   //{

   //   throw ::interface_only();

   //}


   void context::copy(::gpu::command_buffer * pgpucommandbuffer, ::gpu::texture_site * ptexturesiteOutput, ::gpu::texture_site * ptexturesiteInput, ::pointer < ::gpu::fence > * pgpufence, ::pointer < ::gpu::semaphore > * pgpusemaphoreReady)
   {

      throw ::interface_only();

      //copy(ptexturesiteOutput, ptexturesiteInput, pgpufence, pgpusemaphoreReady);

   }


   //void context::copy(::gpu::texture_site * ptexturesiteOutput, ::gpu::texture_site * ptexturesiteInput, ::pointer < ::gpu::fence > * pgpufence, ::pointer < ::gpu::semaphore > * pgpusemaphoreReady)
   //{

   //   throw ::interface_only();

   //}


   void context::merge_layers_dummy_model_buffer()
   {


      if (!m_pmodelbufferDummy)
      {

         defer_constructø(m_pmodelbufferDummy);

         m_pmodelbufferDummy->initialize_dummy_model(m_pgpurenderer, 3);

         //m_pmodelbufferDummy->m_iVertexCount = 3;

      }

   }


   void context::merge_layers_shader()
   {

      {

         if (!m_pshaderBlend3)
         {

            ::memory strVert;
            ::memory strFrag;
            ::string strGpuImplementation = system()->component_factory_implementation_name("gpu");

            if (strGpuImplementation == "opengl")
            {

               strVert = ::as_memory_block(R"vert(

#version 330 core

uniform vec4 quad;
// left, bottom, right, top

out vec2 uv;

void main()
{

   const vec2 pos[3] = vec2[](
      vec2(-1.0, -1.0),
      vec2(-1.0,  3.0),
      vec2( 3.0, -1.0)
   );

   const vec2 tex[3] = vec2[](
      vec2(0.0, 0.0),
      vec2(0.0, 2.0),
      vec2(2.0, 0.0)
   );

   gl_Position = vec4(pos[gl_VertexID], 0.0, 1.0);

   vec2 uvFull = tex[gl_VertexID];

   uv = vec2(
      mix(quad.x, quad.z, uvFull.x),
      mix(quad.y, quad.w, uvFull.y)
   );

}

)vert");
               strFrag = ::as_memory_block(R"frag(

#version 330 core

uniform sampler2D uTexture;

in vec2 uv;

out vec4 outColor;

void main()
{

   outColor = texture(uTexture, uv);

}

)frag");
            }
            else if (strGpuImplementation.begins("directx1"))
            {

               //
               //               strVert = R"vert(
               //
               //cbuffer QuadBuffer : register(b0)
               //{
               //
               //   float4 quad;
               //   // left, top, right, bottom
               //   // or more generally: u0, v0, u1, v1
               //
               //};
               //
               //struct VS_OUTPUT
               //{
               //
               //   float4 position : SV_POSITION;
               //   float2 uv       : TEXCOORD0;
               //
               //};
               //
               //VS_OUTPUT main(uint vertexId : SV_VertexID)
               //{
               //
               //   static const float2 pos[3] =
               //   {
               //      float2(-1.0f, -1.0f),
               //      float2(-1.0f,  3.0f),
               //      float2( 3.0f, -1.0f)
               //   };
               //
               //   static const float2 tex[3] =
               //   {
               //      float2(0.0f, 0.0f),
               //      float2(0.0f, 2.0f),
               //      float2(2.0f, 0.0f)
               //   };
               //
               //   VS_OUTPUT output;
               //
               //   output.position = float4(pos[vertexId], 0.0f, 1.0f);
               //
               //   float2 uvFull = tex[vertexId];
               //
               //   output.uv = float2(
               //      lerp(quad.x, quad.z, uvFull.x),
               //      lerp(quad.y, quad.w, uvFull.y)
               //   );
               //
               //   return output;
               //
               //}
               //
               //)vert";


               strVert = ::as_memory_block(R"vert(
cbuffer QuadBuffer : register(b1)
{
   float4 quad;
   // uLeft, vTop, uRight, vBottom
};

struct VS_OUTPUT
{
   float4 position : SV_POSITION;
   float2 uv       : TEXCOORD0;
};

VS_OUTPUT main(uint vertexId : SV_VertexID)
{
   static const float2 pos[3] =
   {
      float2(-1.0f, -1.0f),
      float2(-1.0f,  3.0f),
      float2( 3.0f, -1.0f)
   };

   //
   // Direct3D top-left texture orientation.
   //
   static const float2 tex[3] =
   {
      float2(0.0f,  1.0f),
      float2(0.0f, -1.0f),
      float2(2.0f,  1.0f)
   };

   VS_OUTPUT output;

   output.position = float4(pos[vertexId], 0.0f, 1.0f);

   float2 uvFull = tex[vertexId];

   output.uv = float2(
      lerp(quad.x, quad.z, uvFull.x),
      lerp(quad.y, quad.w, uvFull.y)
   );

   return output;
}

)vert");

               strFrag = ::as_memory_block(R"frag(

Texture2D uTexture : register(t0);

SamplerState uSampler : register(s0);

struct PS_INPUT
{

   float4 position : SV_POSITION;
   float2 uv       : TEXCOORD0;

};

float4 main(PS_INPUT input) : SV_TARGET
{

   return uTexture.Sample(uSampler, input.uv);

}

)frag");

            }
            else if (strGpuImplementation.begins("vulkan"))
            {


               strVert = merge_layer_vertex_shader();
               strFrag = merge_layer_fragment_shader();

            }
            else
            {

               throw ::exception(todo, "missing vertex and fragment shaders for this gpu component implementation?!?!");

            }

            defer_constructø(m_pshaderBlend3);

            m_pshaderBlend3->m_bEnableBlend = true;
            //m_pshaderBlend3->m_bindingSampler.set();
            m_pshaderBlend3->m_bDisableDepthTest = true;

            auto pbindingSampler = m_pshaderBlend3->binding();
            pbindingSampler->m_ebinding = ::gpu::e_binding_sampler2d;
            pbindingSampler->m_iTextureUnit = 0;
            //m_pshaderBlend3->m_bT
            //m_pshaderBlend3->m_pgpurenderer = this;
            //m_pshaderBlend3->m_setbindingSampler = 0;
            // Image Blend descriptors
            //if (!m_psetdescriptorlayoutImageBlend)
            m_pshaderBlend3->m_propertiesPushShared.set_properties(::gpu_properties<::gpu::quad>());

            layout_push_constants(m_pshaderBlend3->m_propertiesPushShared, false);

            //m_pshaderBlend3->m_bClearColor = true;
            //m_pshaderBlend3->m_colorClear = ::color::transparent;

            //m_pshaderBlend3->m_bClearColor = false;
            //m_pshaderBlend3->m_colorClear = ::color::transparent;

            m_pshaderBlend3->initialize_shader_with_block(
               m_pgpurenderer,
               strVert,
               strFrag,
               {},
               //{},
               //{},
               // this means the vertex input layout will be null/empty
               // the full screen shader is embed in the shader code
               ::gpu::shader::e_flag_clear_default_bindings_and_attributes_descriptions

            );

         }

      }

   }


   void context::merge_layers(::gpu::command_buffer * pgpucommandbuffer, ::gpu::texture_site * ptexturesiteOutput, ::pointer_array < ::gpu::layer >* pgpulayera)
   {

      ::gpu::context_lock contextlock(this);

      static std::atomic_bool s_bLoggedLayerPlacement{false};
      const bool bLogLayerPlacement = pgpulayera && pgpulayera->has_element()
         && ptexturesiteOutput->width() > 100
         && !s_bLoggedLayerPlacement.exchange(true);

      if (bLogLayerPlacement)
      {

         auto rectangleOutput = ptexturesiteOutput->output_placement();
         auto sizeRaw = ptexturesiteOutput->raw_size();
         informationf("GPU layer placement target output=(%d,%d %dx%d) raw=%dx%d layers=%d",
            rectangleOutput.left, rectangleOutput.top, rectangleOutput.width(), rectangleOutput.height(),
            sizeRaw.cx, sizeRaw.cy, static_cast<int>(pgpulayera->get_count()));

      }

      merge_layers_dummy_model_buffer();

      merge_layers_shader();

         //if (!m_pd3d11blendstateBlend3)
         //{

         //   D3D12_BLEND_DESC blendDesc = { 0 };
         //   blendDesc.RenderTarget[0].BlendEnable = TRUE;
         //   blendDesc.RenderTarget[0].SrcBlend = D3D11_BLEND_ONE;              // Premultiplied alpha
         //   blendDesc.RenderTarget[0].DestBlend = D3D11_BLEND_INV_SRC_ALPHA;   // Use inverse of alpha
         //   blendDesc.RenderTarget[0].BlendOp = D3D11_BLEND_OP_ADD;

         //   blendDesc.RenderTarget[0].SrcBlendAlpha = D3D11_BLEND_ONE;         // Alpha blending (optional)
         //   blendDesc.RenderTarget[0].DestBlendAlpha = D3D11_BLEND_INV_SRC_ALPHA;
         //   blendDesc.RenderTarget[0].BlendOpAlpha = D3D11_BLEND_OP_ADD;

         //   blendDesc.RenderTarget[0].RenderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_ALL;

         //   ::cast < ::gpu_directx11::device > pgpudevice = m_pgpudevice;

         //   HRESULT hr = pgpudevice->m_pd3d12device->CreateBlendState(&blendDesc, &m_pd3d11blendstateBlend3);
         //   ::defer_throw_hresult(hr);

         //}

         ::cast<renderer> prenderer = m_pgpurenderer;

         //::cast<::gpu::command_buffer> pcommandbuffer = prenderer->getCurrentCommandBuffer2(
           // ::gpu::current_layer());

         //auto vkcommandbuffer = pcommandbuffer->m_vkcommandbuffer;

         //::cast<::gpu::texture> ptextureDst = ptexturesiteOutput->m_pgputextureSite;


         //::cast <::gpu_directx12::texture > ptextureDst = ptexturesiteTarget->gpu_texture();
         auto ptextureDst = ptexturesiteOutput->gpu_texture();
         ////float clearColor[4] = { 0.95f * 0.5f, 0.95f * 0.5f, 0.25f * 0.5f, 0.5f }; // Clear to transparent
         ////m_pcontext->ClearRenderTargetView(ptextureDst->m_prendertargetview, clearColor);
         //if (!ptextureDst->m_handleRenderTargetView.ptr)
         //{

         //   ptextureDst->create_render_target();

         //}
         ptextureDst->set_state(pgpucommandbuffer, ::gpu::e_texture_state_copy_target);

         pgpucommandbuffer->clear(ptextureDst, ::color::transparent);


         ptextureDst->set_state(pgpucommandbuffer, ::gpu::e_texture_state_color_attachment);


         // ::i32 iH = ptextureDst->m_pgpurenderer->m_pgpucontext->height();
         //
         // ptextureDst->bind_render_target();
         //
         // {
         //
         //    //GLint objName = 0;
         //    //glGetFramebufferAttachmentParameteriv(target, GL_COLOR_ATTACHMENT0,
         //    //   GL_FRAMEBUFFER_ATTACHMENT_OBJECT_NAME, &objName);
         //
         //    GLint drawFbo = 0;
         //    glGetIntegerv(GL_DRAW_FRAMEBUFFER_BINDING, &drawFbo);
         //
         //    GLint readFbo = 0;
         //    glGetIntegerv(GL_READ_FRAMEBUFFER_BINDING, &readFbo);
         //
         //    ::string strMessage;
         //
         //    strMessage.formatf("ø clear drawFbo=%d readFbo=%d tex=%d", drawFbo, readFbo, ptextureDst->m_gluTextureID);
         //
         //    glDebugMessageInsert(GL_DEBUG_SOURCE_APPLICATION,
         //                         GL_DEBUG_TYPE_MARKER,
         //                         0,
         //                         GL_DEBUG_SEVERITY_NOTIFICATION,
         //                         -1,
         //                         strMessage);
         //
         // }

         // glClearColor(0.f, 0.f, 0.f, 0.f);
         // ::opengl::check_error("glClearColor");
         // glClearDepth(1.0f);
         // ::opengl::check_error("glClearDepth");
         // glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
         // ::opengl::check_error("glClear");



         if (1)
         {
            for (auto pgpulayer : *pgpulayera)
            {



               //if (iLayer == 1)
               //{
                  //continue;
                  //information("What happened to the 3D Layer?");
               //}


                  //::cast<::gpu_opengl::texture> ptextureSrc = pgpulayer->texture();

                  //ptextureSrc->wait_fence();

                  //::cast<::gpu_opengl::texture> ptextureSrc = pgpulayer->texture();

               auto ptexturesiteSrc = pgpulayer->texture(false);

               //::cast < ::gpu_directx12::texture > ptextureSrc = ptexturesiteSrc->gpu_texture();
               auto ptextureSrc = ptexturesiteSrc->gpu_texture();

               ptextureSrc->set_state(pgpucommandbuffer, ::gpu::e_texture_state_shader_read);

            }


            ::i32 iLayer = 0;


            pgpucommandbuffer->begin_render(m_pshaderBlend3.m_p, ptexturesiteOutput);

            //pgpucommandbuffer->clear(ptextureDst, ptextureDst->size(), ::color::transparent);

            //m_pshaderBlend3, ptextureDst, ptextureSrc);

            //auto rectangleOutput = ptexturesiteOutput->output_placement();

            for (auto pgpulayer: *pgpulayera)
            {

        

               //if (iLayer == 1)
               //{
                  //continue;
                  //information("What happened to the 3D Layer?");
               //}


                  //::cast<::gpu_opengl::texture> ptextureSrc = pgpulayer->texture();

                  //ptextureSrc->wait_fence();

                  //::cast<::gpu_opengl::texture> ptextureSrc = pgpulayer->texture();

                  auto ptexturesiteSrc = pgpulayer->texture(false);

                  //::cast < ::gpu_directx12::texture > ptextureSrc = ptexturesiteSrc->gpu_texture();
                  auto ptextureSrc = ptexturesiteSrc->gpu_texture();
                  (void) ptextureSrc;

                  //ptextureSrc->set_state(pgpucommandbuffer, ::gpu::e_texture_state_shader_read);

                  if (iLayer == 0)
                  {

#if 0
                     if (0)
                     {

                        auto fA = 0.6f;

                        auto color = argb(fA, 1.0f * fA, 1.0f * fA, 0.8 * fA);

                        pgpucommandbuffer->clear_rectangle(ptextureSrc, { 100, 100, 500, 500 }, color);

                     }
#endif

                  }
                  else if (iLayer == 1)
                  {

#if 0
                     if (0)
                     {

                        auto fA = 0.6f;

                        auto color = argb(fA, 0.8 * fA, 1.0 * fA, 1.0f * fA);

                        pgpucommandbuffer->clear_rectangle(ptextureSrc, { 500, 100, 600, 200 }, color);

                     }
#endif

                  }
                  else if (iLayer == 2)
                  {

#if 0
                     if (0)
                     {

                        auto fA = 0.6f;

                        auto color = argb(fA, 0.8 * fA, 0.8 * fA, 1.0f * fA);

                        pgpucommandbuffer->clear_rectangle(ptextureSrc, { 600, 100, 700, 200 }, color);

                     }
#endif

                  }

                  m_pshaderBlend3->bind_source(pgpucommandbuffer, ptexturesiteSrc, 0);

                  //ptextureSrc->_new_state(
                  //   pcommandbuffer,
                  //   0,
                  //   VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL,
                  //   VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT
                  //);

                  auto rectangleInput = ptexturesiteSrc->input_placement();

                  auto rectangleSourceOutput = ptexturesiteSrc->output_placement();

                  //::f32_rectangle rectangleOutput = rectangleSourceOutput;

                  //::f32_size sizeSrc = ptexturesiteSrc->size();

                  ::f32_size sizeSrcRaw = ptexturesiteSrc->raw_size();

                  auto sizeTargetRaw = ptexturesiteOutput->raw_size();

                  if (bLogLayerPlacement)
                  {

                     informationf("GPU layer placement layer=%d input=(%d,%d %dx%d) output=(%d,%d %dx%d) raw=%.0fx%.0f",
                        iLayer, rectangleInput.left, rectangleInput.top, rectangleInput.width(), rectangleInput.height(),
                        rectangleSourceOutput.left, rectangleSourceOutput.top,
                        rectangleSourceOutput.width(), rectangleSourceOutput.height(),
                        sizeSrcRaw.cx, sizeSrcRaw.cy);

                  }

                  //::i32 h = r.height();

                  //::i32 iH = ptextureDst->height();

                  //r.top = iH - r.bottom;

                  //r.bottom = r.top + h;

                  pgpucommandbuffer->set_viewport(rectangleSourceOutput, sizeTargetRaw);

                  pgpucommandbuffer->set_scissor(rectangleSourceOutput, sizeTargetRaw);

                  

                 /* float uLeft =
                     100.0f / 1920.0f;

                  float uRight =
                     1380.0f / 1920.0f;

                  float vBottom =
                     (1080.0f - 800.0f) / 1080.0f;

                  float vTop =
                     (1080.0f - 80.0f) / 1080.0f;*/

                  //auto left = rectangleOutput.left / sizeSrcRaw.cx;
                  //auto bottom = (sizeSrcRaw.cy - rectangleOutput.bottom) / sizeSrcRaw.cy;
                  //auto right = rectangleOutput.right / sizeSrcRaw.cx;
                  //auto top = (sizeSrcRaw.cy - rectangleOutput.top) / sizeSrcRaw.cy;

                  //auto left = 0.0f;
                  //auto bottom = (sizeSrcRaw.cy - sizeSrc.cy) / sizeSrcRaw.cy;
                  //auto right = sizeSrc.cx / sizeSrcRaw.cx;
                  //auto top = 1.0f;
                  //m_pshaderBlend3->set_impact_quad(sequence4("quad", quad);
                  //::floating_sequence4 quad{ left, bottom, right, top };

                  m_pshaderBlend3->set_impact_quad(rectangleInput, sizeSrcRaw);


                  //m_pmodelbufferDummy->bind(pcommandbuffer);

                  m_pshaderBlend3->push_properties(pgpucommandbuffer);


                  {

                     //GLint objName = 0;
                     //glGetFramebufferAttachmentParameteriv(target, GL_COLOR_ATTACHMENT0,
                     //   GL_FRAMEBUFFER_ATTACHMENT_OBJECT_NAME, &objName);

                     // GLint drawFbo = 0;
                     // glGetIntegerv(GL_DRAW_FRAMEBUFFER_BINDING, &drawFbo);
                     //
                     // GLint readFbo = 0;
                     // glGetIntegerv(GL_READ_FRAMEBUFFER_BINDING, &readFbo);
                     //
                     // ::string strMessage;
                     //
                     // strMessage.formatf("ø merge%d drawFbo=%d readFbo=%d texDst=%d", iLayer, drawFbo, readFbo,
                     //                    ptextureDst->m_gluTextureID);
                     //
                     // glDebugMessageInsert(GL_DEBUG_SOURCE_APPLICATION,
                     //                      GL_DEBUG_TYPE_MARKER,
                     //                      0,
                     //                      GL_DEBUG_SEVERITY_NOTIFICATION,
                     //                      -1,
                     //                      strMessage);

                  }

                  {

                     // GLint activeTex = -1;
                     //
                     // glGetIntegerv(GL_TEXTURE_BINDING_2D, &activeTex); // query the bound texture for target
                     //
                     // auto samplerTex = ptextureSrc->m_gluTextureID;
                     //
                     // ::string strMessage;
                     //
                     // strMessage.formatf("ø merge%d activeTex=%d samplerTex=%d", iLayer, activeTex, samplerTex);
                     //
                     // glDebugMessageInsert(GL_DEBUG_SOURCE_APPLICATION,
                     //                      GL_DEBUG_TYPE_MARKER,
                     //                      0,
                     //                      GL_DEBUG_SEVERITY_NOTIFICATION,
                     //                      -1,
                     //                      strMessage);

                  }

                  pgpucommandbuffer->draw(m_pmodelbufferDummy);

                  //m_pmodelbufferDummy->unbind(pcommandbuffer);

                  //ID3D11SamplerState* samplerstatea[] =
                  //{ ptexture->m_psamplerstate };
                  //ID3D11ShaderResourceView* sharedresourceviewa[] =
                  //{ ptexture->m_pshaderresourceview };

                  // 1. Define viewport and scissor rectangle
                  //D3D12_VIEWPORT viewport = {};
                  //viewport.TopLeftX = ptextureSrc->m_rectangleTarget.left;
                  //viewport.TopLeftY = ptextureSrc->m_rectangleTarget.top;
                  //viewport.Width = static_cast<::f32>(ptextureSrc->m_rectangleTarget.width());
                  //viewport.Height = static_cast<::f32>(ptextureSrc->m_rectangleTarget.height());
                  //viewport.MinDepth = 0.0f;
                  //viewport.MaxDepth = 1.0f;

                  //D3D12_RECT scissorRect = {};
                  //scissorRect.left = ptextureSrc->m_rectangleTarget.left;
                  //scissorRect.top = ptextureSrc->m_rectangleTarget.top;
                  //scissorRect.right = ptextureSrc->m_rectangleTarget.right;
                  //scissorRect.bottom = ptextureSrc->m_rectangleTarget.bottom;


                  ////// 4. Set the viewport and scissor
                  //pcommandlist->RSSetViewports(1, &viewport);
                  //pcommandlist->RSSetScissorRects(1, &scissorRect);
                  //D3D11_VIEWPORT vp = {};
                  //vp.TopLeftX = ptexture->rectangle().left;
                  //vp.TopLeftY = ptexture->rectangle().top;
                  //vp.Width = static_cast<::f32>(ptexture->rectangle().width());
                  //vp.Height = static_cast<::f32>(ptexture->rectangle().height());
                  //vp.MinDepth = 0.0f;
                  //vp.MaxDepth = 1.0f;
                  //m_pcontext->RSSetViewports(1, &vp);

                  //m_pcontext->PSSetSamplers(0, 1, samplerstatea);
                  //m_pcontext->PSSetShaderResources(0, 1, sharedresourceviewa);


                  //pcommandlist->IASetPrimitiveTopology(D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
                  //vkCmdDraw(vkcommandbuffer, 3, 1, 0, 0);
               //}
               iLayer++;
               //if (iLayer >= 3)
               //{
               //   break;

               //}
            }
            pgpucommandbuffer->end_render();

            //defer_unbind_shader();
            m_pshaderBlend3->unbind(pgpucommandbuffer);
         }
         //}

         //pcommandbuffer->end_render();

         for (auto pgpulayer : *pgpulayera)
         {

            auto ptexturesiteSrc = pgpulayer->texture(false);

            //::cast<::gpu_directx12::texture> ptextureSrc = ptexturesiteSrc->gpu_texture();
            auto ptextureSrc = ptexturesiteSrc->gpu_texture();

            ptextureSrc->set_state(pgpucommandbuffer, ::gpu::e_texture_state_color_attachment);

         }

         ////::cast <texture > ptextureDst = ptextureTarget;
         //{
         //
         //   ::f32 clearColor2[4] = { 0.95f * 0.5f, 0.75f * 0.5f, 0.95f * 0.5f, 0.5f }; // Clear to transparent
         //
         //   D3D12_RECT r[1];
         //
         //   r[0].left = 100;
         //   r[0].top = 200;
         //   r[0].right = 200;
         //   r[0].bottom = 300;
         //
         //   pcommandlist->ClearRenderTargetView(
         //      ptextureDst->m_pheapRenderTargetView->GetCPUDescriptorHandleForHeapStart(),
         //      clearColor2,
         //      1, r);

         //}


      //}


      //::gpu::context::merge_layers(ptextureTarget, playera);

      ////::gpu::context_lock contextlock(this);

      ////::cast < texture > ptextureDst = ptextureTarget;

      //////if()

      //////GLuint pframebuffer;
      //////glGenFramebuffers(1, &pframebuffer);
      //////::opengl::check_error("glGenFramebuffers");
      //////glBindFramebuffer(GL_DRAW_FRAMEBUFFER, pframebuffer);
      //////::opengl::check_error("glBindFramebuffer");

      //////auto gluTextureID = ptextureDst->m_gluTextureID;

      //////// Bind the destination texture (textures[textureSrc]) as the pframebuffer color attachment
      //////glFramebufferTexture2D(
      //////   GL_DRAW_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D,
      //////   gluTextureID,
      //////   0);
      //////::opengl::check_error("glFramebufferTexture2D");

      //////if (glCheckFramebufferStatus(GL_DRAW_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) {
      //////   printf("Framebuffer not complete!\n");
      //////   glDeleteFramebuffers(1, &pframebuffer);
      //////   return;
      //////}

      //////glClearColor(0.0f, 0.0f, 0.0f, 0.0f);
      ////////glClearColor(0.5f * 0.5f, 0.75f * 0.5f, 0.95f * 0.5f, 0.5f);
      //////glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

      ////glFlush();

      ////::cast < renderer > prenderer = m_pgpurenderer;

      ////for (auto& player : *playera)
      ////{

      ////   if (player.is_null())
      ////   {

      ////      continue;

      ////   }

      ////   prenderer->__blend(ptextureTarget, pgpulayer->texture());

      ////}

      ////glBindFramebuffer(GL_FRAMEBUFFER, 0); // Return to default pframebuffer
      ////::opengl::check_error("glBindFramebuffer");

      ////glDeleteFramebuffers(1, &pframebuffer);
      ////::opengl::check_error("glDeleteFramebuffers");


   }


   void context::on_start_layer(::gpu::layer * pgpulayer)
   {

      ::gpu::set_current_layer(pgpulayer);

      auto ptexturesite = pgpulayer->texture(true);

      ptexturesite->m_pointInput = m_pointInput;

      ptexturesite->m_pointOutput = m_pointOutput;

      if (ptexturesite->m_pgputextureSite->m_textureattributes.m_sizeRaw.is_empty())
      {

         ptexturesite->m_pgputextureSite->m_textureattributes.m_sizeRaw = ptexturesite->m_pgputextureSite->m_textureattributes.m_size;

      }

      ptexturesite->m_pgputextureSite->m_textureattributes.m_size = m_size;

      if (m_pgpucompositor)
      {

         m_pgpucompositor->on_start_layer_before_begin_render(pgpulayer);

      }

   }


   void context::on_end_layer(::gpu::layer * pgpulayer)
   {

      //::gpu::context_lock contextlock(this);

      defer_unbind_shader(::gpu::current_command_buffer());

      if (m_pgpucompositor)
      {

         m_pgpucompositor->on_end_layer(pgpulayer);

      }

      if (!pgpulayer->m_bExternalRendering)
      {

         ::cast<command_buffer> pcommandbuffer = ::gpu::current_command_buffer();
         pgpulayer->m_pgpufence = pcommandbuffer->insert_gpu_fence(true);

      }

      //auto ptextureTarget = pgpulayer->texture();

      //auto ptextureSource = current_target_texture(pgpulayer);

      ////auto ptextureSource = m_pgpurendertarget->current_texture();

      //copy(ptextureTarget, ptextureSource);

      //m_pgpurenderer->layer_end_copy();




   }



   void context::on_create_texture(::gpu::texture* ptexture)
   {


   }


   //void context::on_take_snapshot(layer* player)
   //{


   //}


   //void context::on_begin_draw_attach(::gpu::graphics* pgpugraphics)
   //{

   //   draw2d_on_begin_draw(pgpugraphics);

   //}

   //void context::on_end_draw_detach(::gpu::graphics* pgpugraphics)
   //{

   //   draw2d_on_end_draw(pgpugraphics);

   //}


   //void context::draw2d_on_begin_draw(::gpu::graphics* pgpugraphics)
   //{

   //   //if (pgpugraphics->m_egraphics == e_graphics_draw)
   //   //{

   //   //   pgpugraphics->start_gpu_layer();

   //   //   //auto pgpurendererDraw2d = get_gpu_renderer();

   //   //   //if (pgpurendererDraw2d->m_pgpurendertarget)
   //   //   //{

   //   //   //   pgpurendererDraw2d->m_pgpurendertarget->on_before_begin_draw_frame(pgpugraphics);

   //   //   //}

   //   //   //pgpurendererDraw2d->m_pgpucontext->get_gpu_renderer()->start_frame();

   //   //   //pgpurendererDraw2d->m_pgpucontext->m_pgpudevice->start_stacking_layers();

   //   //   //pgpurendererDraw2d->start_layer(rectangle);


   //   //}

   //}


   //void context::start_frame()
   //{

   //   auto pgpurenderer = this->get_gpu_renderer();

   //   pgpurenderer->start_frame();

   //}


   //void context::end_frame()
   //{

   //   auto pgpurenderer = this->get_gpu_renderer();

   //   pgpurenderer->end_frame();

   //}


   // aaaxyz
   // void context::frame_prefix()
   void context::on_end_frame()
   {

      if (m_pgpurenderer)
      {

         m_pgpurenderer->on_end_frame();

      }

   }


   // aaaxyz
   // void context::frame_prefix()
   void context::start_layer(bool bFirstLayer, enum_start_layer estartlayer, ::user::interaction * puserinteractionContext)
   {

      auto pgpurenderer = this->get_gpu_renderer();


      if (::is_set(puserinteractionContext))
      {

         // The first popup layout may precede native buffer allocation.
         m_sizeRaw = puserinteractionContext->window()->m_sizeRaw.maximum(size());

      }
      // aaaxyz
      //pgpurenderer->frame_prefix();
      pgpurenderer->start_layer(bFirstLayer, estartlayer);

      auto player = ::gpu::current_layer();

      auto pgpuwindowattachment = ::gpu::window_attachment::get(this);

      pgpuwindowattachment->register_frame_context(this, player);

      //::i32 iGpuContext = m_iGpuContext;

      //auto egpuframestate = pgpurenderer->m_prenderstate->m_egpustatestate;

      //if (egpuframestate != ::gpu::e_state_began_render)
      //{

      //   information("What?!?! This context's renderer's render state didn't begin render?!?!");

      //}

      if (::is_set(puserinteractionContext))
      {

         auto pgputexturesite = m_pgpurenderer->m_pgpurendertarget2->current_texture(::gpu::current_layer(), true);

         //auto sizeRaw = raw_size();

         ::i32_rectangle rectangleScreen;

         //if (puserinteractionContext)
         //{
            puserinteractionContext->client_to_screen()(rectangleScreen);
            //puserinteractionContext->m_pointOutput = rectangleScreen.origin();
            pgputexturesite->m_pointOutput = rectangleScreen.origin();
         //}

            //m_sizeRaw = puserinteractionContext->window()->m_sizeRaw;

      }

   }


   // aaaxyz
   // void context::frame_suffix()
   void context::end_layer(bool bClosingLayer)
   {

            // auto pdraw2dgraphics = pgraphicscontext->draw2d_graphics();

      // end_gpu_layer();
      //if (m_egraphics == e_graphics_draw)
      {

         ::gpu::context_lock contextlock(this);

         defer_unbind_shader(::gpu::current_command_buffer());

         // pcontext->on_end_draw_detach(this);
      }

      auto pgpurenderer = this->get_gpu_renderer();

      // aaaxyz
      // pgpurenderer->frame_suffix();
      pgpurenderer->end_layer(bClosingLayer);

   }


   //void context::draw2d_on_end_draw(::gpu::graphics* pgpugraphics)
   //{

   //   //if (pgpugraphics->m_egraphics == e_graphics_draw)
   //   //{

   //   //   auto pgpurendererDraw2d = m_pgpurenderer;

   //   //   pgpurendererDraw2d->end_layer();

   //   //   //pgpurendererDraw2d->m_pgpucontext->get_gpu_renderer()->end_frame();

   //   //   //if (pgpurendererDraw2d->m_pgpurendertarget)
   //   //   //{

   //   //   //   pgpurendererDraw2d->m_pgpurendertarget->on_after_end_draw_frame(pgpugraphics);

   //   //   //}

   //   //}

   //}


   //void context::__bind_draw2d_compositor(::gpu::compositor* pgpucompositor, ::gpu::layer * pgpulayer)
   //{


   //}


   //void context::__defer_soft_unbind_draw2d_compositor(::gpu::compositor* pgpucompositor, ::gpu::layer * pgpulayer)
   //{


   //}


   ::memory context::rectangle_shader_vert()
   {

      return {};

   }


   ::memory context::rectangle_shader_frag()
   {

      return {};

   }


   ::memory context::sequence2_with_uniform_color_vert()
   {

      return {};

   }


   ::memory context::sequence2_with_uniform_color_frag()
   {

      return {};

   }


   ::memory context::brush_fill_shader_vert() { return {}; }
   ::memory context::brush_fill_shader_frag(bool) { return {}; }


   ::memory context::circle_shader_vert()
   {

      return {};

   }


   ::memory context::circle_shader_frag()
   {

      return {};

   }


   ::memory context::white_to_color_sampler_vert()
   {

      return {};

   }


   //void context::white_to_color_sampler_shader_setup(gpu::shader* pshader)
   //{


   //}


   ::memory context::white_to_color_sampler_frag()
   {

      return {};

   }


   // bool context::is_global_ubo_ok()
   // {
   //
   //    return true;
   //
   // }


   void context::initialize_rectangle_shader(::gpu::shader* pshader)
   {

      //auto pcontext = gpu_context();
      //::cast < ::gpu_vulkan::device > pgpudevice = pgpucontext->m_pgpudevice;
      pshader->initialize_shader_with_block(
         m_pgpurenderer,
         rectangle_shader_vert(),
         //as_memory_block(g_uaAccumulationFragmentShader),
         rectangle_shader_frag(),
         //{},
         //{},
         this->input_layout < ::graphics3d::sequence2_color>()
      );

   }


   void context::initialize_sequence2_with_uniform_color_shader(::gpu::shader * pshader)
   {

      //auto pcontext = gpu_context();
      //::cast < ::gpu_vulkan::device > pgpudevice = pgpucontext->m_pgpudevice;
      pshader->initialize_shader_with_block(
         m_pgpurenderer,
         sequence2_with_uniform_color_vert(),
         //as_memory_block(g_uaAccumulationFragmentShader),
         sequence2_with_uniform_color_frag(),
         //{},
         //{},
         this->input_layout < ::floating_sequence2>()
      );

   }


   void context::initialize_circle_shader(::gpu::shader * pshader)
   {

      //auto pcontext = gpu_context();
      //::cast < ::gpu_vulkan::device > pgpudevice = pgpucontext->m_pgpudevice;
      pshader->initialize_shader_with_block(
         m_pgpurenderer,
         circle_shader_vert(),
         //as_memory_block(g_uaAccumulationFragmentShader),
         circle_shader_frag(),
         //{},
         //{},
         this->input_layout < ::gpu::circle_vertex>()
      );

   }


   void context::initialize_image_shader(::gpu::shader * pshader)
   {

      //auto pcontext = gpu_context();
      //::cast < ::gpu_vulkan::device > pgpudevice = pgpucontext->m_pgpudevice;
      pshader->initialize_shader_with_block(
         m_pgpurenderer,
         _001ImageVertexShaderMemory(),
         //as_memory_block(g_uaAccumulationFragmentShader),
         _001ImageFragmentShaderMemory()
         //,
         //{},
         //{},
         //this->input_layout < ::gpu::circle_vertex>()
      );

   }

   ::pointer <::gpu::model_buffer> context::create_sequence2_uv_fullscreen_quad_model_buffer(::gpu::layer* pgpulayer)
   {

      auto pmodelbufferFullscreenQuad = createø <::gpu::model_buffer>();
      
      pmodelbufferFullscreenQuad->sequence2_uv_create_fullscreen_quad(this, {}, {}, false);
   
      return ::transfer(pmodelbufferFullscreenQuad);

   }


   ::pointer <::gpu::model_buffer> context::create_sequence2_uv_rectangle_quad_model_buffer(::gpu::layer * pgpulayer, const ::i32_rectangle & rectangleQuad, const ::i32_size & sizeQuadRaw)
   {

      auto pmodelbufferFullscreenQuad = createø <::gpu::model_buffer>();

      pmodelbufferFullscreenQuad->sequence2_uv_create_fullscreen_quad(this, rectangleQuad, sizeQuadRaw, false);

      return ::transfer(pmodelbufferFullscreenQuad);

   }


   //::gpu::model_buffer* context::sequence2_uv_fullscreen_quad_model_buffer(::gpu::layer* pgpulayer)
   //{

   //   if (!m_pmodelbufferFullscreenQuad)
   //   {
   //      
   //      auto pmodelbuffer = ::transfer(this->create_sequence2_uv_fullscreen_quad_model_buffer(pgpulayer));
   //      
   //      m_pmodelbufferFullscreenQuad = ::transfer(pmodelbuffer);
   //   }

   //   return m_pmodelbufferFullscreenQuad;

   //}


   //::gpu::model_buffer * context::sequence2_uv_rectangle_quad_model_buffer(::gpu::layer * pgpulayer, const ::i32_rectangle & rectangleQuad, const ::i32_rectangle & rectangleQuadRaw)
   //{

   //   if (!m_pmodelbufferFullscreenQuad)
   //   {

   //      auto pmodelbuffer = ::transfer(this->create_sequence2_uv_fullscreen_quad_model_buffer(pgpulayer));

   //      m_pmodelbufferFullscreenQuad = ::transfer(pmodelbuffer);
   //   }

   //   return m_pmodelbufferFullscreenQuad;

   //}


   //render_target* context::draw2d_render_target()
   //{

   //   return nullptr;

   //}


   //render_target* context::graphics3d_render_target()
   //{

   //   return nullptr;

   //}


   ::pointer<::graphics3d::renderable> context::load_model(const ::gpu::renderable_t & model)
   {

      ::pointer<::graphics3d::renderable> prenderable;

      try
      {

         prenderable = _load_model(model);

         // if (model.m_erenderabletype == ::gpu::e_renderable_type_wavefront_obj)
         // {
         //
         //    prenderable = load_wavefront_obj_renderable(model);
         //
         //    // information("[asset_manager] Successfully loaded OBJ model '{}' from '{}'",
         //    //    model.m_strName,
         //    //    model.m_path);
         //
         // }
         // else if (model.m_erenderabletype == ::gpu::e_renderable_type_gltf)
         // {
         //
         //    //uint32_t flags = entry.get("flags", 0); // Optional flags
         //    //::f32 scale = entry.get("scale", 1.0f); // Optional scale
         //    prenderable = load_gltf_model(model);
         //
         //    //name, path, flags, scale);
         //    // if (entry.get("usage", "") == "skybox" || name == "cube")
         //    // {
         //    //    m_pmodelSkybox = pmodel;
         //    // }
         //
         //    //information("[asset_manager] Successfully loaded glTF model '{}' from '{}'",
         //      // loadmodel.m_strName,
         //       //loadmodel.m_path);
         //
         // }
         // else
         // {
         //
         //    warningf("[context::load_model] Unknown model type '%s' for asset '%s'",
         //       model.m_strRenderableType1.c_str(),
         //       model.m_strName.c_str());
         //
         // }

      }
      catch (const ::exception &e)
      {

         errorf("[asset_manager] Failed to load model '%s': %s", model.m_strName.c_str(), e.get_message().c_str());

      }

      //prenderable->set_emodel(loadmodel.m_emodel);

      //prenderable->set_model_usage(loadmodel.m_emodelusage);

      //
      // if (loadmodel.m_emodelusage == gpu::e_model_usage_default)
      // {
      //
      //    m_prenderableSkybox = prenderable;
      //
      // }

      return prenderable;

   }


   ::pointer<::graphics3d::renderable> context::_load_model(const ::gpu::renderable_t & renderable)
   {

      return {};

   }


   ::pointer<::gpu::texture> context::load_cube_map(
      const ::scoped_string & scopedstrName,
      const ::file::path & path, 
      bool b32)
   {

return {};

   }


   ::pointer<::gpu::texture> context::load_sandbox_texture(const ::scoped_string & scopedstrName,
                                                    const ::file::path & path,
                                                    const ::scoped_string & scopedstrImageFormat)
   {

      return {};

   }

   
   ::pointer<::gpu::texture> context::cubemap_from_hdr(const ::file::path & path)
   {

      return {};

   }


   // ::pointer < ::graphics3d::renderable> context::create_tinyobj_renderable(const ::file::path& path)
   // {
   //
   //    auto pmodel = m_pgraphics3dengineinstance->create_tinyobjloader_model(path);
   //
   //    return pmodel;
   //
   // }

   ::memory context::rgba_from_b_g_vert_memory()
   {

      return {};

   }
   ::memory context::rgba_from_b_g_frag_memory()
   {

      return {};

   }


   ::pointer<::gpu::texture_site> context::rgba_from_b_g(::gpu::texture *pgputextureMetallic,
                                                    ::gpu::texture *pgputextureRoughness)
   {




      if (!m_pgpushaderRgbaFromB_G)
      {


         auto pshaderRgbaFromB_G = createø<::gpu::shader>();

         // m_pshaderBlendRectangle->m_bDisableDepthTest = true;
         pshaderRgbaFromB_G->m_bDisableDepthTest = true;
         // m_pshaderRectangle->m_iColorAttachmentCount = 2;
         pshaderRgbaFromB_G->m_bEnableBlend = false;
         // m_pshaderRectangle->m_bAccumulationEnable = true;


         auto pbindingset = pshaderRgbaFromB_G->binding_set(0);

         auto pbindingMetallic = pbindingset->binding(0);
         pbindingMetallic->m_strUniform = "metallicTex";
         pbindingMetallic->m_ebinding = ::gpu::e_binding_sampler2d;
         auto pbindingRoughness = pbindingset->binding(1);
         pbindingRoughness->m_strUniform = "roughnessTex";
         pbindingRoughness->m_ebinding = ::gpu::e_binding_sampler2d;

         auto pcontext = this;

         pshaderRgbaFromB_G->m_propertiesPushShared.set_properties(::gpu_properties<::rgba_from_b_g_push_constants>());

         pcontext->layout_push_constants(pshaderRgbaFromB_G->m_propertiesPushShared, false);

         //::cast < ::gpu_vulkan::device > pgpudevice = pgpucontext->m_pgpudevice;
         pshaderRgbaFromB_G->initialize_shader_with_block(
            pcontext->m_pgpurenderer, 
            rgba_from_b_g_vert_memory(),
            rgba_from_b_g_frag_memory(),
            pcontext->input_layout<::graphics3d::sequence2_color>());
         m_pgpushaderRgbaFromB_G = pshaderRgbaFromB_G;

      }

      ::gpu::binding_set *pbindingset = m_pgpushaderRgbaFromB_G->binding_set(0);
      ::gpu::binding *pbindingMetallic = m_pgpushaderRgbaFromB_G->binding(0, 0);
      ::gpu::binding *pbindingRoughness = m_pgpushaderRgbaFromB_G->binding(0, 1);

      ::i32 w1 = pgputextureMetallic->width();
      ::i32 h1 = pgputextureMetallic->height();
      ::i32 w2 = pgputextureRoughness->width();
      ::i32 h2 = pgputextureRoughness->height();
      ASSERT(w1 == w2 && h1 == h2);
      (void) w2;
      (void) h2;

      auto pgputexturesiteMetallicRoughness = create_newø<::gpu::texture_site>();
      auto pgputextureMetallicRoughness = createø<::gpu::texture>();
      pgputexturesiteMetallicRoughness->m_pgputextureSite = pgputextureMetallicRoughness;
      ::i32_rectangle r(0, 0, w1, h1);
      ::gpu::texture_attributes textureattributes(::i32_size{w1, h1});
      textureattributes.m_iBitsPerChannel = 8;
      textureattributes.m_iChannelCount = 1;
      textureattributes.m_etexture = ::gpu::e_texture_image;
      textureattributes.m_iSrgb = 0;
      textureattributes.m_iFloat = 0;
      textureattributes.m_iLayerCount = 1;
      textureattributes.m_iMipCount= maximum(pgputextureMetallic->m_textureattributes.m_iMipCount,
         pgputextureRoughness->m_textureattributes.m_iMipCount);
      ::gpu::texture_flags textureflags;
      textureflags.m_bRenderTarget = true;
      textureflags.m_bShaderResource = true;
      pgputextureMetallicRoughness->create_texture(this, textureattributes, textureflags);

                     ::bred::Timer timer;



              auto pgpucommandbuffer = this->beginSingleTimeCommands(m_pgpudevice->graphics_queue());
                     pgputextureMetallicRoughness->set_current_mip(-1);
              pgputextureMetallicRoughness->set_current_layer(0);
                     pgputextureMetallicRoughness->set_state(pgpucommandbuffer,
                                                             ::gpu::e_texture_state_color_attachment);

      ::string strDebugScopeCompute;

      strDebugScopeCompute.format("gpu::context::rgba_from_b_g");

      auto pbindingslotMetallic = m_pgpushaderRgbaFromB_G->binding_slot(0, 0, pbindingMetallic);
      auto pbindingslotRoughness = m_pgpushaderRgbaFromB_G->binding_slot(0, 1, pbindingRoughness);

      construct_newø(pbindingslotMetallic->m_ptexturesite);
      pbindingslotMetallic->m_ptexturesite->m_pgputextureSite= pgputextureMetallic;
      construct_newø(pbindingslotRoughness->m_ptexturesite);
      pbindingslotRoughness->m_ptexturesite->m_pgputextureSite = pgputextureRoughness;

      pgputextureMetallic->set_state(pgpucommandbuffer, ::gpu::e_texture_state_shader_read);
      pgputextureRoughness->set_state(pgpucommandbuffer, ::gpu::e_texture_state_shader_read);

      auto pbindingslotset = m_pgpushaderRgbaFromB_G->binding_slot_set(0, pbindingset);

      for (::i32 iMip = 0; iMip < textureattributes.m_iMipCount; iMip++)
      {
         pgputextureMetallicRoughness->set_current_mip(iMip);
         pgputextureMetallicRoughness->set_current_layer(0);

         pgpucommandbuffer->begin_render(m_pgpushaderRgbaFromB_G, pgputexturesiteMetallicRoughness);


         m_pgpushaderRgbaFromB_G->set_i32("mipLevel", iMip);

         i32_rectangle r;
         r.left = 0;
         r.top = 0;
         r.set_width(pgputextureMetallicRoughness->mip_width());
         r.set_height(pgputextureMetallicRoughness->mip_height());

         pgpucommandbuffer->set_viewport(r);
         m_pgpushaderRgbaFromB_G->push_properties(pgpucommandbuffer);

         pgpucommandbuffer->bind_slot_set(0, pbindingslotset);

         pgpucommandbuffer->draw_vertexes(3);
         pgpucommandbuffer->end_render();
      }

      timer.logDifference("Rendered rgba_from_b_g");
      pgputextureMetallicRoughness->set_current_mip(-1);
      pgputextureMetallicRoughness->set_state(pgpucommandbuffer, ::gpu::e_texture_state_shader_read);
      pgputextureMetallicRoughness->set_ok_flag();

      pgpucommandbuffer.commit();


      return pgputexturesiteMetallicRoughness;

   }



} // namespace gpu


BEGIN_GPU_PROPERTIES(rgba_from_b_g_push_constants)
GPU_PROPERTY("mipLevel", ::gpu::e_type_i32)
END_GPU_PROPERTIES()



