// Created by camilo on 2025-05-31 15:27 <3ThomasBorregaardSørensen!!
#pragma once


#include "acme/constant/gpu.h"
#include "aura/graphics/draw2d/graphics.h"
#include "aura/graphics/draw2d/graphics_pointer.h"
#include "bred/gpu/compositor.h"
#include "bred/gpu/context.h"
#include "bred/gpu/context_lease.h"
#include "bred/gpu/device.h"
#include "bred/gpu/types.h"


namespace gpu
{


   class CLASS_DECL_BRED graphics :
      virtual public ::draw2d::graphics,
      virtual public ::gpu::compositor
   {
   public:


      enum enum_transform_context
      {

         e_transform_context_default,
         e_transform_context_geometry,
         e_transform_context_text,


      };

      //::gpu::context_lock *                     m_pgpucontextlock;
      ::geometry2d::matrix                      m_m1;
      ::gpu::enum_start_layer                   m_estartlayer = ::gpu::e_start_layer_none;
      ::pointer < ::gpu::shader >               m_pshaderSourceRectangle;
      ::pointer < ::gpu::shader >               m_pshaderBlendRectangle;
      ::pointer < ::gpu::shader >               m_pshaderSourceSequence2WithUniformColor;
      ::pointer < ::gpu::shader >               m_pshaderBlendSequence2WithUniformColor;
      ::pointer < ::gpu::shader >               m_pshaderSourceCircle;
      ::pointer < ::gpu::shader >               m_pshaderBlendCircle;
      ::pointer < ::gpu::shader >               m_pshaderBrushFill[2][2];
      ::pointer < ::gpu::shader >               m_pshaderSourceImage;
      ::pointer < ::gpu::shader >               m_pshaderBlendImage;
      map_base < ::draw2d::enum_model, ::pool <::gpu::model_buffer > >   m_mapModelBufferPool;
      ::pointer < ::gpu::shader >         m_pgpushaderTextOut;
      ::pointer < ::gpu::model_buffer >         m_pmodelbufferTextOutDummy;
      ::pointer < ::gpu::model_buffer >         m_pmodelbufferImageDummy;
      //::pointer < ::gpu::shader >                 m_pshaderLine;
      ::collection::index                       m_iGpuContextFrameSerial;
      pool_group *                              m_ppoolgroupFrame;
      //::gpu::context_pointer                    m_pgpucontextOwned;
      ::pointer<::gpu::layer>                   m_pgpulayerBeforeLayerScope;
      ::pointer<::gpu::texture_site>            m_pgputexturesiteTarget;
      ::pointer<::gpu::command_buffer>          m_pgpucommandbufferGpuGraphics;
      bool                                      m_bTargetRenderPassActive;


      graphics();
      ~graphics() override;


      void initialize(::particle* pparticle) override;
      bool _is_ok() const override;
      void set_context_lease(::gpu::context_lease && contextlease);
      //::gpu::context_lease & context_lease();
      
      /// @brief Can be called more than once per before calling end_draw
      /// @param pimageTarget Target image.
      /// @param rectangleFrame Frame rectangle.
      void begin_draw(bool bExternalRendering, ::user::interaction * puserinteraction, const ::i32_rectangle & rectangleFrame, ::image::image * pimageTarget = nullptr) override;

      /// @brief Can be called just once after begin_draw
      void end_draw() override;
      
      void start_frame() override;
      void end_frame() override;


      //::draw2d::frame * draw2d_frame() override;

      //void initialize_draw2d_frame(::user::interaction * puserinteractionTopic) override;
     

      ::gpu::context * gpu_context() override;
      virtual ::gpu::texture * _gpu_target_texture();

      virtual ::gpu::command_buffer * get_gpu_command_buffer();


      ///// @brief Can be called more than once per before calling end_draw
      ///// @param pacmewindowingwindow 
      ///// @param rectangleFrame 
      //void begin_draw(::acme::windowing::window * pacmewindowingwindow, const ::f64_rectangle & rectangleFrame) override;
      //
      ///// @brief Can be called just once per begin_draw
      ///// @param pacmewindowingwindow 
      //void end_draw(::acme::windowing::window * pacmewindowingwindow) override;

      bool is_memory_graphics_pool_compatible(
         ::draw2d::domain * pdraw2ddomain) const override;

      //bool is_memory_graphics_pool_compatible(
        // ::acme::user::interaction * pacmeuserinteractionAffinity) const override;

      void on_acquire_memory_graphics(
         bool bExternalRendering,
   ::image::image * pimage,
   const ::i32_size & size,
                                      ::draw2d::domain * pdraw2ddomain) override;

      void on_release_memory_graphics() override;

      void set_gpu_shader(
         ::gpu::command_buffer * pgpucommandbuffer,
         ::gpu::shader * pgpushader);

      void on_set_target_rectangle(::image::image * pimage) override;

      //void start_layer(::e_graphics egraphics) override;
      //void end_layer(::e_graphics egraphics) override;
      void start_layer(bool bFirstLayer = false, ::user::interaction * puserinteractionTopic = nullptr) override;
      void end_layer(bool bClosingLayer = false) override;
      //void on_start_layer_before_begin_render(::gpu::layer * pgpulayer) override;
      void on_begin_layer_scope() override;
      void on_end_layer_scope() override;
      // void on_begin_layout1() override;
      //void on_end_layout1() override;
      //void on_begin_draw1() override;
      //void on_end_draw1() override;
      virtual void defer_on_new_frame();
      //void gpu_layer_on_before_end_render() override;


      ::image::image_pointer get_current_target_image() override;

      //void on_end_draw(::acme::windowing::window *pacmewindowingwindow) override;


      //void on_set_gpu_context() override;


      //void on_gpu_context_placement_change(
      //   const ::i32_point & pointTarget,
      //   const ::i32_point & pointSource,
      //   const ::i32_size & size,
      //   ::acme::windowing::window *pacmewindowingwindow,
      //   ::draw2d::graphics * pdraw2dgraphics) override;

      virtual ::pool <::gpu::model_buffer >& model_buffer_pool(::draw2d::enum_model epool);
      virtual ::gpu::model_buffer * model_buffer(::draw2d::enum_model epool);
      void update_matrix() override;

      virtual ::geometry2d::matrix context_matrix(enum_transform_context etransformcontext);
      virtual ::geometry2d::matrix context_scale_matrix();


      template < prototype_point POINT >
      POINT& __transform(POINT& p)
      {
         
         m_m1.transform(p);
         
         //p.y = m_pgpucontextOwned->m_rectangle.height() - p.y;
         
         return p;

      }


      ::gpu::circle_vertex &  __transform(::gpu::circle_vertex & vertex)
      {

         m_m1.transform(vertex.position);

         //p.y = m_pgpucontextOwned->m_rectangle.height() - p.y;

         return vertex;

      }


      template < prototype_array POINT_ARRAY >
      POINT_ARRAY& __transform(POINT_ARRAY& a)
      {
         
         for (auto& p : a)__transform(p);

         return a;

      }


      template < prototype_point POINT >
      POINT& context_scale(POINT& p)
      {

         context_scale_matrix().transform(p);

         return p;

      }

      //
      // template < prototype_point POINT >
      // POINT& context_transform(POINT& p)
      // {
      //
      //    context_matrix().transform(p);
      //
      //    return p;
      //
      // }
      //
      //
      // template < prototype_array POINT_ARRAY >
      // POINT_ARRAY& context_transform(POINT_ARRAY& a)
      // {
      //
      //    for (auto& p : a)context_transform(p);
      //
      //    return a;
      //
      // }


      //virtual void context_transform(::f64_point & p, enum_transform_context etransformcontext);

    
      //::f64_size size() const override;

      virtual ::gpu::shader* rectangle_shader();

      virtual ::gpu::shader * sequence2_with_uniform_color_shader();

      virtual ::gpu::shader * circle_shader();

      virtual ::gpu::shader * _001ImageShader();

      virtual ::gpu::enum_topology image_draw_topology() const;

      virtual ::i32 image_draw_vertex_count() const;

      virtual ::gpu::enum_topology text_draw_topology() const;

      virtual ::i32 text_draw_vertex_count() const;

      void thread_select() override;


      void _draw_raw(const ::image::image_drawing & imagedrawing) override;

      void _set(const ::geometry2d::matrix& matrix) override;

      //void send_on_context(::draw2d::graphics_context * pgraphicscontext, const ::procedure& procedure) override;

      //void send_on_context(::draw2d::graphics_context * pgraphicscontext, const ::procedure& procedure) override;

      void send(const ::procedure &procedure) override;

      //template < typename TYPE >
      //void push_on_end_top_frame(::pointer_array < TYPE >& a, const ::pointer < TYPE > & p)
      //{

      //   m_pgpucontextCompositor->m_pgpudevice->m_procedureaOnTopFrameEnd.add(
      //      [this, &a, p]()
      //      {

      //         _synchronous_lock synchronouslock(this->synchronization(), DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);

      //         a.add(p);

      //         //      vkDestroyBuffer(logicalDevice, pmodel->m_vertexBuffer, nullptr);
      //         //      vkFreeMemory(logicalDevice, pmodel->m_vertexMemory, nullptr);

      //      });

      //}
 
      ///void create_offscreen_graphics_for_swap_chain_blitting(::user::interaction* puserinteraction, const ::i32_size& size = {}) override;
      void create_for_window_draw2d(::user::interaction * puserinteraction, const ::i32_size& size) override;
      virtual void defer_create_swap_chain(::user::interaction* puserinteraction);


      // virtual void bind_draw2d_compositor(::gpu::layer * player);
      //virtual void defer_soft_unbind_draw2d_compositor(::gpu::layer * pgpulayer);


      void draw_rectangle(const ::f64_rectangle &rectangle, ::draw2d::pen *pdraw2dpen) override;

      virtual void _fill_quad(const ::f64_point points[4], const ::color::color& color);

      void fill_rectangle(const ::f64_rectangle& rectangle, const ::color::color& color) override;


      void draw_ellipse(const ::f64_rectangle & rectangleParam) override;
      using ::draw2d::graphics::fill_ellipse;
      using ::draw2d::graphics::fill_polygon;
      using ::draw2d::graphics::fill_rectangle;
      void fill_ellipse(const ::f64_rectangle & rectangle) override;
      void fill_polygon(const ::f64_point * points, ::collection::count count) override;
      void fill_rectangle(const ::f64_rectangle & rectangle, ::draw2d::brush * pbrush) override;

      using ::draw2d::graphics::fill;
      void fill(::draw2d::path * ppath) override;
      void fill(::draw2d::path * ppath, ::draw2d::brush * pbrush) override;

      // Tessellators for paths/other shapes can share the complete brush pipeline.
      // Coordinates are untransformed draw2d user coordinates, three per triangle.
      virtual void fill_brush_triangles(const ::f64_point * points, ::collection::count count,
         ::draw2d::brush * pbrush);
      virtual void _fill_brush_triangles(const ::f64_point * points, ::collection::count count,
         ::draw2d::brush * pbrush, const ::f64_rectangle * pellipse);
      virtual ::gpu::shader * brush_fill_shader(bool bPattern);

      using ::draw2d::graphics::line;
      void line(::f64 x1, ::f64 y1, ::f64 x2, ::f64 y2, ::draw2d::pen* pdraw2dpen) override;

      //using ::draw2d::graphics::get_text_extent;
      ::f64_size _get_text_extent(const ::scoped_string& scopedstr) override;


      using ::draw2d::graphics::get_text_metrics;
      void get_text_metrics(::write_text::text_metric* pmetrics) override;


      void text_out(::f64 x, ::f64 yParam, const ::scoped_string& scopedstr) override;


      virtual ::typeface::face* get_face(::write_text::font* pwritetextfont);
      void defer_set_size(const ::i32_size &size) override;

   };


} // namespace gpu



