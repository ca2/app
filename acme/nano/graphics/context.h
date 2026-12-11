//
// Created by camilo on 31/01/2022 14:35 <3ThomasBorregaardSorensen!!
//
#pragma once


#include "acme/operating_system/x11/_.h"
#include "acme/prototype/prototype/particle.h"
#include "acme/prototype/geometry2d/size.h"


namespace nano
{


   namespace graphics
   {




      class CLASS_DECL_ACME context :
         virtual public ::particle
      {
      public:
         
         
         ::i32_size     m_size;
         

         context();

         ~context() override;

         
         virtual ::pointer < ::nano::graphics::image > create_bitmap_context(void * pdata,
                                                                    const ::i32_size & size, int iBytesPerRow);
         
         virtual void update_bitmap_context_image(::pointer < ::nano::graphics::image > & pimage);
         
         virtual void set_pen(::nano::graphics::pen * pnanographicspen);
         virtual void set_brush(::nano::graphics::brush * pnanographicsbrush);
         virtual void set_font(::nano::graphics::font * pnanographicsfont);

         virtual void set_blend_mode(enum_blend_mode eblendmode);
         
         virtual void set_smoothing_mode(enum_smoothing_mode esmoothingmode);

         virtual void set_text_rendering_hint(enum_text_rendering_hint etextrenderinghint);

         virtual void clear(const ::color::color & color);

#ifdef HAS_X11
         virtual void create_for_x11(const ::x11::handle_t & handle, ::i32 w, ::i32 h);
#endif

         virtual void create(const ::i32_size & size);

         virtual void resize(const ::i32_size & size);

         virtual void attach(void * posdata, const ::i32_size & size, ::i32 iType);
         virtual void * detach(::i32 iType);

         virtual void on_begin_draw();

         virtual void on_end_draw();


         virtual void draw_text123(const ::scoped_string & scopedstr, const ::f64_rectangle & rectangleText, const ::e_draw_text & edrawtext, const ::e_align & ealign);

         virtual void _draw_text(const ::scoped_string & scopedstr, const ::f64_rectangle & rectangleText, const ::e_draw_text & edrawtext, const ::e_align & ealign);

         virtual ::f64_size get_text_extents(const ::scoped_string & scopedstr);
         virtual ::f64_rectangle get_text_ink_bounds(const ::scoped_string & scopedstr);
         
   
         virtual void rectangle(const ::f64_rectangle & rectangle);
         virtual void ellipse(const ::f64_rectangle &rectangle);
         virtual void line(const ::f64_point &point1, const ::f64_point &point2);

         virtual void draw_icon(::f64 x, ::f64 y, ::f64 cx, ::f64 cy, ::nano::graphics::icon * picon);

         virtual void draw_image(const ::f64_rectangle &rectangle, ::nano::graphics::image * pimage);

         virtual void draw_image(const ::f64_point & point, const ::f64_rectangle &rectangle, ::nano::graphics::image * pimage);

         virtual ::pixmap pixmap();
         //void set_antialias(bool bAntialiasOn);
         
         virtual void translate(::f64 x, ::f64 y);

         virtual void intersect_clip(const ::f64_rectangle & rectangle);
         virtual void reset_clip();

         virtual void do_path(::nano::graphics::path * pnanographicspath);

//         virtual void draw_path(::nano::graphics::path *pnanographicspath, ::nano::graphics::pen *pnanographicspen);
         

      };


   } // namespace graphics


} // namespace nano



