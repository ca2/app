#include "platform.h"
#include "graphics.h"
#include "bitmap.h"
#include "brush.h"
#include "clip.h"
#include "pen.h"
#include "path.h"
#include "draw2d.h"
#include "drawing.h"
#include "acme/exception/interface_only.h"
#include "acme/parallelization/synchronous_lock.h"
#include "acme/platform/application.h"
#include "acme/prototype/geometry2d/item.h"
#include "acme/prototype/geometry2d/_defer_item.h"
#include "apex/gpu/window_attachment.h"
#include "aura/platform/aura.h"
#include "aura/graphics/draw2d/domain.h"
#include "aura/graphics/draw2d/frame.h"
#include "aura/graphics/graphics/buffer_item.h"
#include "aura/graphics/image/array.h"
#include "aura/graphics/draw2d/window_attachment.h"
#include "aura/graphics/image/image.h"
#include "aura/graphics/image/drawing.h"
#include "aura/graphics/image/context.h"
#include "aura/graphics/write_text/draw_text.h"
#include "aura/graphics/write_text/font_enumeration_item.h"
#include "aura/graphics/write_text/fonts.h"
#include "aura/graphics/write_text/text_out.h"
#include "aura/windowing/window.h"
#include "acme/parallelization/single_lock.h"
#include "acme/prototype/string/str.h"
#include "aura/user/user/interaction.h"
#include "aura/user/user/style.h"
#include "nanosvg/nanosvg.h"
#include "acme/prototype/geometry2d/_defer_item.h"
#include "aura/graphics/write_text/_defer_geometry2d_item.h"


// CLASS_DECL_ACME::string _001_pixmap_diagnostics(const pixmap_t * ppixmap);


#define IMAGE_OK(pimpl) (::is_set(pimpl) && pimpl->area() > 0)

::f64 floor(::f64 d1, ::f64 d)
{

   auto dMod = fmod(d1, d);

   if(dMod >= 0)
   {

      return d1 - dMod;

   }

   return d1;

}


::f64 ceil(::f64 d1, ::f64 d)
{

   auto dMod = fmod(d1, d);

   if (dMod >= 0.0)
   {

      return d1 + d - dMod;

   }

   return d1;

}


namespace draw2d
{




   bool word_break(::draw2d::graphics * pdraw2dgraphics, const ::scoped_string & scopedstrSource, const i32_rectangle & rectangleParam, string & str1, string & str2, ::i32_boolean iEllipsis);


   character_count _EncodeV033(string & str);


   graphics::graphics()
   {

      //m_bCreated = false;
      m_iYFlipHeight = 0;
      //m_bHasCurrentPoint = false;
      //_m_bYFlip = false;
      m_bForWindowDraw2d = false;
      m_bDraw = true;
      m_bHasCurrentPoint = false;
//      m_puserinteraction = nullptr;
      m_bUseImageMipMapsOrResizedImages = false;

      m_pointTranslateOutput.x = 0.;
      m_pointTranslateOutput.y = 0.;
      m_sizeScaleOutput.cx = 1.0;
      m_sizeScaleOutput.cy = 1.0;

      m_sizeScaling.cx = 1.0;
      m_sizeScaling.cy = 1.0;
      m_pointTarget.x = 0.;
      m_pointTarget.y = 0.;

      m_dSizeScaler = 1.0;

      m_pgraphicslease = nullptr;
      
      //m_estatus = success;
      //m_estatusLast = success;

      //m_bAlphaBlend = false;
      m_bBeginDraw = false;
      //m_puserstyle = nullptr;

      //m_bLayoutModified = false;

      m_bOutline = false;

      m_bPat = false;
      m_bStoreThumbnails = true;
      m_pdrawcontext = nullptr;
      //m_dFontFactor = 1.0;
      m_efillmode = e_fill_mode_winding;
      m_ealphamode = e_alpha_mode_none;
      m_ewritetextrendering = ::write_text::e_rendering_undefined;
      m_einterpolationmode = e_interpolation_mode_none;

   }


   graphics::~graphics()
   {

   }


   enum_image_opacity_policy graphics::get_effective_image_opacity_policy() const
   {

      if (m_eimageopacitypolicy != e_image_opacity_policy_inherit)
      {

         return m_eimageopacitypolicy;

      }

      if (!system())
      {

         return e_image_opacity_policy_disabled;

      }

      auto pdraw2d = system()->draw2d();

      if (!pdraw2d)
      {

         return e_image_opacity_policy_disabled;

      }

      return pdraw2d->get_image_opacity_policy();

   }


   void graphics::on_initialize_particle()
   {

      ::aura::simple_chain < ::aura::draw_context >::on_initialize_particle();

      defer_create_synchronization();

   }


   ::acme::draw2d::domain * graphics::acme_draw2d_domain()
   {
      
      if(!m_pacmedraw2ddomain)
      {
         
         ::cast < ::user::interaction > puserinteractionTopic = m_puserinteractionTopic;
         
         if(puserinteractionTopic)
         {
          
            m_pacmedraw2ddomain = puserinteractionTopic->acme_draw2d_domain();
            
         }
         
      }
      
      return m_pacmedraw2ddomain;
      
   }


   ::draw2d::frame * graphics::draw2d_frame()
   {

      if (!m_pdraw2dframe)
      {

         initialize_draw2d_frame();

      }

      return m_pdraw2dframe;
      
   }


   void graphics::initialize_draw2d_frame()
   {
      
      if (m_pdraw2dframe)
      {

         return;

      }

      if (!m_puserinteractionTopic)
      {

         ::string strErrorMessage;

         strErrorMessage = "m_puserinteractionTopic is null";

         error(strErrorMessage);

         throw ::exception(error_wrong_state, strErrorMessage);

      }

      construct_newø(m_pdraw2dframe);

      m_pdraw2dframe->initialize_draw2d_frame(draw2d_domain());

      m_pdraw2dframe->m_pdraw2dwindowattachment = m_puserinteractionTopic->window()->m_pdraw2dwindowattachment;

   }


   bool graphics::is_gpu_oriented()
   {

      return false;

   }


   void graphics::prefer_mapped_image_on_mix()
   {

      //return false;

   }


   ::text::context * graphics::textcontext()
   {

      return m_ptextcontext;

   }


   ::aura::draw_context * graphics::draw_context()
   {
      return m_pdrawcontext;
   }


   bool graphics::is_set()
   {

      return ::is_set(this);

   }


   bool graphics::_is_ok() const
   {

      return ::is_set(this) && this->has_ok_flag();

   }


   bool graphics::use_deferred_gpu_context()
   {

      return true;

   }


   ::draw2d::bitmap * graphics::get_target_bitmap()
   {

      throw ::interface_only();

      return nullptr;

   }


   void graphics::set_target_image(::image::image * pimageTarget)
   {

      //throw ::interface_only();

      m_pimageTarget = pimageTarget;


   }


   ::image::image_pointer graphics::image_source_image(const ::i32_size & sizeDst)
   {
      
      return m_pimageTarget->get_image(sizeDst);

   }


   ::i32_size graphics::image_source_size(const ::f64_size & sizeDst, enum_image_selection eimageselection) const
   {

      return m_pimageTarget->image_source_size(sizeDst, eimageselection);

   }


   ::i32_size graphics::image_source_size() const
   {

      return m_pimageTarget->size();

   }


   //void graphics::start_gpu_layer()
   //{


   //}


   //::i32_rectangle graphics::end_gpu_layer()
   //{

   //   return {};

   //}


   ::user::redraw * graphics::user_redraw()
   {

      return m_puserredraw;

   }


   void graphics::defer_add_graphics_render(::graphics::render* pgpurender)
   {

       

   }


   //void graphics::begin_draw(::image::image * pimageTarget, const ::i32_rectangle & rectangleFrame)
   //{

   //   m_pointTarget = rectangleFrame.origin();

   //   m_sizeTarget = rectangleFrame.size();

   //   m_bTargetRectangleModified = false;

   //   update_matrix();

   //}


   //void graphics::end_draw()
   //{



   //}



   void graphics::start_frame()
   {

      //auto pacmeuserinteraction = m_puserinteractionTopic;

      //if (::is_null(pacmeuserinteraction))
      //{

      //   //return nullptr;

      //   throw ::exception(error_wrong_state);

      //   return;

      //}

      //auto pacmewindowingwindow = pacmeuserinteraction->acme_windowing_window();

      //if (::is_null(pacmewindowingwindow))
      //{

      //   //return nullptr;

      //   throw ::exception(error_wrong_state);

      //   return;

      //}

      //::cast < ::windowing::window > pwindow = pacmewindowingwindow;

      //if (!pwindow)
      //{

      //   //return nullptr;

      //   throw ::exception(error_wrong_state);

      //   return;

      //}

      // Offscreen engines manage their own GPU frames; CPU window drawing does not.
      if (platform_application()->m_bGpu2 && platform_application()->use_gpu_swap_chain())
      {

         auto pwindowattachment = draw2d_frame()->window_attachment();

         if (!pwindowattachment)
         {

            //return nullptr;

            throw ::exception(error_wrong_state);

            return;

         }


         //      auto pgpuwindowattachment = ::gpu::window_attachment::get(pgpucontext);

         pwindowattachment->start_frame();

      }

      //bool bFrameStarted = false;

      //if (pgpuwindowattachment && pgpuwindowattachment->current_frame()->m_egpuframestate != ::gpu::e_gpu_frame_state_began_frame)
      //{

      //   auto & egpuframestate = pgpuwindowattachment->current_frame()->m_egpuframestate;

      //   pgpuwindowattachment->m_pgraphics3dengineinstance = this;

      //   pgpuwindowattachment->start_frame();

      //   bFrameStarted = true;

      //}



   }


   void graphics::end_frame()
   {

      auto pacmeuserinteraction = m_puserinteractionTopic;

      if (::is_null(pacmeuserinteraction))
      {

         //return nullptr;

         throw ::exception(error_wrong_state);

         return;

      }

      auto pacmewindowingwindow = pacmeuserinteraction->acme_windowing_window();

      if (::is_null(pacmewindowingwindow))
      {

         //return nullptr;

         throw ::exception(error_wrong_state);

         return;

      }

      ::cast < ::windowing::window > pwindow = pacmewindowingwindow;

      if (!pwindow)
      {

         //return nullptr;

         throw ::exception(error_wrong_state);

         return;

      }

      // Offscreen engines manage their own GPU frames; CPU window drawing does not.
      if (platform_application()->m_bGpu2 && platform_application()->use_gpu_swap_chain())
      {

         auto pgpuwindowattachment = pwindow->m_papexgpuwindowattachment;

         if (!pgpuwindowattachment)
         {

            //return nullptr;

            throw ::exception(error_wrong_state);

            return;

         }

         pgpuwindowattachment->end_frame();

      }

   }


   void graphics::start_layer(bool bFirstLayer, ::user::interaction * puserinteraction)
   {

      set_alpha_mode(::draw2d::e_alpha_mode_set);

      set_text_rendering_hint(::write_text::e_rendering_system_default);

      //::color::color color(0, 0, 0, 0);

      // fill_rectangle(get_size(), color);

      // return true;

   }


   void graphics::end_layer(bool bClosingLayer)
   {
   
   
   }


   void graphics::on_begin_layer_scope()
   {

      start_layer(false);

   }


   void graphics::on_end_layer_scope()
   {

      end_layer(false);

   }


   //void graphics::on_begin_draw1()
   //{

   //   set_alpha_mode(::draw2d::e_alpha_mode_set);

   //   set_text_rendering_hint(::write_text::e_rendering_system_default);

   //   //::color::color color(0, 0, 0, 0);

   //   //fill_rectangle(get_size(), color);

   //   //return true;

   //}


   void graphics::__on_begin_draw()
   {



   }


   //void graphics::on_end_draw1()
   //{


   //}


   //void *  graphics::get_os_data(::i32 i) const
   //{

   //   return 0;

   //}


   //void graphics::release_os_data_ex(::i32 i, void * p)
   //{

   //}


   void graphics::attach(void * pdata)
   {



      //return false;

   }


   void * graphics::detach()
   {



      return nullptr;

   }


#ifdef WINDOWS_DESKTOP


   void graphics::attach_hdc(hdc hdc)
   {

      throw ::interface_only();

      //return false;

   }


   hdc graphics::detach_hdc()
   {

      throw ::interface_only();

      return nullptr;

   }


   void graphics::AttachPrinter(hdc hdc)
   {

      throw ::interface_only();

      //return false;

   }


   hdc graphics::DetachPrinter()
   {

      throw ::interface_only();

      return nullptr;

   }

#endif


   //oswindow graphics::get_window_handle() const
   //{

   //   if (!m_puserinteraction)
   //   {

   //      return nullptr;

   //   }

   //   ::acme::windowing::window * pacmewindowingwindow = m_puserinteraction->get_safe_oswindow();

   //   if (!oswindow)
   //   {

   //      return nullptr;

   //   }

   //   return oswindow;

   //}


   //::f64_size graphics::i32_size(const ::f64_size & sizeHint) const
   //{

   //   return m_pimage->i32_size(sizeHint);

   //}


   //void graphics::IsPrinting()
   //{



   //   return false;

   //}


   void graphics::thread_select()
   {


   }

//
//   void graphics::update_as_image_render_target(::image::image* pimageTarget, ::acme::user::interaction * pacmeuserinteractionAffinity)
//   {
//
//      m_pimageTarget = pimageTarget;
//
//      auto pdraw2dbitmap = pimageTarget->get_bitmap_as_target();
//
//      create_bitmap_graphics(pdraw2dbitmap, pacmeuserinteractionAffinity);
//
//   }


   void graphics::update_as_image_render_target(::image::image* pimageTarget)
   {

      m_pimageTarget = pimageTarget;

      auto pdraw2dbitmap = pimageTarget->get_bitmap_as_target(this);

      create_bitmap_graphics(pdraw2dbitmap, draw2d_domain());

   }


   void graphics::create_device_context(const ::scoped_string & scopedstrDriverName, const ::scoped_string & scopedstrDeviceName, const ::scoped_string & scopedstrOutput, const void * pInitData)
   {

      __UNREFERENCED_PARAMETER(scopedstrDriverName);

      __UNREFERENCED_PARAMETER(scopedstrDeviceName);

      __UNREFERENCED_PARAMETER(scopedstrOutput);

      __UNREFERENCED_PARAMETER(pInitData);

      //return false;

   }


   void graphics::create_information_context(const ::scoped_string & scopedstrDriverName, const ::scoped_string & scopedstrDeviceName, const ::scoped_string & scopedstrOutput, const void * pInitData)
   {

      __UNREFERENCED_PARAMETER(scopedstrDriverName);

      __UNREFERENCED_PARAMETER(scopedstrDeviceName);

      __UNREFERENCED_PARAMETER(scopedstrOutput);

      __UNREFERENCED_PARAMETER(pInitData);

      //return false;

   }

   
   void graphics::create_window_graphics(::windowing::window * pwindow)
   {

      //__UNREFERENCED_PARAMETER(size);

      //create_memory_graphics({}, nullptr); // create_compatible_graphics(nullptr);
      //if (!create_compatible_graphics(nullptr))
      //{

      //   return false;

      //}

      //return true;

   }


   void graphics::create_offscreen_graphics_for_swap_chain_blitting(::user::interaction * puserinteraction, const ::i32_size& size)
   {

      create_memory_graphics(size, puserinteraction->draw2d_domain());

   }


   void graphics::create_memory_graphics(const ::i32_size & size, ::draw2d::domain * pdraw2ddomain)
   {

      //_create_memory_graphics(size);

      //::i32_size size(sizeParameter);

      if (size.is_empty())
      {

         //size = { 1920, 1080 };

         throw ::exception(error_bad_argument);

      }

      //opengl_create_offscreen_buffer(size);

      _create_memory_graphics(size, pdraw2ddomain);

      set_ok_flag();

   }


   bool graphics::is_memory_graphics_pool_compatible(
      ::draw2d::domain * pdraw2ddomain) const
   {

      return ((graphics *)this)->draw2d_domain() == pdraw2ddomain;

   }


   void graphics::on_set_target_rectangle(::image::image * pimage)
   {

      set_target_rectangle({ pimage->m_point, pimage->m_size });

   }


   void graphics::on_acquire_memory_graphics(
      bool bExternalRendering,
      ::image::image * pimage,
      const ::i32_size & size,
                                             ::draw2d::domain * pdraw2ddomain)
   {
      
      if(::is_set(pdraw2ddomain))
      {
         
         if(::is_null(draw2d_domain()))
         {
            
            set_draw2d_domain(pdraw2ddomain);
            
         }

      }

      if (::is_set(pimage))
      {

         if (m_pimageTarget)
         {

            if (pimage != m_pimageTarget)
            {

               throw ::exception(
                  error_wrong_state,
                  "memory graphics is already bound to an image");

            }

         }

         m_pimageTarget = pimage;

      }
      else
      {

         defer_constructø(m_pimageTarget);

         m_pimageTarget->create_as_descriptor(size, draw2d_domain());

      }

      defer_set_size(size);

      reset_clip();
      //m_pointOrigin = {};

      if (::is_set(pimage))
      {
         
         m_dSizeScaler = pimage->m_dSizeScaler;
         m_pdraw2dbitmap = pimage->m_pdraw2dbitmap;
         on_set_target_rectangle(pimage);

      }
      else
      {

         m_pointTarget.clear();
         m_sizeTarget = size;
         m_pdraw2dbitmap.release();

      }

      set_alpha_mode(::draw2d::e_alpha_mode_none);
      m_pimageAlphaBlend.release();
      m_pdraw2dpen.release();
      m_pdraw2dbrush.release();
      m_pdraw2dregion.release();
      m_pwritetextfont.release();
      m_pwritetextfontDevice.release();

   }


   void graphics::on_release_memory_graphics()
   {

      sync_flush();
      reset_clip();
      //m_pointOrigin = {};
      m_pointTarget = {};
      set_alpha_mode(::draw2d::e_alpha_mode_none);
      m_pimageAlphaBlend.release();
      m_pdraw2dbitmap.release();
      m_pdraw2dpen.release();
      m_pdraw2dbrush.release();
      m_pdraw2dregion.release();
      m_pwritetextfont.release();
      m_pwritetextfontDevice.release();

      if (m_pimageTarget.is_set() && m_pimageTarget->m_pgraphicsOwned != this)
      {
       
         m_pimageTarget.release();
         m_puserinteractionTopic.release();

      }

   }


   void graphics::create_for_window_draw2d(::user::interaction * puserinteraction, const ::i32_size& size)
   {

      m_bForWindowDraw2d = true;

      m_puserinteractionTopic = puserinteraction;

      m_sizeTotal2 = size;

      //_create_memory_graphics(size, puserinteraction);

   }


   void graphics::defer_set_size(const ::i32_size& size)
   {

   }


   void graphics::_create_memory_graphics(const ::i32_size& size, ::draw2d::domain *pdraw2domain)
   {

      __UNREFERENCED_PARAMETER(size);
      __UNREFERENCED_PARAMETER(pdraw2domain);

      ///create_memory_graphics({}, nullptr); // create_compatible_graphics(nullptr);
      //if (!create_compatible_graphics(nullptr))
      //{

      //   return false;

      //}

      //return true;

   }


   //void graphics::create_compatible_graphics(::draw2d::graphics * pdraw2dgraphics)
   //{

   //   __UNREFERENCED_PARAMETER(pdraw2dgraphics);

   //   //return false;

   //}


   void graphics::create_bitmap_graphics(::draw2d::bitmap * pdraw2dbitmap, ::draw2d::domain * pdraw2ddomain)
   {

      __UNREFERENCED_PARAMETER(pdraw2dbitmap);
      __UNREFERENCED_PARAMETER(pdraw2ddomain);

      throw ::interface_only();

   }


   //void graphics::create_window_graphics(const ::operating_system::window & operatingsystemwindow)
   //{

   //   __UNREFERENCED_PARAMETER(operatingsystemwindow);



   //   //return false;

   //}


   //void graphics::set_hint_window_output()
   //{


   //}


   /*   ::i32 graphics::ExcludeUpdateRgn(::windowing::window * pwindow)
      {
         __UNREFERENCED_PARAMETER(pwindow);

      }
      */

   ::i32 graphics::GetDeviceCaps(::i32 nIndex)
   {
      __UNREFERENCED_PARAMETER(nIndex);


      return -1;

   }


   ::f64_point graphics::GetBrushOrg()
   {

      return {};

   }


   void graphics::set_font(::user::interaction * pinteraction, const ::e_element & eelement, const ::user::e_state & estate)
   {

      auto pstyle = pinteraction->get_style(m_puserstyleGraphics);

      auto pwritetextfont = pstyle->get_font(pinteraction, eelement, estate);

      return set(pwritetextfont);

   }


   void graphics::set_solid_color(const ::color::color & color)
   {

      auto pdraw2dbrush = createø < ::draw2d::brush >();

      pdraw2dbrush->create_solid(color);

      return set(pdraw2dbrush);

   }


   ::f64_point graphics::SetBrushOrg(::f64 x, ::f64 y)
   {

      __UNREFERENCED_PARAMETER(x);
      __UNREFERENCED_PARAMETER(y);

      return {};

   }


   ::f64_point graphics::SetBrushOrg(const ::f64_point & point)
   {

      __UNREFERENCED_PARAMETER(point);

      return {};

   }

   /*
      ::i32 graphics::EnumObjects(::i32 nObjectType, ::i32 (CALLBACK* pfn)(LPVOID, lparam), lparam pData)

      {
         __UNREFERENCED_PARAMETER(nObjectType);
         __UNREFERENCED_PARAMETER(pfn);

         __UNREFERENCED_PARAMETER(pData);



         return -1;

      }
      */


   void graphics::set(::draw2d::bitmap * pdraw2dbitmap)
   {

      if (::is_null(pdraw2dbitmap))
      {

         throw ::exception(error_bad_argument);

      }

      m_pdraw2dbitmap = pdraw2dbitmap;

      //return ::error_failed;

   }



   void graphics::set(::draw2d::pen * pdraw2dpen)
   {

      if (::is_null(pdraw2dpen))
      {

         throw ::exception(error_bad_argument);

      }

      m_pdraw2dpen = pdraw2dpen;

   }


   void graphics::set(::draw2d::brush * pdraw2dbrush)
   {

      if (::is_null(pdraw2dbrush))
      {

         throw ::exception(error_bad_argument);

      }

      m_pdraw2dbrush = pdraw2dbrush;

   }


   void graphics::set(::draw2d::region * pregion)
   {

      if (::is_null(pregion))
      {

         throw ::exception(error_bad_argument);

      }

      m_pdraw2dregion = pregion;

   }


   //::color::color graphics::GetNearestColor(const ::color::color & colorColor)
   //{

   //   __UNREFERENCED_PARAMETER(crColor);

   //   return 0;

   //}


   //::u32 graphics::RealizePalette()
   //{


   //   return -1;

   //}

   //void graphics::UpdateColors()
   //{




   //}


   //::i32 graphics::GetPolyFillMode()
   //{



   //   return -1;

   //}


   //::i32 graphics::GetROP2()
   //{



   //   return -1;

   //}


   //::i32 graphics::GetStretchBltMode()
   //{



   //   return -1;

   //}


   //::f64_point graphics::get_origin()
   //{

   //   return ::i32_point((::i32)m_pointOrigin.x, (::i32)m_pointOrigin.y);

   //}


   ::f64_size graphics::get_extents()
   {

      return {};

   }


   ::f64_point graphics::GetWindowOrg()
   {

      return {};

   }


   ::f64_size graphics::GetWindowExt()
   {

      return {};

   }


   //void graphics::_set_origin(const ::f64_point & point)
   //{

   //   _set_origin(point.x, point.y);

   //}


   ::f64_size graphics::set_extents(const ::f64_size & size)
   {

      __UNREFERENCED_PARAMETER(size);

      return ::f64_size(0, 0);

   }


   ::f64_point graphics::SetWindowOrg(const ::f64_point & point)
   {

      __UNREFERENCED_PARAMETER(point);

      return {};

   }


   //::f64_size graphics::set_window_ext(const ::f64_size & size)
   //{

   //   __UNREFERENCED_PARAMETER(size);

   //   return ::f64_size(0, 0);

   //}


   void graphics::DPtoLP(::f64_point * ppoints, ::collection::count nCount)
   {

      __UNREFERENCED_PARAMETER(ppoints);
      __UNREFERENCED_PARAMETER(nCount);

   }


   void graphics::DPtoLP(::f64_rectangle * prectangle)
   {

      __UNREFERENCED_PARAMETER(prectangle);

   }


   void graphics::LPtoDP(::f64_point * ppoints, ::collection::count nCount)
   {

      __UNREFERENCED_PARAMETER(ppoints);
      __UNREFERENCED_PARAMETER(nCount);

   }


   void graphics::LPtoDP(::f64_rectangle * prectangle)
   {

      __UNREFERENCED_PARAMETER(prectangle);

   }


   void graphics::fill_region(::draw2d::region * pregion, ::draw2d::brush * pdraw2dbrush)
   {

      __UNREFERENCED_PARAMETER(pregion);
      __UNREFERENCED_PARAMETER(pdraw2dbrush);

      //return false;

   }


   void graphics::frame_region(::draw2d::region * pregion, ::draw2d::brush * pdraw2dbrush, ::f64 nWidth, ::f64 nHeight)
   {

      __UNREFERENCED_PARAMETER(pregion);
      __UNREFERENCED_PARAMETER(pdraw2dbrush);
      __UNREFERENCED_PARAMETER(nWidth);
      __UNREFERENCED_PARAMETER(nHeight);

      //return false;

   }


   void graphics::invert_region(::draw2d::region * pregion)
   {

      __UNREFERENCED_PARAMETER(pregion);

      //return false;

   }


   void graphics::paint_region(::draw2d::region * pregion)
   {

      __UNREFERENCED_PARAMETER(pregion);

      //return false;

   }


   ::f64_point graphics::current_position()
   {

      return m_pointTarget;

   }


   //void graphics::set_current_point(::f64 x, ::f64 y)
   //{

   //   m_point.x = x;

   //   m_point.y = y;

   //   m_bHasCurrentPoint = true;

   //   //return true;

   //}


   //void graphics::line_to(::f64 x, ::f64 y)
   //{

   //   return draw_line(m_point.x, m_point.y, x, y);

   //}


   void graphics::line(::f64 x1, ::f64 y1, ::f64 x2, ::f64 y2)
   {

      return line(x1, y1, x2, y2, m_pdraw2dpen);

   }


   void graphics::line(::f64 x1, ::f64 y1, ::f64 x2, ::f64 y2, ::draw2d::pen * pdraw2dpen)
   {

      // return draw_line(::f64_point(point1), ::f64_point(point2), pdraw2dpen);
      //return false;

   }


   void graphics::rectangle(const ::f64_rectangle & rectangle)
   {

      //if (fill_rectangle(rectangle))

      fill_rectangle(rectangle);
      //{
      draw_rectangle(rectangle);
      //if (draw_rectangle(rectangle))
   //   {

   //      return true;

   //   }

   //}

   //return false;

   }


   void graphics::frame_pixel_perfect_rectangle(::i32 x, ::i32 y, ::i32 w, ::i32 h, const ::color::color & color, ::i32 width)
   {

      if (m_pimageTarget)
      {

         auto ppixmapImage = m_pimageTarget->map();

         ppixmapImage->frame_pixel_perfect_rectangle(x, y, w, h, color, width);

      }

   }


   void graphics::draw_rectangle(const ::f64_rectangle & rectangle)
   {

      //return draw_rectangle(::f64_rectangle(rectangle), m_pdraw2dpen);
      draw_rectangle(::f64_rectangle(rectangle), m_pdraw2dpen);

   }


   void graphics::draw_rectangle(const ::f64_rectangle & rectangle, ::draw2d::pen * pdraw2dpen)
   {

      throw ::interface_only();

      //return false;

   }


   void graphics::fill_rectangle(const ::f64_rectangle & rectangle)
   {

      fill_rectangle(rectangle, m_pdraw2dbrush);

   }


   void graphics::fill_rectangle(const ::f64_rectangle & rectangle, ::draw2d::brush * pdraw2dbrush)
   {

      //return false;

   }


   void graphics::arc(::f64 x1, ::f64 y1, ::f64 x2, ::f64 y2, ::f64 x3, ::f64 y3, ::f64 x4, ::f64 y4)
   {

      ::f64 x = (x1 + x2) / 2.0;

      ::f64 y = (y1 + y2) / 2.0;

      arc(x1, y1, x2 - x1, y2 - y1, radians(atan2(x3 - x, y3 - y)), radians(atan2(x4 - x, y4 - y)));

   }


   void graphics::arc(const ::f64_rectangle & rectangle, const ::f64_point & pointStart, const ::f64_point & pointEnd)
   {

      arc(rectangle.left, rectangle.top, rectangle.width(), rectangle.height(), pointStart.x, pointStart.y, pointEnd.x, pointEnd.y);

   }


   void graphics::arc(::f64 x, ::f64 y, ::f64 w, ::f64 h, ::f64_angle start, ::f64_angle extends)
   {

      arc(f64_rectangle_dimension(x, y, w, h), start, extends);

   }


   void graphics::arc(const ::f64_rectangle & rectangle, ::f64_angle start, ::f64_angle extends)
   {

      arc(rectangle.left, rectangle.top, rectangle.width(), rectangle.height(), start, extends);

   }


   void graphics::polyline(const ::f64_point_array & pointa)
   {

      polyline(pointa.data(), pointa.size());

   }


   void graphics::polyline(const ::f64_point * ppoints, ::collection::count nCount)
   {

      __UNREFERENCED_PARAMETER(ppoints);

      __UNREFERENCED_PARAMETER(nCount);

      //return false;

   }


   void graphics::frame_rectangle(const ::f64_rectangle & rectangle, ::draw2d::brush * pdraw2dbrush)
   {

      __UNREFERENCED_PARAMETER(rectangle);
      __UNREFERENCED_PARAMETER(pdraw2dbrush);

      //return false;

   }


   void graphics::invert_rectangle(const ::f64_rectangle & rectangle)
   {

      __UNREFERENCED_PARAMETER(rectangle);

      //return false;

   }


   void graphics::Chord(::f64 x1, ::f64 y1, ::f64 x2, ::f64 y2, ::f64 x3, ::f64 y3, ::f64 x4, ::f64 y4)
   {

      __UNREFERENCED_PARAMETER(x1);
      __UNREFERENCED_PARAMETER(y1);
      __UNREFERENCED_PARAMETER(x2);
      __UNREFERENCED_PARAMETER(y2);
      __UNREFERENCED_PARAMETER(x3);
      __UNREFERENCED_PARAMETER(y3);
      __UNREFERENCED_PARAMETER(x4);
      __UNREFERENCED_PARAMETER(y4);

      //return false;

   }


   void graphics::Chord(const ::f64_rectangle & rectangle, const ::f64_point & pointStart, const ::f64_point & pointEnd)
   {

      __UNREFERENCED_PARAMETER(rectangle);
      __UNREFERENCED_PARAMETER(pointStart);
      __UNREFERENCED_PARAMETER(pointEnd);

      //return false;

   }


   void graphics::DrawFocusRect(const ::f64_rectangle & rectangle)
   {

      __UNREFERENCED_PARAMETER(rectangle);

   }


   void graphics::ellipse(const ::f64_rectangle & rectangle)
   {

      //auto ealphamode = m_ealphamode;

      //set_alpha_mode(e_alpha_mode_blend);

      fill_ellipse(rectangle);

      draw_ellipse(rectangle);

      //set_alpha_mode(ealphamode);

      //return bFill && bDraw;

   }


   void graphics::ellipse(::f64 x1, ::f64 y1, ::f64 x2, ::f64 y2)
   {

      fill_ellipse(x1, y1, x2, y2);

      draw_ellipse(x1, y1, x2, y2);

      //return bFill && bDraw;

   }


   void graphics::draw_ellipse(::f64 x1, ::f64 y1, ::f64 x2, ::f64 y2)
   {

      ::f64_rectangle rectangle(x1, y1, x2, y2);

      draw_ellipse(rectangle);

   }


   void graphics::draw_ellipse(const ::f64_rectangle & rectangle)
   {

      return draw_ellipse(rectangle.left, rectangle.top, rectangle.right, rectangle.bottom);

   }


   void graphics::fill_ellipse(::f64 x1, ::f64 y1, ::f64 x2, ::f64 y2)
   {

      ::f64_rectangle rectangle(x1, y1, x2, y2);

      fill_ellipse(rectangle);

   }


   void graphics::fill_ellipse(const ::f64_rectangle & rectangle)
   {

      fill_ellipse(
         rectangle.left,
         rectangle.top,
         rectangle.width(),
         rectangle.height()
      );

      //return false;

   }


   void graphics::Pie(::f64 x1, ::f64 y1, ::f64 x2, ::f64 y2, ::f64 x3, ::f64 y3, ::f64 x4, ::f64 y4)
   {

      __UNREFERENCED_PARAMETER(x1);
      __UNREFERENCED_PARAMETER(y1);
      __UNREFERENCED_PARAMETER(x2);
      __UNREFERENCED_PARAMETER(y2);
      __UNREFERENCED_PARAMETER(x3);
      __UNREFERENCED_PARAMETER(y3);
      __UNREFERENCED_PARAMETER(x4);
      __UNREFERENCED_PARAMETER(y4);

      //return false;

   }


   void graphics::Pie(const ::f64_rectangle & rectangle, const ::f64_point & pointStart, const ::f64_point & pointEnd)
   {

      __UNREFERENCED_PARAMETER(rectangle);
      __UNREFERENCED_PARAMETER(pointStart);
      __UNREFERENCED_PARAMETER(pointEnd);

      //return false;

   }


   void graphics::fill_polygon(const ::f64_point * ppoints, ::collection::count nCount)
   {

      throw ::interface_only();

      //return false;

   }


   void graphics::draw_polygon(const ::f64_point * ppoints, ::collection::count nCount)
   {

      throw ::interface_only();

      //return false;

   }


   void graphics::polygon(const ::f64_point * ppoints, ::collection::count nCount)
   {

      fill_polygon(ppoints, nCount);

      draw_polygon(ppoints, nCount);

      //return bOk1 && bOk2;

   }


   void graphics::poly_polygon(const ::f64_point * ppoints, const ::i32 * pPolyCounts, ::collection::count nCount)
   {

      fill_poly_polygon(ppoints, pPolyCounts, nCount);

      draw_poly_polygon(ppoints, pPolyCounts, nCount);

      //return bOk1 && bOk2;

   }


   void graphics::draw_poly_polygon(const ::f64_point * ppoints, const ::i32 * pPolyCounts, ::collection::count nCount)
   {

      //bool bOk = true;

      for (::i32 i = 0; i < nCount; i++)
      {

         //if (!draw_polygon(ppoints, *pPolyCounts))
         draw_polygon(ppoints, *pPolyCounts);
         //{

         //   bOk = false;

         //}

         ppoints += *pPolyCounts;

         pPolyCounts++;

      }

      // return bOk;

   }


   void graphics::fill_poly_polygon(const ::f64_point * ppoints, const ::i32 * pPolyCounts, ::collection::count nCount)
   {

      //bool bOk = true;

      for (::i32 i = 0; i < nCount; i++)
      {

         //if (!fill_polygon(ppoints, *pPolyCounts))
         fill_polygon(ppoints, *pPolyCounts);
         //{

         //   bOk = false;

         //}

         ppoints += *pPolyCounts;

         pPolyCounts++;

      }

      //return bOk;

   }


   bool graphics::has_blender() const
   {

      return m_pimageAlphaBlend.is_set();

   }


   bool graphics::_draw_blend(const ::image::image_drawing & imagedrawing)
   {

      if (!has_blender())
      {

         throw ::exception(error_bad_argument);

      }

      if (m_bTargetRectangleModified)
      {

         defer_on_target_rectangle_update();

      }

      if (m_pimageAlphaBlend->is_ok())
      {

         ::f64_rectangle rectangleAlphaBlend(m_pointAlphaBlend, m_pimageAlphaBlend->size());

         ::f64_rectangle rectangleIntersect;

         if (rectangleIntersect.intersect(rectangleAlphaBlend, imagedrawing.m_rectangleTarget))
         {

            auto rectangleSource = imagedrawing.source_rectangle();

            auto & rectangleTarget = imagedrawing.m_rectangleTarget;

            ::i32_size size(imagedrawing.m_rectangleTarget.size());

            auto image1 = image()->pool_image(size, draw2d_domain());

            ::image::image_source imagesource(imagedrawing.m_pimagesource, rectangleSource);

            ::f64_rectangle rectangle(size);

            ::image::image_drawing_options imagedrawingoptions(rectangle);

            ::image::image_drawing imagedrawing(imagedrawingoptions, imagesource);

            {

               auto pdraw2dgraphicsImage1 = image1.image()->acquire_graphics();

               pdraw2dgraphicsImage1->set_alpha_mode(::draw2d::e_alpha_mode_set);

               pdraw2dgraphicsImage1->draw(imagedrawing);

            }

            auto x = rectangleTarget.left;

            auto y = rectangleTarget.top;

            i32_point pointDst;

            pointDst.y = (::i32)maximum(0., rectangleIntersect.top - y);

            pointDst.x = (::i32)maximum(0., rectangleIntersect.left - x);

            i32_point pointSrc;

            pointSrc.y = (::i32)maximum(0, y - rectangleAlphaBlend.top);

            pointSrc.x = (::i32)maximum(0, x - rectangleAlphaBlend.left);

            {

               auto ppixmapImage1 = image1.image()->map();

               auto ppixmapImageAlphaBlend = m_pimageAlphaBlend->map();

               ppixmapImage1->blend2(pointDst, ppixmapImageAlphaBlend, pointSrc, rectangleIntersect.size(), 255);

            }

            ::image::image_drawing_options imagedrawingoptionsDrawRaw;

            set_alpha_mode(::draw2d::e_alpha_mode_blend);

            _draw_raw(rectangleTarget, image1.image(), imagedrawingoptionsDrawRaw, ::f64_point());

            return true;

         }

      }

      return false;

   }


   //void graphics::draw(const ::f64_point & point, cursor * pcursor)
   //{
   //
   //   set_alpha_mode(::draw2d::e_alpha_mode_blend);

   //   ::i32_point pointDst(i32_point - pcursor->m_szHotspotOffset);

   //   auto pimage = pcursor->m_pimage;

   //   return draw(::f64_rectangle(pointDst, pimage->size()), pdraw2dgraphicsImage);

   //}


   //void graphics::draw_at(const ::f64_point & pointDst, ::image::image *pimage)
   //{

   //   return draw(::f64_rectangle(pointDst, pimage->get_size()), pdraw2dgraphicsImage);

   //}


   //void graphics::draw_at(const ::f64_point & pointDst, ::image::image_frame * pframe)
   //{

   //   return draw_at(pointDst, pframe->m_pimage);

   //}


   //void graphics::draw_at(const ::f64_point & pointDst, ::draw2d::graphics * pdraw2dgraphics)
   //{

   //   return draw_at(pointDst, pdraw2dgraphics->m_pimage);

   //}


   //void graphics::draw(::image::image *pimage, const ::f64_point & pointSrc)
   //{

   //   return draw(pimage->get_size() - pointSrc, pimage, pointSrc);

   //}


   //void graphics::draw(::image::image_frame * pframe, const ::f64_point & pointSrc)
   //{

   //   return draw(pframe->m_pimage, pointSrc);

   //}


   //void graphics::draw(::draw2d::graphics * pgraphicsSrc, const ::f64_point & pointSrc)
   //{

   //   return draw(pgraphicsSrc->m_pimage, pointSrc);

   //}


   //void graphics::draw(const ::f64_rectangle & rectangleTarget, ::image::image *pimage, const ::f64_point & pointSrc)
   //{

   //   return draw(rectangleTarget, pdraw2dgraphicsImage, pointSrc);

   //}


   //void graphics::draw(const ::f64_rectangle & rectangleTarget, ::image::image_frame * pframe, const ::f64_point & pointSrc)
   //{

   //   return draw(rectangleTarget, pframe->m_pimage, pointSrc);

   //}




   //void graphics::stretch_raw(const ::f64_rectangle & rectangleTarget, ::draw2d::graphics * pgraphicsSrc, const ::f64_rectangle & rectangleSource)
   //{

   //   return false;

   //}


   //void graphics::stretch_blend(const ::f64_rectangle & rectangleDstParam, ::draw2d::graphics * pgraphicsSrc, const ::f64_rectangle & rectangleSrcParam)
   //{

   //   //::f64_rectangle rectangleTarget(rectangleDstParam);

   //   //::f64_rectangle rectangleSource(rectangleSrcParam);

   //   //if (m_pimageAlphaBlend)
   //   //{

   //   //   if (rectangleTarget.left < 0)
   //   //   {

   //   //      rectangleSource.left -= rectangleTarget.left;

   //   //      rectangle.right += rectangle.left;

   //   //      rectangle.left = 0;

   //   //   }

   //   //   if (rectangle.top < 0)
   //   //   {

   //   //      point.y -= rectangle.top;

   //   //      rectangle.bottom += rectangle.top;

   //   //      rectangle.top = 0;

   //   //   }

   //   //   ::f64_rectangle rectangleIntersect(m_pointAlphaBlend, m_pimageAlphaBlend->get_size());

   //   //   if (rectangleIntersect.intersect(rectangleIntersect, rectangle))
   //   //   {

   //   //      // The following commented out code does not work well when there is clipping
   //   //      // and some calculations are not precise
   //   //      //if (m_pimage != nullptr && pgraphicsSrc->m_pimage != nullptr)
   //   //      //{

   //   //      //   const ::f64_point & pointOff = get_origin();

   //   //      //   x += pointOff.x;

   //   //      //   y += pointOff.y;

   //   //      //   return m_ppimage->blend(::i32_point(x, y), pgraphicsSrc->m_pimage, ::i32_point(xSrc, ySrc), m_pimageAlphaBlend, i32_point(m_pointAlphaBlend.x - x, m_pointAlphaBlend.y - y), rectangleBlt.size());

   //   //      //}
   //   //      //else
   //   //      {

   //   //         ::image::image_pointer pimage1;
   //   //         //#ifdef UNIVERSAL_WINDOWS
   //   //         //               g_pimagea.add(pimage1);
   //   //         //#endif

   //   //         pimage1 = create_image(rectangle.size());

   //   //         pdraw2dgraphicsImage1->set_alpha_mode(::draw2d::e_alpha_mode_set);

   //   //         if (!pimage1->from(nullptr, pgraphicsSrc, point, rectangle.size()))
   //   //            return false;

   //   //         pimage1->blend(::i32_point(), m_pimageAlphaBlend,
   //   //            {
   //   //               (::i32)maximum(0, rectangle.left - m_pointAlphaBlend.x),
   //   //               (::i32)maximum(0, rectangle.top - m_pointAlphaBlend.y)
   //   //            }, rectangle.size());

   //   //         draw_image(rectangle, pdraw2dgraphicsImage1);

   //   //      }

   //   //      return true;

   //   //   }



   //   //}

   //   return false;

   //}


   //void graphics::draw_image(const ::f64_rectangle & rectangleTarget, ::draw2d::graphics * pgraphicsSrc)
   //{

   //   if(pgraphicsSrc == nullptr)
   //   {

   //      return false;

   //   }

   //   ::image::image_pointer pimage = pgraphicsSrc->m_pimage;

   //   if(pimage->is_null())
   //   {

   //      return false;

   //   }

   //   ::f64_rectangle rectangleSource(nullptr, pimage->get_size());

   //   return draw_image(rectangleTarget, pgraphicsSrc, rectangleSource);

   //}


   //void graphics::stretch(const ::f64_rectangle & rectangleTarget, ::image::image *pimage, const ::f64_rectangle & rectangleSource)
   //{

   //   return stretch(rectangleTarget, pdraw2dgraphicsImage, rectangleSource.is_null() ? ::f64_rectangle(pimage->rectangle()) : rectangleSource);

   //}


   //void graphics::stretch(const ::f64_rectangle & rectangleTarget, ::image::image_frame * pframe, const ::f64_rectangle & rectangleSource)
   //{

   //   return stretch(rectangleTarget, pframe->m_pimage, rectangleSource);

   //}


   //void graphics::stretch(const ::f64_rectangle & rectangleTarget, ::draw2d::graphics * pgraphicsSrc, const ::f64_rectangle & rectangleSource)
   //{

   //   if (stretch_blend(rectangleTarget, pgraphicsSrc, rectangleSource))
   //   {

   //      return true;

   //   }

   //   if (stretch_raw(rectangleTarget, pgraphicsSrc, rectangleSource))
   //   {

   //      return true;

   //   }

   //   return false;

   //}


   ::color::color graphics::GetPixel(::f64 x, ::f64 y)
   {

      __UNREFERENCED_PARAMETER(x);
      __UNREFERENCED_PARAMETER(y);

      return {};

   }


   ::color::color graphics::GetPixel(const ::f64_point & point)
   {

      __UNREFERENCED_PARAMETER(point);

      return {};

   }


   ::color::color graphics::SetPixel(::f64 x, ::f64 y, const ::color::color & color)
   {

      __UNREFERENCED_PARAMETER(x);
      __UNREFERENCED_PARAMETER(y);
      __UNREFERENCED_PARAMETER(color);

      return {};

   }


   ::color::color graphics::SetPixel(const ::f64_point & point, const ::color::color & color)
   {

      __UNREFERENCED_PARAMETER(point);
      __UNREFERENCED_PARAMETER(color);

      return {};

   }


   ::color::color graphics::blend_pixel(const ::f64_point & point, const ::color::color & color)
   {

      __UNREFERENCED_PARAMETER(point);
      __UNREFERENCED_PARAMETER(color);

      return {};

   }


   //void graphics::text_out(::f64 x, ::f64 y, const ::scoped_string & scopedstrString, character_count nCount)
   //{

   //   return text_out(x, y, string(scopedstrString, nCount));


   //}


   //void graphics::text_out(::f64 x, ::f64 y, const ::scoped_string & scopedstr)
   //{

   //   return text_out((::f64) x, (::f64) y, str);

   //}


   //void graphics::text_out(::f64 x, ::f64 y, const ::scoped_string & scopedstrString, character_count nCount)
   //{

   //   return text_out(x, y, string(scopedstrString, nCount));

   //}


   void graphics::text_out(::f64 x, ::f64 y, const ::scoped_string & scopedstr)
   {

      if (scopedstr.is_empty())
      {

         return;

      }

      if (m_pimageAlphaBlend)
      {

         //if (TextOutAlphaBlend(x, y, block))
         if (TextOutAlphaBlend(x, y, scopedstr))
         {

            return;

         }

      }

      TextOutRaw(x, y, scopedstr);

   }


   void graphics::TextOutRaw(::f64 x, ::f64 y, const ::scoped_string & scopedstr)
   {

      text_out({ x, y }, scopedstr);

   }


   //   bool graphics::TextOutAlphaBlend(::f64 x, ::f64 y, const block & block)
   //   {
   //
   //      if (block.get_size() <= 0)
   //      {
   //
   //         throw ::exception(error_failed);
   //
   //      }
   //
   //      ASSERT(m_pimageAlphaBlend->is_ok());
   //
   //      single_lock synchronouslock(this->synchronization());
   //
   //      // "Reference" implementation for TextOutAlphaBlend
   //
   //      ::f64_rectangle rectangleIntersect(m_pointAlphaBlend, m_pimageAlphaBlend->get_size());
   //
   //      const ::i32_size & size = ::i32_size(get_text_extent((const_char_pointer )block.get_data(), block.get_size()));
   //
   //      ::f64_rectangle rectangleText(i32_point((::i32)x, (::i32)y), size);
   //
   //      if (rectangleIntersect.intersect(rectangleIntersect, rectangleText))
   //      {
   //
   //         ::image::image_pointer pimage1;
   ////#ifdef UNIVERSAL_WINDOWS
   ////            g_pimagea.add(pimage1);
   ////#endif
   //
   //         pimage1 = image()->create_image(rectangleText.size());
   //
   //         pdraw2dgraphicsImage1->set(get_current_font());
   //
   //         pdraw2dgraphicsImage1->set(get_current_brush());
   //
   //         pdraw2dgraphicsImage1->set_alpha_mode(::draw2d::e_alpha_mode_set);
   //
   //         pdraw2dgraphicsImage1->text_out(0, 0, block);
   //
   //         {
   //
   //            ::image::image_source imagesource(m_pimageAlphaBlend, ::f64_rectangle(i32_point((::i32)maximum(0, x - m_pointAlphaBlend.x), (::i32)maximum(0, y - m_pointAlphaBlend.y)), rectangleText.size()));
   //
   //            ::f64_rectangle rectangle(pimage1->rectangle());
   //
   //            ::image::image_drawing_options imagedrawingoptions(rectangle);
   //
   //            ::image::image_drawing imagedrawing(imagedrawingoptions, imagesource);
   //
   //            pdraw2dgraphicsImage1->draw(imagedrawing);
   //
   //         }
   //
   //         {
   //
   //            set_alpha_mode(::draw2d::e_alpha_mode_blend);
   //
   //            ::image::image_source imagesource(pimage1);
   //
   //            ::f64_rectangle rectangle(::f64_rectangle(::f64_point(x, y), rectangleText.size()));
   //
   //            ::image::image_drawing_options imagedrawingoptions(rectangle);
   //
   //            ::image::image_drawing imagedrawing(imagedrawingoptions, imagesource);
   //
   //            draw(imagedrawing);
   //
   //         }
   //
   //         return true;
   //
   //      }
   //
   //      return false;
   //
   //   }


   bool graphics::TextOutAlphaBlend(::f64 x, ::f64 y, const ::scoped_string & scopedstr)
   {

      if (m_bTargetRectangleModified)
      {

         defer_on_target_rectangle_update();

      }


      if (m_pimageAlphaBlend->is_set())
      {

         single_lock synchronouslock(this->synchronization());

         if (scopedstr.is_empty())
         {

            //return false;

            throw ::exception(error_null_pointer);


         }

         // "Reference" implementation for TextOutAlphaBlend

         ::i32_rectangle rectangleAlphaBlend(m_pointAlphaBlend, m_pimageAlphaBlend->size());

         ::i32_rectangle rectangleIntersect;

         const ::f64_size & size = ::f64_size(get_text_extent(scopedstr));

         //size.cx = size.cx * 110 / 100;

         //size.cy = size.cy * 110 / 100;

         ::i32_rectangle rectangleText(i32_point((::i32)x, (::i32)y), size);

         if (rectangleIntersect.intersect(rectangleAlphaBlend, rectangleText))
         {

            ::image::image_pointer pimage1;

            pimage1 = image()->create_image(rectangleText.size(), draw2d_domain());

            {

               auto pdraw2dgraphics = pimage1->acquire_graphics(::draw2d::e_acquire_dont_load, m_puserinteractionTopic);

               pdraw2dgraphics->clear(::color::transparent);

               pdraw2dgraphics->set(get_current_font());

               pdraw2dgraphics->set(get_current_brush());

               pdraw2dgraphics->set_alpha_mode(::draw2d::e_alpha_mode_blend);

               pdraw2dgraphics->set_text_rendering_hint(::write_text::e_rendering_anti_alias);

               pdraw2dgraphics->text_out(0, 0, scopedstr);

            }

            i32_point pointDst;

            pointDst.y = (::i32)maximum(0, rectangleIntersect.top - y);

            pointDst.x = (::i32)maximum(0, rectangleIntersect.left - x);

            i32_point pointSrc;

            pointSrc.y = (::i32)maximum(0, y - rectangleAlphaBlend.top);

            pointSrc.x = (::i32)maximum(0, x - rectangleAlphaBlend.left);

            {

               auto ppixmapImage1 = pimage1->map();

               auto ppixmapImageAlphaBlend = m_pimageAlphaBlend->map();

               auto str1 = _001_image32_diagnostics_t(ppixmapImage1).as_string();

               auto psz1 = str1.c_str();

               information("draw2d::graphics::TextOutAlphaBlend (pixmapImage1) {}", str1);

               ppixmapImage1->blend2(pointDst, ppixmapImageAlphaBlend, pointSrc, rectangleIntersect.size(), 255);

               auto str2 = _001_image32_diagnostics_t(ppixmapImage1).as_string();

               auto psz2 = str2.c_str();

               information("draw2d::graphics::TextOutAlphaBlend (pixmapImage1 After Blend) {}", str2);


            }

            ::image::image_drawing_options imagedrawingoptions;

            set_alpha_mode(::draw2d::e_alpha_mode_blend);

            _draw_raw(rectangleText, pimage1, imagedrawingoptions, ::f64_point());

            return true;

         }

      }

      return false;

   }


   //void graphics::ExtTextOut(::f64 x, ::f64 y, ::u32 nOptions, const ::f64_rectangle & rectangle, const ::scoped_string & scopedstrString, character_count nCount, ::i32 * pDxWidths)
   //{

   //   __UNREFERENCED_PARAMETER(x);
   //   __UNREFERENCED_PARAMETER(y);
   //   __UNREFERENCED_PARAMETER(nOptions);
   //   __UNREFERENCED_PARAMETER(rectangle);
   //   __UNREFERENCED_PARAMETER(scopedstrString);
   //   __UNREFERENCED_PARAMETER(nCount);
   //   __UNREFERENCED_PARAMETER(pDxWidths);

   //   return false;

   //}


   //void graphics::ExtTextOut(::f64 x, ::f64 y, ::u32 nOptions, const ::f64_rectangle & rectangle, const ::scoped_string & scopedstr, ::i32 * pDxWidths)
   //{

   //   __UNREFERENCED_PARAMETER(x);
   //   __UNREFERENCED_PARAMETER(y);
   //   __UNREFERENCED_PARAMETER(nOptions);
   //   __UNREFERENCED_PARAMETER(rectangle);
   //   __UNREFERENCED_PARAMETER(str);
   //   __UNREFERENCED_PARAMETER(pDxWidths);

   //   return false;

   //}


   //::f64_size graphics::TabbedTextOut(::f64 x, ::f64 y, const ::scoped_string & scopedstrString, character_count nCount, ::collection::count nTabPositions, ::i32 * pnTabStopPositions, ::i32 nTabOrigin)
   //{

   //   __UNREFERENCED_PARAMETER(x);
   //   __UNREFERENCED_PARAMETER(y);
   //   __UNREFERENCED_PARAMETER(scopedstrString);
   //   __UNREFERENCED_PARAMETER(nCount);
   //   __UNREFERENCED_PARAMETER(nTabPositions);
   //   __UNREFERENCED_PARAMETER(pnTabStopPositions);
   //   __UNREFERENCED_PARAMETER(nTabOrigin);

   //   return ::f64_size(0, 0);

   //}


   //::f64_size graphics::TabbedTextOut(::f64 x, ::f64 y, const ::scoped_string & scopedstr, ::collection::count nTabPositions, ::i32 * pnTabStopPositions, ::i32 nTabOrigin)
   //{

   //   __UNREFERENCED_PARAMETER(x);
   //   __UNREFERENCED_PARAMETER(y);
   //   __UNREFERENCED_PARAMETER(str);
   //   __UNREFERENCED_PARAMETER(nTabPositions);
   //   __UNREFERENCED_PARAMETER(pnTabStopPositions);
   //   __UNREFERENCED_PARAMETER(nTabOrigin);

   //   return ::f64_size(0, 0);

   //}


   //::f64_size graphics::GetTabbedTextExtent(const_char_pointer pszString, character_count nCount, ::collection::count nTabPositions, ::i32 * pnTabStopPositions)
   //{

   //   __UNREFERENCED_PARAMETER(scopedstrString);
   //   __UNREFERENCED_PARAMETER(nCount);
   //   __UNREFERENCED_PARAMETER(nTabPositions);
   //   __UNREFERENCED_PARAMETER(pnTabStopPositions);

   //   return ::f64_size(0, 0);

   //}


   //::f64_size graphics::GetTabbedTextExtent(const ::scoped_string & scopedstr, ::collection::count nTabPositions, ::i32 * pnTabStopPositions)
   //{

   //   __UNREFERENCED_PARAMETER(str);
   //   __UNREFERENCED_PARAMETER(nTabPositions);
   //   __UNREFERENCED_PARAMETER(pnTabStopPositions);

   //   return ::f64_size(0, 0);

   //}


   //::f64_size graphics::GetOutputTabbedTextExtent(const ::scoped_string & scopedstrString, character_count nCount, ::collection::count nTabPositions, ::i32 * pnTabStopPositions)
   //{

   //   __UNREFERENCED_PARAMETER(scopedstrString);
   //   __UNREFERENCED_PARAMETER(nCount);
   //   __UNREFERENCED_PARAMETER(nTabPositions);
   //   __UNREFERENCED_PARAMETER(pnTabStopPositions);

   //   return ::f64_size(0, 0);

   //}


   //::f64_size graphics::GetOutputTabbedTextExtent(const ::scoped_string & scopedstr, ::collection::count nTabPositions, ::i32 * pnTabStopPositions)
   //{

   //   __UNREFERENCED_PARAMETER(str);
   //   __UNREFERENCED_PARAMETER(nTabPositions);
   //   __UNREFERENCED_PARAMETER(pnTabStopPositions);

   //   return ::f64_size(0, 0);

   //}


   ::u32 graphics::GetTextAlign()
   {

      return -1;

   }


   //::i32 graphics::GetTextFace(count nCount, char_pointer pszFacename)
   //{

   //   __UNREFERENCED_PARAMETER(nCount);
   //   __UNREFERENCED_PARAMETER(scopedstrFacename);

   //   return -1;

   //}


   //::i32 graphics::GetTextFace(string & rString)
   //{
   //
   //   __UNREFERENCED_PARAMETER(rString);

   //   return -1;

   //}


   void graphics::get_text_metrics(::write_text::text_metric * pMetrics)
   {

      if (!m_pwritetextfont)
      {

         throw ::exception(error_wrong_state);

      }

      m_pwritetextfont->defer_update(this);

      *pMetrics = m_pwritetextfont->text_metric(this);
      //m_pwritetextfont->get_os_data(this);

      //memory_copy(pMetrics, &m_pwritetextfont->m_textmetric2, sizeof(*pMetrics));

   }


   void graphics::get_output_text_metrics(::write_text::text_metric * pMetrics)
   {

      __UNREFERENCED_PARAMETER(pMetrics);

      //return false;

   }


   // ::draw2d::graphics_pointer 3.1 Specific functions
   ::u32 graphics::SetBoundsRect(const ::f64_rectangle & rectangleBounds, ::u32 flags)
   {

      __UNREFERENCED_PARAMETER(rectangleBounds);
      __UNREFERENCED_PARAMETER(flags);

      return -1;

   }


   ::u32 graphics::GetBoundsRect(::f64_rectangle * pRectBounds, ::u32 flags)
   {

      __UNREFERENCED_PARAMETER(pRectBounds);
      __UNREFERENCED_PARAMETER(flags);

      return -1;

   }


   void graphics::resize(const ::i32_size & size)
   {


   }


   //#if !defined(LINUX) && !defined(__APPLE__) && !defined(__ANDROID__) && !defined(SOLARIS)
   //
   //
   //   void graphics::ResetDC(const DEVMODE* pDevMode)
   //   {
   //
   //      __UNREFERENCED_PARAMETER(pDevMode);
   //
   //      return false;
   //
   //   }
   //
   //
   //#endif


   //#ifdef WINDOWS_DESKTOP
   //
   //
   //   // ::user::document handling functions
   //   ::i32 graphics::StartDoc(LPDOCINFO pDocInfo)
   //   {
   //
   //      __UNREFERENCED_PARAMETER(pDocInfo);
   //
   //      return -1;
   //
   //   }
   //
   //
   //#endif


   ::i32 graphics::StartPage()
   {

      return -1;

   }


   ::i32 graphics::EndPage()
   {

      return -1;

   }


   ::i32 graphics::AbortDoc()
   {

      return -1;

   }


   ::i32 graphics::EndDoc()
   {

      return -1;

   }


   void graphics::SetPixelV(::f64 x, ::f64 y, const ::color::color & color)
   {

      __UNREFERENCED_PARAMETER(x);
      __UNREFERENCED_PARAMETER(y);
      __UNREFERENCED_PARAMETER(color);

      //return false;

   }


   void graphics::SetPixelV(const ::f64_point & point, const ::color::color & color)
   {

      __UNREFERENCED_PARAMETER(point);
      __UNREFERENCED_PARAMETER(color);

      //return false;

   }


   void graphics::angle_arc(::f64 x, ::f64 y, ::f64 nRadius, ::f64_angle fStartAngle, ::f64_angle fSweepAngle)
   {

      __UNREFERENCED_PARAMETER(x);
      __UNREFERENCED_PARAMETER(y);
      __UNREFERENCED_PARAMETER(nRadius);
      __UNREFERENCED_PARAMETER(fStartAngle);
      __UNREFERENCED_PARAMETER(fSweepAngle);

      //return false;

   }


   void graphics::arc_to(const ::f64_rectangle & rectangle, const ::f64_point & pointStart, const ::f64_point & pointEnd)
   {

      __UNREFERENCED_PARAMETER(rectangle);
      __UNREFERENCED_PARAMETER(pointStart);
      __UNREFERENCED_PARAMETER(pointEnd);

      //return false;

   }


   //::i32 graphics::GetArcDirection()
   //{

   //   return -1;

   //}


   void graphics::poly_polyline(const ::f64_point * ppoints, const ::i32 * pPolyPoints, ::collection::count nCount)
   {

      __UNREFERENCED_PARAMETER(ppoints);

      __UNREFERENCED_PARAMETER(pPolyPoints);

      __UNREFERENCED_PARAMETER(nCount);


      //return false;

   }


   //#ifdef WINDOWS_DESKTOP
   //
   //   void graphics::GetColorAdjustment(LPCOLORADJUSTMENT pColorAdjust)
   //
   //   {
   //      __UNREFERENCED_PARAMETER(pColorAdjust);
   //
   //
   //      return false;
   //   }
   //
   //#endif
   //

   ::draw2d::pen * graphics::get_current_pen()
   {

      return m_pdraw2dpen;

   }


   ::draw2d::brush * graphics::get_current_brush()
   {

      return m_pdraw2dbrush;

   }


   ::draw2d::palette * graphics::get_current_palette()
   {

      return nullptr;

   }


   ::draw2d::bitmap * graphics::get_current_bitmap()
   {

      return m_pdraw2dbitmap;

   }




   void graphics::poly_bezier(const ::f64_point * ppoints, ::collection::count nCount)
   {

      __UNREFERENCED_PARAMETER(ppoints);
      __UNREFERENCED_PARAMETER(nCount);

      //return false;

   }


   void graphics::abort_path()
   {

      //return false;

   }


   void graphics::begin_path()
   {

      //return false;

   }


   void graphics::close_figure()
   {

      //return false;

   }


   void graphics::end_path()
   {

      //return false;

   }


   void graphics::fill_path()
   {

      //return false;

   }


   void graphics::flatten_path()
   {

      //return false;

   }


   ::f32 graphics::GetMiterLimit()
   {

      return false;

   }


   //   ::i32 graphics::GetPath(::f64_point * ppoints, ::u8 * pTypes, ::collection::count nCount)
   //   {
   //
   //      __UNREFERENCED_PARAMETER(ppoints);
   //      __UNREFERENCED_PARAMETER(pTypes);
   //      __UNREFERENCED_PARAMETER(nCount);
   //
   //      return false;
   //
   //   }


   void graphics::SetMiterLimit(::f32 fMiterLimit)
   {

      __UNREFERENCED_PARAMETER(fMiterLimit);

      //return false;

   }


   void graphics::stroke_and_fill_path()
   {

      //return false;

   }


   void graphics::stroke_path()
   {

      //return false;

   }


   void graphics::widen_path()
   {

      //return false;

   }



   void graphics::draw(::draw2d::path* pdraw2dpath)
   {

      draw(pdraw2dpath, m_pdraw2dpen);
      //m_pgraphics->SetSmoothingMode(plusplus::SmoothingModeAntiAlias);
      //m_pgraphics->SetInterpolationMode(plusplus::InterpolationModeHighQualityBicubic);


      //return m_pgraphics->DrawPath(gl2d_pen(),(dynamic_cast < ::draw2d_opengl::path * > (pdraw2dpath))->get_os_path(m_pgraphics)) == plusplus::Status::Ok;
      //return true;

   }


   void graphics::draw(::draw2d::path* pdraw2dpath, ::draw2d::pen* pdraw2dpen)
   {
      bool bLastPoint = false;
      ::f64_point pointLast;
      for (::i32 i = 0; i < pdraw2dpath->m_itema.size(); i++)
      {
         auto& pitem = pdraw2dpath->m_itema[i];

         auto etype = pitem->type();

         switch (etype)
         {
         case  ::draw2d::e_item_line:
         {

            ::cast< ::geometry2d::line_item> plineitem = pitem;
            this->line(plineitem->m_item.m_p1, plineitem->m_item.m_p2, pdraw2dpen);
            //if (!bLastPoint || !pointLast.is_same_by(0.00001, plineitem->m_item.m_p1))
            //{
            //   glVertex3f(
            //      (::f32)plineitem->m_item.m_p1.x,
            //      (::f32)plineitem->m_item.m_p1.y,
            //      0.0f);
            //}
            //glVertex3f(
            //   (::f32)plineitem->m_item.m_p2.x,
            //   (::f32)plineitem->m_item.m_p2.y,
            //   0.0f);
            pointLast = plineitem->m_item.m_p2;
         }
         break;
         default:
            break;

         }

      }
      //return m_pgraphics->DrawPath((::plusplus::Pen *) pdraw2dpen->get_os_data(),(dynamic_cast < ::draw2d_opengl::path * > (pdraw2dpath))->get_os_path(m_pgraphics)) == plusplus::Status::Ok;

      //return true;

   }



   void graphics::fill(::draw2d::path * pdraw2dpath)
   {

      //return false;

   }


   void graphics::fill(::draw2d::path * pdraw2dpath, ::draw2d::brush * pdraw2dbrush)
   {

      //return false;

   }


   void graphics::path(::draw2d::path * pdraw2dpath)
   {

      //bool bOk1 = 
      fill(pdraw2dpath);

      //bool bOk2 = 
      draw(pdraw2dpath);

      //return bOk1 && bOk2;

   }


   void graphics::intersect_clip(::draw2d::path * pdraw2dpath)
   {

   }


   void graphics::set_clip(::draw2d::path * pdraw2dpath)
   {

      reset_clip();

      intersect_clip(pdraw2dpath);

   }


   void graphics::AddMetaFileComment(::u32 nDataSize, const ::u8 * pCommentData)
   {

      __UNREFERENCED_PARAMETER(nDataSize);
      __UNREFERENCED_PARAMETER(pCommentData);

      //return false;

   }


   //#ifdef WINDOWS
   //
   //
   //   void graphics::PlayMetaFile(HENHMETAFILE henhmetafile, const ::f64_rectangle & rectangleBounds)
   //   {
   //
   //      __UNREFERENCED_PARAMETER(henhmetafile);
   //      __UNREFERENCED_PARAMETER(rectangleBounds);
   //
   //      return false;
   //
   //   }
   //
   //
   //#endif


   void graphics::DPtoHIMETRIC(::f64_size * psize)
   {

      __UNREFERENCED_PARAMETER(psize);

   }


   void graphics::HIMETRICtoDP(::f64_size * psize)
   {

      __UNREFERENCED_PARAMETER(psize);

   }


   void graphics::LPtoHIMETRIC(::f64_size * psize)
   {

      ASSERT(is_memory_segment_ok(psize, sizeof(::f64_size)));

      LPtoDP(psize);

      DPtoHIMETRIC(psize);

   }


   void graphics::HIMETRICtoLP(::f64_size * psize)
   {

      ASSERT(is_memory_segment_ok(psize, sizeof(::f64_size)));

      HIMETRICtoDP(psize);

      DPtoLP(psize);

   }


   ::draw2d::brush * graphics::GetHalftoneBrush()
   {

      return nullptr;

   }


   void graphics::fill_rectangle(const ::f64_rectangle & rectangle, const ::color::color & color)
   {

      auto pbrushSolidColor = createø < ::draw2d::brush >();

      pbrushSolidColor->create_solid(color);

      fill_rectangle(rectangle, pbrushSolidColor);

   }


   void graphics::fill_inset_rectangle(const ::f64_rectangle & rectangle, const ::color::color & color)
   {

      auto pbrushSolidColor = createø < ::draw2d::brush >();

      pbrushSolidColor->create_solid(color);

      //if (!
      fill_rectangle(
         {
            rectangle.left + 1,
            rectangle.top + 1,
            rectangle.right - 1,
            rectangle.bottom - 1
         },
         pbrushSolidColor);/*)
      {

         return false;

      }

      return true;*/

   }



   void graphics::fill_solid_rectangle(const ::f64_rectangle & rectangle, const ::color::color & color)
   {

      if (m_bTargetRectangleModified)
      {

         defer_on_target_rectangle_update();

      }

      auto pbrushSolidColor = createø < ::draw2d::brush >();

      pbrushSolidColor->create_solid(color);

      auto smooth_mode = get_smooth_mode();

      if (smooth_mode != e_smooth_mode_none)
      {

         set_smooth_mode(e_smooth_mode_none);

      }

      //if (!fill_rectangle(rectangle, pbrushSolidColor))
      fill_rectangle(rectangle, pbrushSolidColor);
      //{

      //   return false;

      //}

      if (smooth_mode != e_smooth_mode_none)
      {

         set_smooth_mode(smooth_mode);

      }

      //return true;

   }


   void graphics::clear(const ::color::color& color)
   {

      if (m_bTargetRectangleModified)
      {

         defer_on_target_rectangle_update();

      }

      auto alphamode = alpha_mode();

      set_alpha_mode(e_alpha_mode_set);

      ::f64_rectangle rectangle(this->get_target_rectangle());

      fill_solid_rectangle(rectangle, color);

      set_alpha_mode(alphamode);

   }


   void graphics::color_blend_3dRect(const i32_rectangle & rectangleParam, const ::color::color & colorTopLeft, const class ::opacity & opacityTopLeft, const class ::color::color & colorBottomRight, const class ::opacity & opacityBottomRight)
   {

      if (m_bTargetRectangleModified)
      {

         defer_on_target_rectangle_update();

      }

      ::i32_rectangle rectangle(rectangleParam);

      ::i32 x = rectangle.left;
      ::i32 y = rectangle.top;
      ::i32 cx = rectangle.width();
      ::i32 cy = rectangle.height();

      //auto estatus1 = 
      fill_rectangle({ i32_point(x, y), i32_size(cx - 1, 1) }, colorTopLeft & opacityTopLeft);

      //auto estatus2 = 
      fill_rectangle({ i32_point(x, y), i32_size(1, cy - 1) }, colorTopLeft & opacityTopLeft);

      //auto estatus3 = 
      fill_rectangle({ i32_point(x + cx - 1, y + 1), i32_size(1, cy - 1) }, colorBottomRight & opacityBottomRight);

      //auto estatus4 =
      fill_rectangle({ i32_point(x + 1, y + cy - 1), i32_size(cx - 1, 1) }, colorBottomRight & opacityBottomRight);

      //return estatus1 && estatus2 && estatus3 && estatus4 ;

   }



   void graphics::draw_inset_3d_rectangle(const ::f64_rectangle & rectangle, const ::color::color & colorTopLeft, const ::color::color & colorBottomRight, ::f64 dWidth, const ::e_border & eborder)
   {

      if (m_bTargetRectangleModified)
      {

         defer_on_target_rectangle_update();

      }

      auto smooth_mode = get_smooth_mode();

      if (smooth_mode != e_smooth_mode_none)
      {

         set_smooth_mode(e_smooth_mode_none);

      }

      ::f64 pixelsize = 1.0;
      ::f64 halfpixel = pixelsize/ 2.0;

      //if (eborder & e_border_all)
      //{


      //}
      //else
      {

         if (eborder & e_border_top)
         {

            fill_rectangle(f64_rectangle_dimension(floor(rectangle.left, pixelsize), floor(rectangle.top, pixelsize), ceil(rectangle.width(), pixelsize), ceil(dWidth, pixelsize)), colorTopLeft);

         }

         if (eborder & e_border_left)
         {

            fill_rectangle(f64_rectangle_dimension(
               floor(rectangle.left, pixelsize),
               floor(rectangle.top, pixelsize) + ceil(eborder & e_border_top ? dWidth : 0, pixelsize),
               ceil(dWidth, pixelsize),
               ceil(rectangle.height(), pixelsize) - ceil(eborder & e_border_top ? dWidth : 0, pixelsize)),
               colorTopLeft);
            //{

            //   return false;

            //}

         }

         if (eborder & e_border_bottom)
         {

            fill_rectangle(f64_rectangle_dimension(
               floor(rectangle.left, pixelsize) + ceil(eborder & e_border_left ? dWidth : 0, pixelsize),
               ceil(rectangle.bottom, pixelsize) - ceil(dWidth, pixelsize),
               ceil(rectangle.width(), pixelsize) - ceil(eborder & e_border_left ? dWidth : 0, pixelsize),
               ceil(dWidth, pixelsize)), 
               colorBottomRight);
            //{

            //   return false;

            //}

         }

         if (eborder & e_border_right)
         {

            //if (!
            fill_rectangle(
               ::f64_rectangle_dimension(
                  ceil(rectangle.right, pixelsize) - ceil(dWidth, pixelsize),
                  floor(rectangle.top, pixelsize) + ceil(eborder & e_border_top ? dWidth : 0, pixelsize),
                  ceil(dWidth, pixelsize),
                  ceil(rectangle.height(), pixelsize) - ceil(eborder & e_border_top ? dWidth : 0, pixelsize) - ceil(eborder & e_border_bottom ? dWidth : 0, pixelsize)),
               colorBottomRight);
            //{

            //   return false;

            //}

         }

         if (smooth_mode != e_smooth_mode_none)
         {

            set_smooth_mode(smooth_mode);

         }

      }

      ///return true;

   }


   void graphics::draw_inset_rectangle(const ::f64_rectangle & rectangle, const ::color::color & color, ::f64 dWidth, const ::e_border & eborder)
   {

      draw_inset_3d_rectangle(rectangle, color, color, dWidth, eborder);

   }


   void graphics::frame_rectangle(const ::f64_rectangle & rectangle, const ::color::color & color, const ::e_border & eborder)
   {

      auto rectangleFrame(rectangle);

      rectangleFrame.inflate(1.0);

      //if (!
      draw_inset_rectangle(rectangleFrame, color, 1.0, eborder);
      //{

      //   return false;

      //}

      //return true;
   }


   //      void graphics::assert_ok() const
   //   {
   //
   //
   //
   //   }
   //
   //
   //   void graphics::dump(dump_context & dumpcontext) const
   //   {
   //
   //      __UNREFERENCED_PARAMETER(dumpcontext);
   //
   //
   //
   //   }


   void graphics::destroy()
   {

      //auto estatusOsData =


      //destroy_os_data();

      //auto estatusDestroy =
      ::aura::simple_chain < ::aura::draw_context >::destroy();
      ::image::image_drawer::destroy();
      ::write_text::drawer::destroy();


      //return estatusOsData && estatusDestroy;

      //m_pdraw2dhost.release();

      m_pgraphicsbufferitem.release();

      m_pdraw2dbitmap.release();

      m_pdraw2dbrush.release();

      m_pdraw2dpen.release();

      m_pwritetextfont.release();

      m_pwritetextfontDevice.release();

      m_puserredraw.release();

      m_pgraphicsgraphics.release();

      m_puserstyleGraphics.release();

      m_pimageTarget.release();

      m_ptask.release();
      
      m_ptextcontext.release();

      m_puserinteractionTopic.release();

   }


   //void graphics::destroy_os_data()
   //{

   //   clear_os_data();

   //}


   bool graphics::is_y_flip()
   {

      return false;

   }


   ::f64 graphics::size_scaler()
   {
   
      return m_dSizeScaler;
      
   }


   void graphics::set_size_scaler(::f64 dSizeScaler)
   {
      
      m_dSizeScaler = dSizeScaler;
      
   }


   ::f32 graphics::get_density_dpi()
   {

      if (!m_puserinteractionTopic)
      {

         auto pdraw2ddomain = acme_draw2d_domain();

         return pdraw2ddomain ? pdraw2ddomain->get_density_dpi() : 96.0f;

      }

      return m_puserinteractionTopic->get_density_dpi_for_window();

   }


   ::f32 graphics::point_pixel(::f32 fSize)
   {

      return get_density_dpi() * fSize / 72.0f;

   }


   void graphics::send(const ::procedure & procedure)
   {

      ::cast < ::user::interaction > puserinteraction = m_puserinteractionTopic;

      puserinteraction->send([procedure]()
         {

            procedure();

         });

   }


   void graphics::DeleteDC()
   {



      //return false;

   }


   //::i32 graphics::StartDoc(const ::scoped_string & scopedstrDocName)

   //{

   //   __UNREFERENCED_PARAMETER(scopedstrDocName);




   //   return -1;

   //}


   ::i32 graphics::save_graphics_context()
   {

      return -1;
   }


   void graphics::restore_graphics_context(::i32)
   {

      //return false;

   }


   ::draw2d::object * graphics::set_stock_object(::i32)
   {

      return nullptr;

   }





   //::draw2d::palette* graphics::SelectPalette(::draw2d::palette *, bool)
   //{

   //   return nullptr;

   //}


   //::i32 graphics::SetPolyFillMode(::i32 nPolyFillMode)
   //{

   //   __UNREFERENCED_PARAMETER(nPolyFillMode);

   //   return -1;

   //}


   //::i32 graphics::SetROP2(::i32 nDrawMode)
   //{

   //   __UNREFERENCED_PARAMETER(nDrawMode);

   //   return -1;

   //}


   //   ::i32 graphics::set_interpolation_mode(::i32 nStretchMode)
   //   {
   //
   //      __UNREFERENCED_PARAMETER(nStretchMode);
   //
   //      return -1;
   //
   //   }


      //::i32 graphics::SetGraphicsMode(::i32 iMode)
      //{

      //   __UNREFERENCED_PARAMETER(iMode);

      //   return -1;

      //}


   //#ifdef WINDOWS
   //
   //   void graphics::SetWorldTransform(const XFORM* pXform)
   //   {
   //
   //      __UNREFERENCED_PARAMETER(pXform);
   //
   //      return false;
   //
   //   }
   //
   //   void graphics::ModifyWorldTransform(const XFORM* pXform, ::u32 iMode)
   //   {
   //
   //      __UNREFERENCED_PARAMETER(pXform);
   //      __UNREFERENCED_PARAMETER(iMode);
   //
   //      return false;
   //
   //   }
   //
   //#endif

      //::i32 graphics::SetMapMode(::i32 nMapMode)
      //{

      //   __UNREFERENCED_PARAMETER(nMapMode);

      //   return -1;

      //}


   // void graphics::reset_impact_area()
   // {
   //
   //    //m_pointOrigin.x = 0;
   //    //m_pointOrigin.y = 0;
   //
   //    update_matrix();
   //
   // }
   //
   //
   // void graphics::place_impact_area(::f64 x, ::f64 y, ::f64 w, ::f64 h)
   // {
   //
   //    m_pointOrigin.x = x;
   //
   //    //auto sizeImpact = impact_size();
   //
   //    //if (_m_bYFlip)
   //    //{
   //
   //    //   m_pointOrigin.y = sizeImpact.height() - (y + h);
   //
   //    //}
   //    //else
   //    {
   //
   //       m_pointOrigin.y = y;
   //
   //    }
   //
   //    m_sizeTarget = { w, h };
   //
   //    update_matrix();
   //
   // }
   //
   //
   // void graphics::place_impact_area(const ::f64_point& pointImpactArea, const ::f64_size& sizeImpactArea)
   // {
   //
   //    place_impact_area(
   //       pointImpactArea.x,
   //       pointImpactArea.y,
   //       sizeImpactArea.width(),
   //       sizeImpactArea.height());
   //
   // }
   //
   //
   // void graphics::place_impact_area(const ::f64_rectangle& rectangleImpactArea)
   // {
   //
   //    place_impact_area(rectangleImpactArea.top_left(), rectangleImpactArea.size());
   //
   // }
   //
   //
   // void graphics::shift_impact_area(::f64 dx, ::f64 dy, ::f64 w, ::f64 h)
   // {
   //
   //    m_pointOrigin.x += dx;
   //
   //    auto sizeOffset = size();
   //
   //    //if (_m_bYFlip)
   //    //{
   //
   //    //   m_pointOrigin.y = sizeOffset.height() - (m_pointOrigin.y - dy + h);
   //
   //    //}
   //    //else
   //    //{
   //
   //       m_pointOrigin.y += dy;
   //
   //    //}
   //
   //    m_sizeImpact2 = { w, h };
   //
   //    update_matrix();
   //
   // }
   //
   //
   // void graphics::shift_impact_area(const ::f64_size& shiftImpactArea, const ::f64_size& sizeImpactArea)
   // {
   //
   //    shift_impact_area(
   //       shiftImpactArea.cx,
   //       shiftImpactArea.cy,
   //       sizeImpactArea.width(),
   //       sizeImpactArea.height());
   //
   // }
   //
   //
   // void graphics::shift_impact_area(const ::f64_rectangle& rectangleImpactArea)
   // {
   //
   //    shift_impact_area(rectangleImpactArea.top_left(), rectangleImpactArea.size());
   //
   // }
   //

   // ::f64_size graphics::impact_size()
   // {
   //
   //    if (m_sizeImpact2.is_empty())
   //    {
   //
   //       return m_sizeTotal2;
   //
   //    }
   //
   //    return m_sizeImpact2;
   //
   // }


   // ::f64_size graphics::size() const
   // {
   //
   //    if (m_pimage)
   //    {
   //
   //       return m_pimage->size();
   //
   //    }
   //    else
   //    {
   //
   //       return m_sizeTotal2;
   //
   //    }
   //
   // }

   //
   //
   // void graphics::_x_offset(::f64 dx)
   // {
   //
   //    m_pointTarget.x += dx;
   //
   // }
   //
   //
   // void graphics::x_offset(::f64 dx)
   // {
   //
   //    _x_offset(dx);
   //
   //    update_matrix();
   //
   // }
   //
   //
   // void graphics::_y_offset(::f64 dy)
   // {
   //
   //    m_pointTarget.y += dy;
   //
   // }
   //
   //
   // void graphics::y_offset(::f64 dy)
   // {
   //
   //    _y_offset(dy);
   //
   //    update_matrix();
   //
   // }
   //
   //
   // void graphics::offset(::f64 dx, ::f64 dy)
   // {
   //
   //    _offset(dx, dy);
   //
   //    update_matrix();
   //
   // }
   //
   //
   // void graphics::_offset(::f64 dx, ::f64 dy)
   // {
   //
   //    _x_offset(dx);
   //
   //    _y_offset(dy);
   //
   // }
   //
   //
   // void graphics::offset(const ::f64_size& size)
   // {
   //
   //    _offset(size.cx, size.cy);
   //
   //    update_matrix();
   //
   // }


   void graphics::reset_target_rectangle()
   {

      m_pointTarget.clear();

      m_sizeTarget = m_sizeTotal2;

      m_bTargetRectangleModified = false;

      update_matrix();

   }


   void graphics::on_target_rectangle_update()
   {

      update_matrix();

   }


   ::f64_size graphics::get_scaling()
   {

      return m_sizeScaling;

   }


   //::f64_point graphics::offset_origin(::f64 nWidth, ::f64 nHeight)
   //{

   //   ::shift_int(nWidth, nHeight)(m_pointOrigin);

   //   update_matrix();

   //   return m_pointOrigin;

   //}


   //virtual void shift_impact_area(const ::f64_point& pointImpactArea, const ::f64_size& sizeImpactArea);
   //virtual void shift_impact_area(const ::f64_rectangle& rectangleImpactArea);



   ::f64_size graphics::set_extents(::f64 x, ::f64 y)
   {

      __UNREFERENCED_PARAMETER(x);

      __UNREFERENCED_PARAMETER(y);

      return ::f64_size(0, 0);

   }


   ::f64_size graphics::scale_extents(::f64 xNum, ::f64 xDenom, ::f64 yNum, ::f64 yDenom)
   {

      m_sizeScaling *= xNum / xDenom;

      update_matrix();

      return m_sizeScaling;

   }


   ::f64_point graphics::SetWindowOrg(::f64 x, ::f64 y)
   {

      __UNREFERENCED_PARAMETER(x);
      __UNREFERENCED_PARAMETER(y);

      return {};

   }


   ::f64_point graphics::offset_window_org(::f64 nWidth, ::f64 nHeight)
   {

      __UNREFERENCED_PARAMETER(nWidth);

      __UNREFERENCED_PARAMETER(nHeight);

      return {};

   }


   //::f64_size graphics::set_window_ext(::f64 x, ::f64 y)
   //{

   //   __UNREFERENCED_PARAMETER(x);
   //   __UNREFERENCED_PARAMETER(y);

   //   return ::f64_size(0, 0);

   //}


   //::f64_size graphics::scale_window_ext(::f64 xNum, ::f64 xDenom, ::f64 yNum, ::f64 yDenom)
   //{

   //   __UNREFERENCED_PARAMETER(xNum);
   //   __UNREFERENCED_PARAMETER(xDenom);
   //   __UNREFERENCED_PARAMETER(yNum);
   //   __UNREFERENCED_PARAMETER(yDenom);

   //   return ::f64_size(0, 0);

   //}


   //::i32 graphics::get_clip_box(::f64_rectangle * i32_rectangle)
   //{

   //   __UNREFERENCED_PARAMETER(rectangle);

   //   return -1;

   //}


   ::i32 graphics::get_clip_box(::f64_rectangle & rectangle)
   {

      //::f64_rectangle rectangle;

      //::i32 iClip = get_clip_box(rectangle);

      //::copy_rect(prectangle, &rectangle);

      //return iClip;

      return 0;

   }


   //   ::i32 graphics::ExcludeClipRect(::f64 x1, ::f64 y1, ::f64 x2, ::f64 y2)
   //   {
   //
   //      __UNREFERENCED_PARAMETER(x1);
   //      __UNREFERENCED_PARAMETER(y1);
   //      __UNREFERENCED_PARAMETER(x2);
   //      __UNREFERENCED_PARAMETER(y2);
   //
   //      return -1;
   //
   //   }
   //
   //
   //   ::i32 graphics::ExcludeClipRect(const ::f64_rectangle & rectangle)
   //   {
   //
   //      __UNREFERENCED_PARAMETER(rectangle);
   //
   //
   //
   //      return -1;
   //
   //   }
   //
   //
   //   ::i32 graphics::IntersectClipRect(::f64 x1, ::f64 y1, ::f64 x2, ::f64 y2)
   //   {
   //
   //      ::f64_rectangle rectangle;
   //
   //      rectangle.left = x1;
   //      rectangle.top = y1;
   //      rectangle.right = x2;
   //      rectangle.bottom = y2;
   //
   //      return IntersectClipRect(rectangle);
   //
   //   }
   //
   //
   //   ::i32 graphics::IntersectClipRect(const ::f64_rectangle & rectangleParam)
   //   {
   //
   //      auto pregion = createø < ::draw2d::region > ();
   //
   //      pregion->create_rect(rectangleParam);
   //
   //      if(m_pdraw2dregion)
   //      {
   //
   //         auto pregionOld = m_pdraw2dregion;
   //
   //         constructø(m_pdraw2dregion);
   //
   //         m_pdraw2dregion->combine(pregionOld, pregion, ::draw2d::e_combine_intersect, this);
   //
   //      }
   //      else
   //      {
   //
   //         m_pdraw2dregion = pregion;
   //
   //      }
   //
   //      //m_pdraw2dregion->defer_update(this, 0);
   //
   //      on_apply_clip_region();
   //
   //      return 0;
   //
   //   }
   //
   //
   //   ::i32 graphics::OffsetClipRgn(::f64 x, ::f64 y)
   //   {
   //
   //      if(m_pdraw2dregion)
   //      {
   //
   //         m_pdraw2dregion->m_pointOffset += ::i32_size(x, y);
   //
   //         m_pdraw2dregion->set_modified();
   //
   //         on_apply_clip_region();
   //
   //      }
   //
   //      return 0;
   //
   //   }
   //
   //
   //   ::i32 graphics::OffsetClipRgn(const ::i32_size & size)
   //   {
   //
   //      return OffsetClipRgn(size.cx, size.cy);
   //
   //   }


   void graphics::on_apply_clip_region()
   {

   }


   //   ::i32 graphics::OffsetClipRgn(const ::i32_size & size)
   //   {
   //
   //      throw ::not_implemented();
   //      return 0;
   //
   //      /*
   //       ::i32 nRetVal = ERROR;
   //       if(get_handle1() != nullptr && get_handle1() != get_handle2())
   //       nRetVal = ::OffsetClipRgn(get_handle1(), size.cx, size.cy);
   //       if(get_handle2() != nullptr)
   //       nRetVal = ::OffsetClipRgn(get_handle2(), size.cx, size.cy);
   //       return nRetVal;
   //       */
   //   }
   //   ::i32 graphics::OffsetClipRgn(::f64 x, ::f64 y)
   //   {
   //
   //      __UNREFERENCED_PARAMETER(x);
   //      __UNREFERENCED_PARAMETER(y);
   //
   //
   //
   //      return -1;
   //
   //   }


   //   ::i32 graphics::OffsetClipRgn(const ::i32_size & size)
   //   {
   //
   //      __UNREFERENCED_PARAMETER(size);
   //
   //
   //
   //      return -1;
   //
   //   }


   ::u32 graphics::SetTextAlign(::u32 nFlags)
   {
      __UNREFERENCED_PARAMETER(nFlags);

      return -1;
   }

   //::i32 graphics::SetTextJustification(::i32 nBreakExtra, ::i32 nBreakCount)
   //{
   //   __UNREFERENCED_PARAMETER(nBreakExtra);
   //   __UNREFERENCED_PARAMETER(nBreakCount);

   //   return -1;
   //}

   //::i32 graphics::SetTextCharacterExtra(::i32 nCharExtra)
   //{
   //   __UNREFERENCED_PARAMETER(nCharExtra);

   //   return -1;
   //}

   //::u32 graphics::SetMapperFlags(::u32 dwFlag)
   //{
   //   __UNREFERENCED_PARAMETER(dwFlag);

   //   return -1;
   //}

   ::u32 graphics::GetLayout()
   {

      return -1;
   }

   ::u32 graphics::SetLayout(::u32 dwSetLayout)
   {
      __UNREFERENCED_PARAMETER(dwSetLayout);

      return -1;
   }

   /////////////////////////////////////////////////////////////////////////////
   // Advanced Win32 GDI functions

   void graphics::arc_to(::f64 x1, ::f64 y1, ::f64 x2, ::f64 y2, ::f64 x3, ::f64 y3, ::f64 x4, ::f64 y4)
   {
      __UNREFERENCED_PARAMETER(x1);
      __UNREFERENCED_PARAMETER(y1);
      __UNREFERENCED_PARAMETER(x2);
      __UNREFERENCED_PARAMETER(y2);
      __UNREFERENCED_PARAMETER(x3);
      __UNREFERENCED_PARAMETER(y3);
      __UNREFERENCED_PARAMETER(x4);
      __UNREFERENCED_PARAMETER(y4);

      //return false;
   }

   //::i32 graphics::SetArcDirection(::i32 nArcDirection)
   //{
   //   __UNREFERENCED_PARAMETER(nArcDirection);

   //   return -1;
   //}


   void graphics::polydraw(const ::f64_point * ppoints, const ::u8 * pTypes, ::collection::count nCount)
   {

      __UNREFERENCED_PARAMETER(ppoints);
      __UNREFERENCED_PARAMETER(pTypes);
      __UNREFERENCED_PARAMETER(nCount);

      //return false;

   }


   void graphics::polyline_to(const ::f64_point * ppoints, ::collection::count nCount)
   {

      __UNREFERENCED_PARAMETER(ppoints);
      __UNREFERENCED_PARAMETER(nCount);

      //return false;

   }


   void graphics::poly_bezier_to(const ::f64_point * ppoints, ::collection::count nCount)
   {

      __UNREFERENCED_PARAMETER(ppoints);
      __UNREFERENCED_PARAMETER(nCount);

      //return false;

   }


   void graphics::SelectClipPath(::i32 nMode)
   {

      __UNREFERENCED_PARAMETER(nMode);

      //return false;

   }


   void graphics::reset_clip()
   {

      //return ::success;

   }


   ::draw2d::region * graphics::defer_get_os_data(::pointer < ::geometry2d::region > & pregion)
   {

      ::pointer < ::draw2d::region > pdraw2dregion = pregion;

      if (!pdraw2dregion)
      {

         constructø(pdraw2dregion);

         //pdraw2dregion->m_eregion = pregion->m_eregion;

         pdraw2dregion->m_pitem = pregion->m_pitem;

         pregion = pdraw2dregion;

      }

      return pdraw2dregion;

   }


   //   void graphics::add_clipping_shapes(const ::pointer_array < ::draw2d::region > & regiona)
   //   {
   //
   //      for(auto & pregion : regiona)
   //      {
   //
   //         _set_clipping_shape(pregion, true);
   //
   //      }
   //
   //      //return ::success;
   //
   //   }


   //   void graphics::set_clipping(::draw2d::region* pregion)
   //   {
   //
   //      if(::is_null(pregion))
   //      {
   //
   //         return;
   //
   //      }
   //
   //      if(!pregion->m_pitem)
   //      {
   //
   //         return;
   //
   //      }
   //
   //      _set_clipping_shape(pregion, true);
   //
   //   }
   //
   //
   //   void graphics:: intersect_clip_with_union_of_simple_shapes_of(const ::pointer_array < geometry2d::item > & itema)
   //   {
   //
   //      for(auto & pitem : itema)
   //      {
   //
   //         _add_simple_shape(pitem);
   //
   //      }
   //
   //      _intersect_clip();
   //
   //   }
   //

   void graphics::intersect_clip(clip * pclip)
   {

      for (auto & pclipgroup : *pclip)
      {

         intersect_clip(pclipgroup);

      }

   }


   void graphics::intersect_clip(clip_group * pclipgroup)
   {

      for (auto & pclipitem : *pclipgroup)
      {

         _add_clip_item(pclipitem);

      }

      _intersect_clip();

   }


   void graphics::_add_clip_item(clip_item * pclipitem)
   {

      switch (pclipitem->clip_item_type())
      {
      case e_clip_item_rectangle: {
         auto pcliprectangle =dynamic_cast<::draw2d::clip_rectangle *>(pclipitem);
         auto & rectangle = pcliprectangle->m_item;
         _add_shape(rectangle);
      }
         break;
      case e_clip_item_ellipse: {
         auto pclipellipse =dynamic_cast<::draw2d::clip_ellipse *>(pclipitem);
         auto & ellipse = pclipellipse->m_item;
         _add_shape(ellipse);
         break;
      }
      case e_clip_item_polygon: {
         auto pclippolygon =dynamic_cast<::draw2d::clip_polygon *>(pclipitem);
         auto & polygon = pclippolygon->m_item;
         _add_shape(polygon);
      }
         break;
      default:
         break;
      };

   }




   bool graphics::_add_simple_shape(::geometry2d::item * pitem)
   {

      if (::is_null(pitem))
      {

         return false;

      }

      switch (pitem->type())
      {
      case e_item_none:
         return true;
      case e_item_intersect_clip:
         _intersect_clip();
         return true;
      case e_item_rectangle:
         _add_shape(pitem->cast < ::geometry2d::rectangle_item >()->m_item);
         return true;
      case e_item_ellipse:
         _add_shape(pitem->cast < ::geometry2d::ellipse_item >()->m_item);
         return true;
         //      case e_shape_lines:
         //         return _add_shape(shape.shape < ::lines >());
      case e_item_polygon:
         _add_shape(pitem->cast < ::geometry2d::polygon_item >()->m_polygon);
         return true;
      default:
         return false;
      }

   }


   //   void graphics::_set_clipping_shape(::draw2d::region * pregion, bool bAdd)
   //   {
   //
   //      if (::is_null(pregion))
   //      {
   //
   //         return;
   //
   //      }
   //
   //      if (::is_null(pregion->m_pitem))
   //      {
   //
   //         return;
   //
   //      }
   //
   //      if(_add_simple_shape(pregion->m_pitem))
   //      {
   //
   //         _clip(bAdd);
   //
   //      }
   //      else if(pregion->m_pitem->type() == e_item_combine)
   //      {
   //
   //         ::pointer < ::geometry2d::combine_item > pcombineitem = pregion->m_pitem;
   //
   //         _set_clipping_shape(defer_get_os_data(pcombineitem->m_pregion1), bAdd);
   //
   //         bool bAdd2 = bAdd;
   //
   //         if(pcombineitem->m_ecombine == e_combine_exclude)
   //         {
   //
   //            bAdd2 = !bAdd2;
   //
   //         }
   //
   //         _set_clipping_shape(defer_get_os_data(pcombineitem->m_pregion2), bAdd2);
   //
   //      }
   //
   //   }


   void graphics::_clip(bool bAdd)
   {

      if (bAdd)
      {

         _intersect_clip();

      }
      else
      {

         _eo_clip();

      }

   }


   void graphics::_intersect_clip()
   {

      throw ::interface_only();

      //throw ::interface_only();

   }


   void graphics::_eo_clip()
   {

      throw ::interface_only();

      //throw ::interface_only();

   }


   void graphics::_add_shape(const ::f64_rectangle & rectangle)
   {

      throw ::interface_only();

      //throw ::interface_only();

   }


   //void graphics::_add_shape(const ::f64_rectangle & rectangle)
   //{
   //
   //   throw ::interface_only();
   //
   //   throw ::interface_only();
   //
   //}


   //void graphics::_add_shape(const ::f64_ellipse & ellipse)
   //{
   //
   //   throw ::interface_only();
   //
   //   throw ::interface_only();
   //
   //}


   void graphics::_add_shape(const ::f64_ellipse & ellipse)
   {

      throw ::interface_only();

      //throw ::interface_only();

   }


   //void graphics::_add_shape(const ::i32_polygon & i32_polygon)
   //{
   //
   //   throw ::interface_only();
   //
   //   throw ::interface_only();
   //
   //}


   void graphics::_add_shape(const ::f64_polygon_base & polygon)
   {

      throw ::interface_only();

      //throw ::interface_only();

   }


   void graphics::intersect_clip(const ::f64_rectangle & rectangle)
   {

      _add_shape(rectangle);

      _intersect_clip();

   }


   void graphics::intersect_clip(const ::f64_ellipse & ellipse)
   {

      _add_shape(ellipse);

      _intersect_clip();

   }


   void graphics::intersect_clip(const ::f64_polygon_base & polygon)
   {

      _add_shape(polygon);

      _intersect_clip();

   }


   //   void graphics::intersect_clip(const ::f64_ellipse & ellipse)
   //   {
   //
   //      throw interface_only();
   ////      //auto estatus =
   ////
   ////      ::pointer<::draw2d::region>pregion;
   ////
   ////      _add_clipping_shape(ellipse, pregion);
   ////
   ////      //if(!estatus)
   ////      //{
   ////      //
   ////      //   return estatus;
   ////      //
   ////      //}
   ////
   ////      //estatus =
   ////
   ////      _intersect_clip();
   ////
   ////      //if(!estatus)
   ////      //{
   ////      //
   ////      //   return estatus;
   ////      //
   ////      //}
   ////      //
   ////      //return estatus;
   //
   //   }


      //void graphics::intersect_clip(const ::i32_polygon & i32_polygon)
      //{
      //
      //   auto estatus = _add_shape(i32_polygon);
      //   
      //   if(!estatus)
      //   {
      //    
      //      return estatus;
      //      
      //   }
      //   
      //   estatus = _intersect_clip();
      //   
      //   if(!estatus)
      //   {
      //    
      //      return estatus;
      //      
      //   }
      //   
      //   return estatus;
      //
      //}


   //   void graphics::intersect_clip(const ::f64_polygon_base & polygon)
   //   {
   //
   //      ::pointer<::draw2d::region>pregion;
   //
   //      //auto estatus = 
   //      _add_clipping_shape(polygon, pregion);
   //      //
   //      //if(!estatus)
   //      //{
   //      // 
   //      //   return estatus;
   //      //   
   //      //}
   //      //
   //      //estatus =
   //      _intersect_clip();
   //      
   //      //if(!estatus)
   //      //{
   //      // 
   //      //   return estatus;
   //      //   
   //      //}
   //      //
   //      //return estatus;
   //
   //   }




   //   ::i32 graphics::SelectClipRgn(::draw2d::region * pregion, enum_combine ecombine)
   //   {
   //
   //      if(pregion != nullptr)
   //      {
   //
   //         auto pregionOld = m_pdraw2dregion;
   //
   //         constructø(m_pdraw2dregion);
   //
   //         m_pdraw2dregion->combine(pregionOld, pregion, ecombine);
   //
   //         m_pdraw2dregion = pregion;
   //
   //      }
   //
   //      on_apply_clip_region();
   //
   //      return 0;
   //
   //   }


   //#ifdef WINDOWS
   //
   //   void graphics::PlayMetaFile(HMETAFILE hMF)
   //   {
   //      __UNREFERENCED_PARAMETER(hMF);
   //
   //      return false;
   //   }
   //
   //#endif

      /////////////////////////////////////////////////////////////////////////////
      // Coordinate transforms

   void graphics::LPtoDP(::f64_size * psize)
   {

      __UNREFERENCED_PARAMETER(psize);

   }


   void graphics::DPtoLP(::f64_size * psize)
   {

      __UNREFERENCED_PARAMETER(psize);

   }


   ::collection::count graphics::get_character_extent(f64_array & daLeft, f64_array & daRight, const ::scoped_string & scopedstr, character_count iStart, character_count iCount)
   {

      daLeft.erase_all();

      daRight.erase_all();

      if (scopedstr.length() <= 0)
      {

         return 0;

      }

      if (iCount == 0)
      {

         return 0;

      }

      if (iStart < 0)
      {

         iStart = 0;

      }

      if (iStart > scopedstr.length())
      {

         return 0;

      }

      if (iCount < 0)
      {

         iCount = scopedstr.length() - iStart;

      }

      if (iStart + iCount > scopedstr.length())
      {

         iCount = scopedstr.length() - iStart;

         if (iCount <= 0)
         {

            return 0;

         }

      }

      iCount++;

      character_count iRange = 0;

      character_count iAsciiCharCount = 0;

      character_count iLen;

      const_char_pointer pszStart = scopedstr.begin();

      const_char_pointer psz = pszStart;

      ::f64 dLeft = 0.0;

      while (*psz && iRange < iStart + iCount)
      {

         const_char_pointer pszNext = unicode_next(psz);

         if (pszNext == nullptr)
         {

            break;

         }

         iLen = pszNext - psz;

         iAsciiCharCount += iLen;
         
         if(iAsciiCharCount > 120)
         {
          
            information() << "iLen > 120";
            
         }
         
         ::string_array_base stra;
         
         stra.add_lines({ scopedstr.begin(), iAsciiCharCount });
         
         ::string strLastLine = stra.last();
         
         auto dRight = get_text_extent(strLastLine).cx;

         for(::i32 i = 0; i < iLen; i++)
         {
            
            daLeft.add(dLeft);
            
            daRight.add(dRight);
            
         }

         iRange++;

         if (*pszNext == '\0')
         {

            break;

         }

         psz = pszNext;
         
         dLeft = dRight;

      }

      return daLeft.get_size();

   }


   ::f64_size graphics::GetTextBegin(const ::scoped_string & scopedstr, character_count iIndex)
   {

      return get_text_extent(scopedstr, iIndex);

   }


   //::f64_size graphics::get_text_extent(const_char_pointer pszString, character_count nCount, character_count iIndex)
   //{

   //   return get_text_extent(scopedstrString, iIndex);

   //}


   //::f64_size graphics::get_text_extent(const_char_pointer pszString, character_count nCount)
   //{

   //   return get_text_extent(scopedstrString, nCount));

   //}


   ::f64_size graphics::_get_text_extent(const ::scoped_string& scopedstr)
   {

      throw ::interface_only();

      return {};

   }


   ::f64_size graphics::get_text_extent(const scoped_string & scopedstr)
   {

      auto size = _get_text_extent(scopedstr);

      return size;

   }


   ::f64_size graphics::get_text_extent(const scoped_string & scopedstr, ::collection::index iIndex)
   {

      auto size = _get_text_extent(scopedstr, iIndex);

      return size;

   }


   ::f64_size graphics::_get_text_extent(const scoped_string & scopedstr, ::collection::index iIndex)
   {

      auto size = _get_text_extent(scopedstr(0, iIndex));

      return size;

   }


   //void graphics::get_text_extent(::f64_size & size, const_char_pointer pszString)
   //{

   //   ::f64_size sz = get_text_extent(string(scopedstrString), nCount, iIndex);

   //   size.cx = sz.cx;
   //   size.cy = sz.cy;

   //   //return true;

   //}


   //void graphics::get_text_extent(::f64_size & size, const_char_pointer pszString)
   //{

   //   ::f64_size sz = get_text_extent(string(scopedstrString), nCount);

   //   size.cx = sz.cx;
   //   size.cy = sz.cy;

   //   //return true;

   //}


   //void graphics::get_text_extent(::f64_size & size, const ::scoped_string & scopedstr)
   //{

   //   ::f64_size sz = get_text_extent(scopedstr);

   //   size.cx = sz.cx;

   //   size.cy = sz.cy;

   //}


   //::f64_size graphics::GetOutputTextExtent(const_char_pointer pszString, character_count nCount)
   //{

   //   __UNREFERENCED_PARAMETER(scopedstrString);
   //   __UNREFERENCED_PARAMETER(nCount);

   //   return ::f64_size(0, 0);

   //}


   //::f64_size graphics::GetOutputTextExtent(const ::scoped_string & scopedstr)
   //{

   //   __UNREFERENCED_PARAMETER(str);

   //   return ::f64_size(0, 0);

   //}


   void graphics::draw_text(const ::scoped_string & scopedstr, const ::f64_rectangle & rectangleParam, const ::e_align & ealign, const ::e_draw_text & edrawtext)
   {

      ::f64_rectangle rectangle(rectangleParam);

      _001DrawText(scopedstr, rectangle, ealign, edrawtext, false);

   }


   void graphics::_005DrawText(const ::scoped_string & scopedstr, ::f64 x, ::f64 y)
   {

      if (scopedstr.is_empty())
      {

         return;

      }

      auto textmetric = get_text_metrics();

      auto dLineHeight = textmetric.get_line_height();

      auto dBaselineDistance = textmetric.m_dInternalLeading + textmetric.m_dAscent;

      string_array_base straLine;

      straLine.add_lines(scopedstr, true);

      for (auto & strLine : straLine)
      {

         auto dBaseline = y + dBaselineDistance;

         if (strLine.has_character())
         {

            text_out(x, dBaseline - textmetric.m_dAscent, strLine);

         }

         y += dLineHeight;

      }

   }


   //void graphics::draw_text(const ::scoped_string & scopedstrParam, const ::f64_rectangle & rectangleParam, const ::e_align & ealign, const ::e_draw_text & edrawtext)
   //{

   //   ::f64_rectangle rectangle(rectangleParam);

   //   return _001DrawText(strParam, rectangle, ealign, edrawtext, false);

   //}


   void graphics::_001DrawText(const ::scoped_string & scopedstrParam, ::f64_rectangle & rectangleParam, const ::e_align & ealign, const ::e_draw_text & edrawtext, bool bMeasure)
   {

      string str(scopedstrParam);

      ::f64_size size = get_text_extent(str);

      ::f64 Δx;

      ::f64 Δy;

      if (ealign & e_align_right)
      {

         Δx = rectangleParam.right - rectangleParam.left - size.cx;

      }
      else if (ealign & e_align_horizontal_center)
      {

         Δx = ((rectangleParam.right - rectangleParam.left) - (size.cx)) / 2.0;

      }
      else
      {

         Δx = 0.;

      }

      if (ealign & e_align_bottom)
      {

         Δy = rectangleParam.bottom - rectangleParam.top - size.cy;

      }
      else if (ealign & e_align_vertical_center)
      {

         Δy = ((rectangleParam.bottom - rectangleParam.top) - (size.cy)) / 2.0;

      }
      else
      {

         Δy = 0.;

      }

      if (edrawtext & e_draw_text_expand_tabs)
      {

         str.replace_with("        ", "\t");

      }
      else
      {

         str.replace_with(" ", "\t");

      }

      if (edrawtext & e_draw_text_single_line)
      {

         str.replace_with("", "\r");

         str.replace_with("", "\n");

         text_out(rectangleParam.left + Δx, rectangleParam.top + Δy, str);

      }
      else
      {

         auto size = get_text_extent(str);

         string_array_base stra;

         stra.add_lines(str);

         ::i32 offsety = 0;

         for (auto & str : stra)
         {

            auto size1 = get_text_extent(str);

            text_out(rectangleParam.left + Δx, rectangleParam.top + Δy + offsety, str);

            offsety += (::i32)size1.cy;

         }

      }

      //return 1;

   }


#ifndef UNIVERSAL_WINDOWS


   void graphics::draw_text_ex(const ::scoped_string & scopedstr, const ::f64_rectangle & rectangle, const ::e_align & ealign, const ::e_draw_text & edrawtext)
   {

      __UNREFERENCED_PARAMETER(scopedstr);
      __UNREFERENCED_PARAMETER(rectangle);
      __UNREFERENCED_PARAMETER(ealign);
      __UNREFERENCED_PARAMETER(edrawtext);

      //return false;

   }


#endif



   void graphics::set_alpha_mode(enum_alpha_mode ealphamode)
   {

      m_ealphamode = ealphamode;

      //return true;

   }


   void graphics::set_smooth_mode(enum_smooth_mode esmoothmode)
   {

      m_esmoothmode = esmoothmode;

      //return true;

   }


   void graphics::set_interpolation_mode(enum_interpolation_mode einterpolationmode)
   {

      m_einterpolationmode = einterpolationmode;

      //return true;

   }


   void graphics::set_compositing_quality(enum_compositing_quality ecompositingquality)
   {

      m_ecompositingquality = ecompositingquality;

      //return true;

   }



   void graphics::set_text_rendering_hint(::write_text::enum_rendering etextrenderinghint)
   {

      m_ewritetextrendering = etextrenderinghint;

      //return true;

   }


   enum_smooth_mode graphics::get_smooth_mode()
   {

      return m_esmoothmode;

   }


   void graphics::blur(bool bExpand, ::f64 dRadius, const ::f64_rectangle & rectangle)
   {



      //return false;

   }


   void graphics::set_solid_pen(::f64 dWidth, const ::color::color & color)
   {

      defer_constructø(m_pdraw2dpen);

      m_pdraw2dpen->create_solid(dWidth, color);

      //return true;

   }


   //memory_graphics::memory_graphics(enum_create) :
   //   graphics_pointer(e_create)
   //{

   //   m_p->create_memory_graphics({}, nullptr); // create_compatible_graphics(nullptr);

   //}


   //memory_graphics::~memory_graphics()
   //{

   //}


   //::f64 graphics::get_dpix()
   //{

   //   return 96.0;

   //}


   //::f64 graphics::get_dpiy()
   //{

   //   return 96.0;

   //}


   void graphics::set_fill_mode(::draw2d::enum_fill_mode efillmode)
   {

      m_efillmode = efillmode;

   }


   ::draw2d::enum_fill_mode graphics::get_fill_mode()
   {

      return m_efillmode;

   }


   void graphics::flush()
   {

      //return true;

   }


   void graphics::sync_flush()
   {

      return flush();

   }


   //::f64_size graphics::size() const
   //{

   //   if (::is_null(m_pimage))
   //   {

   //      return ::f64_size();

   //   }

   //   return m_pimage->get_size();

   //}


   ::f64_rectangle graphics::get_image_drawer_rectangle() const
   {

      return get_target_rectangle();

   }


   void graphics::invert()
   {

      throw ::interface_only();

   }


   void graphics::fill_channel(::i32 iByte, ::color::enum_channel echannel)
   {

      throw ::interface_only();

   }



   //=============================================================================
   //
   // draw_round_rect()
   //
   // Purpose:     Draws a rounded i32_rectangle with a solid pen
   //
   // Parameters:  pGraphics  - [in]   pointer to the Graphics device
   //          i32_rectangle        - [in]   Rect that defines the round i32_rectangle boundaries
   //          color    - [in]   Color value for the brush
   //          radius      - [in]  radius of the rounded corner
   //          width    - [in]  width of the border
   //
   // Returns:     None
   //


   void graphics::draw_round_rectangle(const ::f64_rectangle & rectangle, ::draw2d::pen * pdraw2dpen, ::f64 dRadius)
   {

      auto radius2 = dRadius * 2.0;

      if (radius2 > rectangle.width() || radius2 > rectangle.height())
      {

         return;

      }

      auto pdraw2dpath = createø < ::draw2d::path >();

      pdraw2dpath->add_round_rectangle(rectangle, dRadius, e_border_all);

      draw(pdraw2dpath, pdraw2dpen);

   }


   void graphics::draw_round_rectangle(const ::f64_rectangle & rectangle, ::draw2d::pen * pdraw2dpen, ::f64 dRadius, const ::e_border & eborder)
   {

      if (eborder == e_border_all)
      {

         draw_round_rectangle(rectangle, pdraw2dpen, dRadius);

         return;

      }
      else if (eborder & e_border_all)
      {

         auto radius2 = dRadius * 2.0;

         if (radius2 > rectangle.width() || radius2 > rectangle.height())
         {

            return;

         }

         auto pdraw2dpath = createø < ::draw2d::path >();

         pdraw2dpath->add_round_rectangle(rectangle, dRadius, eborder);

         draw(pdraw2dpath, pdraw2dpen);

      }

      //return true;

   }


   //=============================================================================
   //
   // draw_round_rect()
   //
   // Purpose:     Draws a rounded i32_rectangle with a solid pen
   //
   // Parameters:  pGraphics  - [in]   pointer to the Graphics device
   //          i32_rectangle        - [in]   Rect that defines the round i32_rectangle boundaries
   //          color    - [in]   Color value for the brush
   //          radius      - [in]  radius of the rounded corner
   //          width    - [in]  width of the border
   //
   // Returns:     None
   //
   //void graphics::draw_round_rect(const ::f64_rectangle & rectangleParam, const ::color::color & color, ::f64 radius, const ::e_border & eborder)
   //{

   //   ::f64_rectangle rectangle(rectangleParam);

   //   auto pdraw2dpen = createø < ::draw2d::pen > ();

   //   pdraw2dpen->create_solid(1.0, color);

   //   draw_round_rect(rectangle, pen, radius);

   //      rectangle.inflate(1, 0);

   //      draw_round_rect(rectangle, pen, radius);

   //      //rectangle.inflate(0, 1);

   //      //draw_round_rect(rectangle, pen, dia / 2);

   //   }

   //   return true;

   //}


   //void graphics::draw_round_top_left(const ::f64_rectangle & rectangle, ::draw2d::pen  * pdraw2dpen, ::i32 radius, const ::e_border & eborder)
   //{

   //   auto pdraw2dpath = createø < ::draw2d::path > ();

   //   //pdraw2dpath->begin_figure(false, ::draw2d::e_fill_mode_winding);

   //   pdraw2dpath->begin_figure();

   //   pdraw2dpath->add_round_top_left(rectangle, 2 * radius);

   //   pdraw2dpath->close_figure();

   //   draw(pdraw2dpath, pdraw2dpen);

   //   return true;

   //}


   //void graphics::draw_round_top_left(const ::f64_rectangle & rectangleParam, const ::color::color & color, ::i32 radius, ::f64 width, const ::e_border & eborder)
   //{

   //   ::f64_rectangle rectangle(rectangleParam);

   //   ::i32 dia = 2 * radius;

   //   auto pdraw2dpen = createø < ::draw2d::pen > ();

   //   pdraw2dpen->create_solid(1.0, color);

   //   draw_round_top_left(rectangle, pen, radius);


   //   for (::i32 i = 1; i<width; i++)
   //   {
   //      dia++;

   //      // left stroke
   //      rectangle.deflate(1, 0);

   //      draw_round_top_left(rectangle, pen, dia / 2);

   //      // up stroke
   //      rectangle.deflate(0, 1);

   //      draw_round_top_left(rectangle, pen, dia / 2);

   //   }

   //   return true;

   //}


   //void graphics::draw_round_bottom_right(const ::f64_rectangle & rectangle, ::draw2d::pen  * pdraw2dpen, ::i32 radius, const ::e_border & eborder)
   //{

   //   auto pdraw2dpath = createø < ::draw2d::path > ();

   //   //pdraw2dpath->begin_figure(false, ::draw2d::e_fill_mode_winding);

   //   pdraw2dpath->begin_figure();

   //   pdraw2dpath->add_round_bottom_right(rectangle, 2 * radius);

   //   //pdraw2dpath->end_figure(false);

   //   pdraw2dpath->close_figure();

   //   draw(pdraw2dpath, pdraw2dpen);

   //   return true;

   //}


   //void graphics::draw_round_bottom_right(const ::f64_rectangle & rectangleParam, const ::color::color & color, ::i32 radius, ::f64 width, const ::e_border & eborder)
   //{

   //   ::f64_rectangle rectangle(rectangleParam);

   //   ::i32 dia = 2 * radius;

   //   auto pdraw2dpen = createø < ::draw2d::pen > ();

   //   pdraw2dpen->create_solid(1.0, color);

   //   draw_round_bottom_right(rectangle, pen, radius);

   //   for (::i32 i = 1; i<width; i++)
   //   {

   //      dia++;

   //      // left stroke
   //      rectangle.deflate(1, 0);

   //      draw_round_bottom_right(rectangle, pen, dia / 2);

   //      // up stroke
   //      rectangle.deflate(0, 1);

   //      draw_round_bottom_right(rectangle, pen, dia / 2);

   //   }

   //   return true;

   //}

   //=============================================================================
   //
   // fill_round_rect()
   //
   // Purpose:     Fills a rounded i32_rectangle with a solid brush.  Draws the border
   //          first then fills in the rectangle.
   //
   // Parameters:  pGraphics  - [in]   pointer to the Graphics device
   //          i32_rectangle        - [in]   Rect that defines the round i32_rectangle boundaries
   //          color    - [in]   Color value for the brush
   //          radius      - [in]  radius of the rounded corner
   //
   // Returns:     None
   //
   void graphics::fill_round_rectangle(const ::f64_rectangle & rectangle, const ::color::color & color, ::f64 radius)
   {

      auto pdraw2dbrush = createø < ::draw2d::brush >();

      pdraw2dbrush->create_solid(color);

      return fill_round_rectangle(rectangle, pdraw2dbrush, radius);

   }


   //=============================================================================
   //
   // fill_round_rect()
   //
   // Purpose:     Fills a rounded i32_rectangle with a solid brush.  Draws the border
   //          first then fills in the rectangle.
   //
   // Parameters:  pGraphics  - [in]   pointer to the Graphics device
   //          pBrush      - [in]  pointer to a Brush
   //          i32_rectangle        - [in]   Rect that defines the round i32_rectangle boundaries
   //          color    - [in]   Color value for the border (needed in case the
   //                         brush is a type other than solid)
   //          radius      - [in]  radius of the rounded corner
   //
   // Returns:     None
   //
   void graphics::fill_round_rectangle(const ::f64_rectangle & rectangle, ::draw2d::brush * pdraw2dbrush, ::f64 radius)
   {

      auto pdraw2dpath = createø < ::draw2d::path >();

      pdraw2dpath->begin_figure();

      pdraw2dpath->add_round_rectangle(rectangle, radius);

      pdraw2dpath->close_figure();

      fill(pdraw2dpath, pdraw2dbrush);

   }


   void graphics::round_rectangle(const ::f64_rectangle & rectangle, ::f64 radius)
   {

      fill_round_rectangle(rectangle, m_pdraw2dbrush.m_p, radius);

      draw_round_rectangle(rectangle, m_pdraw2dpen, radius);

   }


   ::i32 graphics::_DrawText(const ::scoped_string & scopedstrArg, const ::f64_rectangle & rectangleParam, const ::e_align & ealign, const ::e_draw_text & edrawtext, ::write_text::font * pfontUnderlineParam)
   {

      string strParam(scopedstrArg);

      strParam = ::str::q_valid(strParam);

      if (strParam.is_empty())
      {

         return -1;

      }

      if (!m_pwritetextfont)
      {

         return -1;

      }

      ::write_text::font_pointer pwritetextfont(m_pwritetextfont);

      if (!pwritetextfont)
      {

         return -1;

      }


      //::write_text::font::text * ptext = nullptr;

      //::write_text::font::text::item * ptextitem = nullptr;

      _synchronous_lock synchronouslock(::write_text::font::s_pmutexFontTextMap);

      //pwritetextfont->get_os_data(this);

      pwritetextfont->defer_update(this);

      string str(strParam);

      bool bParamBilboRaspiEtc = strParam.case_insensitive_begins("bilbo-raspi-");

      string str2;

      ::f64_rectangle rectangleClip(rectangleParam);

      if (rectangleClip.area() <= 0)
      {

         return 0;

      }

      ::f64_size sz;

      sz.cx = 0;

      sz.cy = 0;

      character_count iUnderline = -1;

      bool b1 = false;
      bool b2 = false;
      bool b3 = false;
      bool b4 = false;
      bool b5 = false;
      bool b6 = false;
      bool b7 = false;
      bool b8 = false;
      bool b9 = false;
      bool bA = false;

      ::f64_size sizeB8;

      if (!(edrawtext & e_draw_text_no_prefix))
      {

         iUnderline = _EncodeV033(str);

         b1 = true;

      }

      character_count iLen = str.length();

      bool bLastLine = false;



      if (edrawtext & e_draw_text_word_break)
      {

         b2 = true;

         // if (bParamBilboRaspiEtc)
         // {
         //
         //    information() << "";
         //
         // }

         bLastLine = !word_break(this, str, rectangleClip, str, str2, edrawtext & e_draw_text_end_ellipsis);

         _synchronous_lock synchronouslockFontTextMap(::write_text::font::s_pmutexFontTextMap);

         auto ptext = &pwritetextfont->m_mapFontText[str];

         auto ptextitem = ptext->get_item(::write_text::font::text::e_size_word_break);

         if (ptextitem->has_size())
         {

            sz = ptextitem->get_size();

            b3 = true;

         }
         else
         {

            sz = _get_text_extent(str);

            ptextitem->set_size(sz);

            b4 = true;

         }

      }
      else if (edrawtext & e_draw_text_end_ellipsis)
      {

         // if (bParamBilboRaspiEtc)
         // {
         //
         //    information() << "";
         //
         // }

         _synchronous_lock synchronouslockFontTextMap(::write_text::font::s_pmutexFontTextMap);

         auto ptext = &pwritetextfont->m_mapFontText[str];

         auto ptextitem = ptext->get_item(::write_text::font::text::e_size_end_ellipsis);

         if (ptextitem->has_size())
         {

            sz = ptextitem->get_size();

            str = ptextitem->get_text();

            b5 = true;

         }
         else
         {

            sz = _get_text_extent(str(0, iLen));

            b6 = true;

            if (sz.cx > rectangleClip.width())
            {

               b7 = true;

               const_char_pointer pszStart = str;

               const_char_pointer psz = pszStart;

               string strLastSample = "...";

               string strSample;

               auto sizeLast = sz;

               while (true)
               {

                  psz = unicode_next(psz);

                  strSample = string(pszStart, psz - pszStart) + "...";

                  auto szHere = _get_text_extent(strSample);

                  if (szHere.cx > rectangleClip.width())
                  {

                     str = strLastSample;

                     sz = szHere;

                     ptextitem->set_size(sz);

                     ptextitem->set_text(str);

                     break;

                  }

                  strLastSample = strSample;

                  sizeLast = szHere;

               }

            }

         }

      }
      else
      {

         if (bParamBilboRaspiEtc)
         {

             information() << "";

         }

         _synchronous_lock synchronouslockFontTextMap(::write_text::font::s_pmutexFontTextMap);

         auto ptext = &pwritetextfont->m_mapFontText[str];

         auto ptextitem = ptext->get_item(::write_text::font::text::e_size_case_3);

         if (ptextitem->has_size())
         {

            sz = ptextitem->get_size();

            str = ptextitem->get_text();

            b8 = true;

            sizeB8 = sz;

         }
         else
         {

            ::string strCompute(str);

            sz = _get_text_extent(strCompute);

            b9 = true;

            if (sz.cx > rectangleClip.width())
            {

               bA = true;

               character_count i = iLen;

               if (i < 0)
               {

                  i = 0;

               }

               char_pointer psz = strCompute.get_buffer<true>(maximum(0, i));

               while (i > 0)
               {

                  auto szHere = _get_text_extent(str(0, i));

                  if ((::i32)szHere.cx > rectangleClip.width())
                  {

                     i = unicode_prior(psz + i, psz) - psz;

                     if (i <= 0)
                     {

                        sz = szHere;

                        break;

                     }

                  }
                  else
                  {

                     sz  = szHere;

                     break;

                  }

               }

               psz[i] = L'\0';

               strCompute.release_buffer();

               ptextitem->set_size(sz);

               ptextitem->set_text(strCompute);

               str = strCompute;

            }

         }

      }

      if (str.is_empty())
      {

         return 0;

      }

      ::write_text::font_pointer pfontUnderline(pfontUnderlineParam);

      if (iUnderline >= 0)
      {

         if (!pfontUnderline)
         {

            constructø(pfontUnderline);

            pfontUnderline->operator=(*pwritetextfont);

            pfontUnderline->set_bold();

         }

      }

      ::f64 dLineSpacing = pwritetextfont->m_textmetric4.get_line_height();

      //::draw2d::graphics * pdraw2dgraphics = this;

      //wstring wstr = utf8_to_unicode(strParam);

      ::f64_rectangle rectangle;

      rectangle.left = 0;
      rectangle.top = 0;
      rectangle.right = sz.cx;
      //rectangle.bottom = sz.cy;
      rectangle.bottom = (::i32) (dLineSpacing);

      //::e_align ealign;

      //if (ealig & e_align_bottom)
      //{
      //   
      //   ealign |= ::e_align_bottom;

      //}
      //else if (uiFormat & e_align_vertical_center)
      //{
      //   
      //   ealign |= ::e_align_vertical_center;

      //}
      //else
      //{
      //   
      //   ealign |= ::e_align_top;

      //}

      //if (uiFormat & e_align_right)
      //{
      //   
      //   ealign |= ::e_align_right;

      //}
      //else if (uiFormat & e_align_horizontal_center)
      //{

      //   ealign |= ::e_align_horizontal_center;

      //}
      //else
      //{

      //   ealign |= ::e_align_left;

      //}

      rectangle.Align(ealign, rectangleParam);

      //bool bBilboRaspiEtc = str.case_insensitive_begins("bilbo-raspi-");

      //bool bBilboRaspi = str.case_insensitive_equals("bilbo-raspi");

      ::i32 iLeft = (::i32) rectangle.left;

      // if (bBilboRaspi)
      // {
      //
      //    if (iLeft != 38)
      //    {
      //
      //       information() << "";
      //
      //    }
      //    else
      //    {
      //
      //       information() << "";
      //
      //    }
      //
      //    if (rectangleClip.right != 76)
      //    {
      //
      //       information() << "";
      //
      //    }
      //
      //    if ((edrawtext & e_draw_text_end_ellipsis))
      //    {
      //
      //
      //       information() << "";
      //
      //    }
      //    else
      //    {
      //
      //       information() << "";
      //
      //    }
      //
      // }
      // else if (bBilboRaspiEtc)
      // {
      //
      //    if (iLeft != 38)
      //    {
      //
      //       information() << "";
      //
      //    }
      //
      //    if (rectangleClip.right != 76)
      //    {
      //
      //       information() << "";
      //    }
      //
      //             if ((edrawtext & e_draw_text_end_ellipsis))
      //    {
      //
      //
      //       information() << "";
      //    }
      //    else
      //    {
      //
      //       information() << "";
      //    }
      // }

      if (iUnderline >= 0 && iUnderline < str.length())
      {

         // if (bBilboRaspi)
         // {
         //
         //    information() << "";
         //
         // }

         text_out(rectangle.left, rectangle.top + pwritetextfont->m_textmetric4.m_dInternalLeading, { str.c_str(), (::i32)minimum(iUnderline, str.length()) });
         /*::TextOutU(
         (HDC)pdraw2dgraphics->get_os_data(),
         rectangle.left,
         rectangle.top,
         str,
         minimum(iUnderline, str.length()));*/
         if (iUnderline <= str.length())
         {
            set(pfontUnderline);
            /*::GetTextExtentPoint32U(
            (HDC)pdraw2dgraphics->get_os_data(),
            str,
            iUnderline,
            &sz);*/

            sz = get_text_extent(str(0, iUnderline));

            ::i8 wch = str[iUnderline];
            /*::TextOutU(
            (HDC)pdraw2dgraphics->get_os_data(),
            rectangle.left + sz.cx,
            rectangle.top,
            &wch,
            1);*/

            text_out(rectangle.left + sz.cx, (::f64)rectangle.top, { &wch, 1 });

            if (iUnderline + 1 <= str.length())
            {

               sz = get_text_extent(str(0, iUnderline + 1));
               /*::GetTextExtentPoint32U(
               (HDC)pdraw2dgraphics->get_os_data(),
               str,
               iUnderline + 1,
               &sz);*/

               character_count iCount = str.length() - iUnderline - 1;

               text_out(rectangle.left + sz.cx, (::f64)rectangle.top + pwritetextfont->m_textmetric4.m_dInternalLeading, { ::string(str.right(iCount)).c_str(), (::i32)iCount });

               /*::TextOutU(
               (HDC)pdraw2dgraphics->get_os_data(),
               rectangle.left + sz.cx,
               rectangle.top,
               str.right(iCount),
               iCount);*/

            }

         }

      }
      else
      {

         // if (bBilboRaspi)
         // {
         //
         //
         //
         // }
         // else if (bBilboRaspiEtc)
         // {
         //
         //    text_out(rectangle.left, rectangle.top, str);
         //
         // }
         // else
         {

            text_out(rectangle.left, rectangle.top + pwritetextfont->m_textmetric4.m_dInternalLeading, str);

         }


      }

      if (!bLastLine && str2.length() > 0)
      {

         // if (bBilboRaspi)
         // {
         //
         //    information() << "";
         //
         // }

         rectangleClip.top = rectangleClip.top + sz.cy;

         _DrawText(str2, rectangleClip, ealign, edrawtext);

      }

      return 1;

   }


   bool word_break(::draw2d::graphics * pdraw2dgraphics, const ::scoped_string & scopedstrSource, const i32_rectangle & rectangleParam, string & str1, string & str2, ::i32_boolean iEll)
   {

      ::f64_rectangle rectangle(rectangleParam);

      string str;

      ::f64_rectangle rectangleClip(rectangle);

      ::string strSource(scopedstrSource);

      const_char_pointer pszSource = strSource;

      character_count len = strSource.length();

      const_char_pointer pszEnd = pszSource + len;

      const_char_pointer pszStart = unicode_next(scopedstrSource.m_begin);

      i32_size sz;

      const_char_pointer pszSpaceStart = nullptr;

      const_char_pointer pszSpaceEnd = nullptr;

      const_char_pointer psz = pszStart;

      const_char_pointer pszPrevious = pszSource;

      string strChar;

      ::f64 dNewY;

      //bool bLastLine = false;

      bool bEnd = false;

      auto y = rectangle.top;

      while (psz <= pszEnd)
      {

         sz = pdraw2dgraphics->get_text_extent({ pszSource, psz - pszSource });

         dNewY = y + sz.cy;

         if (dNewY + sz.cy > rectangle.bottom)
         {

            //bLastLine = true;


            str = strSource;

            character_count iLen = str.length();

            sz = pdraw2dgraphics->get_text_extent(str(0, (::i32)iLen));


            if (sz.cx > rectangleClip.width())
            {

               character_count iSampleLen = strSource.length();

               while (iSampleLen > 0)
               {

                  iSampleLen--;

                  str = strSource.left(iSampleLen) + "...";

                  sz = pdraw2dgraphics->get_text_extent(str);

                  if (sz.cx < rectangleClip.width())
                  {

                     break;

                  }

               }

            }

            str1 = str;

            rectangle.top = y;

            return false;


         }

         if (unicode_is_space_char(pszPrevious))
         {

            pszSpaceStart = pszPrevious;

            do
            {

               pszSpaceEnd = psz;

               if (!unicode_is_space_char(psz))
               {

                  break;

               }

               pszPrevious = psz;

               psz = unicode_next(psz);

            } while (psz != nullptr);

         }

         if (sz.cx > rectangleClip.width())
         {

            if (psz == pszStart)
            {

               pszEnd = pszStart;

               break;

            }

            if (pszSpaceStart != nullptr)
            {

               // "legit" word break, i.meaning., found mid space in text and split there, instead of slicing a full word in a single-character (above) or the maximum-unclipped (below).
               psz = pszSpaceStart;

               pszEnd = pszSpaceEnd;

               break;
            }

            psz = unicode_prior(psz, pszSource);

            pszEnd = psz;

            break;

         }

         pszPrevious = psz;

         psz = unicode_next(psz);

         if (bEnd)
         {

            break;

         }
         else
         {

            bEnd = psz >= pszEnd;

         }

      }

      str1 = string(pszSource, psz - pszSource);

      str2 = string(pszEnd);

      rectangle.top = y;

      return true;

   }


   character_count _EncodeV033(string & str)
   {
      character_count iStart = 0;
      character_count iIndex;
      character_count iLen = str.length();
      while (true)
      {
         iIndex = str.find_index(L'&', iStart);
         if (iIndex < 0)
            break;
         if (iIndex + 1 >= iLen)
            break;
         if (str[iIndex + 1] == L'&')
         {
            iIndex++;
            str = str.left(iIndex) + str.right(iLen - iIndex - 1);
         }
         else
         {
            // Found !
            str = str.left(iIndex) + str.right(iLen - iIndex - 1);
            return iIndex;
         }

         if (iIndex >= str.length())
            break;
      }
      // Not Found
      return -1;
   }


   void graphics::draw(const ::f64_rectangle & rectangleParam, ::draw2d::drawing * pdrawing)
   {
      
      pdrawing->on_draw(this, rectangleParam);
      
   }


   void graphics::stretch_image(::image::image *pimage, ::draw2d::enum_interpolation_mode einterpolationmode)
   {

      stretch_image(this->get_target_rectangle(),pimage,  einterpolationmode);

   }


   void graphics::stretch_image(const ::f64_rectangle& rectangleTarget, ::image::image *pimage,  ::draw2d::enum_interpolation_mode einterpolationmode)
   {

      stretch_image(rectangleTarget, pimage->rectangle(),pimage,  einterpolationmode);

   }


   void graphics::stretch_image(const ::f64_rectangle& rectangleTarget, const ::f64_rectangle& rectangleSource,::image::image *pimage,  ::draw2d::enum_interpolation_mode einterpolationmode)
   {

      // auto pdraw2dgraphics = acquire_graphics();
      //
      // if (::is_null(pdraw2dgraphics))
      // {
      //
      //    throw ::exception(error_null_pointer);
      //
      // }
      //
      if (rectangleTarget.is_empty())
      {

         throw ::exception(error_bad_argument);

      }

      if (rectangleSource.is_empty())
      {

         throw ::exception(error_bad_argument);

      }

      //auto pdraw2dgraphicsImage = pimage->acquire_graphics();

      ::image::image_source imagesource(pimage, rectangleSource);

      //::f64_rectangle rectangle(rectangleTarget);

      ::image::image_drawing_options imagedrawingoptions(rectangleTarget);

      ::image::image_drawing imagedrawing(imagedrawingoptions, imagesource);

      auto einterpolationmodeBefore = this->m_einterpolationmode;

      if (einterpolationmode != einterpolationmodeBefore)
      {

         set_interpolation_mode(einterpolationmode);

      }

      draw(imagedrawing);

      if (einterpolationmodeBefore != einterpolationmode)
      {

         set_interpolation_mode(einterpolationmodeBefore);

      }

   }



   void graphics::_draw_stock_icon(const ::f64_rectangle & rectangleParam, enum_stock_icon estockicon)
   {

      if (m_bTargetRectangleModified)
      {

         defer_on_target_rectangle_update();

      }

      ::f64_rectangle rectangle(rectangleParam);

      if (estockicon == e_stock_icon_close)
      {

         rectangle.deflate(rectangle.width() / 7.0, rectangle.height() / 7.0);

         //         m_pdraw2dpen->m_dWidth *= 2.0;
         //         m_pdraw2dpen->set_modified();

         ::pointer<::draw2d::path>pdraw2dpath;

         constructø(pdraw2dpath);

         pdraw2dpath->begin_figure();
         pdraw2dpath->add_line(rectangle.top_left(), rectangle.bottom_right());
         pdraw2dpath->end_figure();
         pdraw2dpath->begin_figure();
         pdraw2dpath->add_line(rectangle.bottom_left(), rectangle.top_right());
         pdraw2dpath->end_figure();

         draw(pdraw2dpath);

      }
      else if (estockicon == e_stock_icon_zoom)
      {

         rectangle.deflate(0, rectangle.height() / 7.0);

         draw_rectangle(rectangle);

         //m_pdraw2dpen->m_elinecapBeg = ::draw2d::e_line_cap_flat;
         //m_pdraw2dpen->m_elinecapEnd = ::draw2d::e_line_cap_flat;
         //set_current_point(rectangle.top_left() + ::i32_size(0,(::i32) (pdraw2dpen->m_dWidth/2.0)));
         //line_to(rectangle.top_right() + ::i32_size(0,(::i32)(pdraw2dpen->m_dWidth / 2.0)));
         //set_current_point(rectangle.top_left() + ::i32_size(0,(::i32)(pdraw2dpen->m_dWidth)));
         //line_to(rectangle.top_right() + ::i32_size(0,(::i32)(pdraw2dpen->m_dWidth)));
         //set_current_point(rectangle.top_left() + ::i32_size(0,(::i32)(pdraw2dpen->m_dWidth *3.0 / 2.0)));
         //line_to(rectangle.top_right() + ::i32_size(0,(::i32)(pdraw2dpen->m_dWidth *3.0 / 2.0)));
         //set_current_point(rectangle.top_left() + ::i32_size(0,(::i32)(pdraw2dpen->m_dWidth*2.0)));
         //line_to(rectangle.top_right() + ::i32_size(0,(::i32)(pdraw2dpen->m_dWidth*2.0)));

      }
      else if (estockicon == e_stock_icon_restore)
      {

         rectangle.deflate(0, rectangle.height() / 6.0);

         ::f64_rectangle rect1(rectangle);

         rect1.deflate(0, 0, ceil(rectangle.width() / 3.0), ceil(rectangle.height() / 3.0));

         ::f64_rectangle rect2(rect1);

         rect2.Align(e_align_bottom_right, rectangle);

         draw_rectangle(rect2);

         m_pdraw2dpen->m_elinecapBeg = ::draw2d::e_line_cap_square;
         m_pdraw2dpen->m_elinecapEnd = ::draw2d::e_line_cap_square;
         m_pdraw2dpen->set_modified();

         auto dPenWidth = m_pdraw2dpen->m_dWidth;
            
         line(
            rect2.top_left() + ::f64_size(0., (dPenWidth / 2.0)),
            rect2.top_right() + ::f64_size(0., (dPenWidth / 2.0)));

         line(
            rect2.top_left() + ::f64_size(0., (dPenWidth)),
            rect2.top_right() + ::f64_size(0., (dPenWidth)));

         line(rect2.top_left(), rect2.top_right());

         line(
            rect1.top_left() + ::f64_size(0., (dPenWidth / 2.0)),
            rect1.top_right() + ::f64_size(0., (dPenWidth / 2.0)));

         line(
            rect1.top_left() + ::f64_size(0., (dPenWidth)),
            rect1.top_right() + ::f64_size(0., (dPenWidth)));
         line(
            rect1.top_left(),
            rect1.top_right());

         m_pdraw2dpen->m_elinecapBeg = ::draw2d::e_line_cap_square;
         m_pdraw2dpen->m_elinecapEnd = ::draw2d::e_line_cap_square;
         m_pdraw2dpen->set_modified();

         line(
            rect1.top_left(),
            rect1.bottom_left());
         line(
            rect1.top_right(),
            { rect1.right, rect2.top });
         line(
            rect1.bottom_left(),
            { rect2.left, rect1.bottom });
         line(
            rect2.top_left(),
            rect2.bottom_left());
         line(
            rect2.top_right(),
            rect2.bottom_right());
         line(
            rect2.bottom_left(),
            rect2.bottom_right());

      }
      else if (estockicon == e_stock_icon_iconify)
      {


         rectangle.deflate(0, rectangle.height() / 7.0);

         
         //set_current_point();
         line(rectangle.bottom_left(), rectangle.bottom_right());
         //set_current_point(rectangle.bottom_left() - ::i32_size(0,(::i32)(m_pdraw2dpen->m_dWidth*2.0)));
         //line_to(rectangle.bottom_right() - ::i32_size(0,(::i32)(m_pdraw2dpen->m_dWidth*2.0)));
         //set_current_point(rectangle.bottom_left() - ::i32_size(0,(::i32)(m_pdraw2dpen->m_dWidth*3.0 / 2.0)));
         //line_to(rectangle.bottom_right() - ::i32_size(0,(::i32)(m_pdraw2dpen->m_dWidth*3.0 / 2.0)));
         //set_current_point(rectangle.bottom_left() - ::i32_size(0,(::i32)(m_pdraw2dpen->m_dWidth)));
         //line_to(rectangle.bottom_right() - ::i32_size(0,(::i32)(m_pdraw2dpen->m_dWidth)));
         //set_current_point(rectangle.bottom_left() - ::i32_size(0,(::i32)(m_pdraw2dpen->m_dWidth / 2.0)));
         //line_to(rectangle.bottom_right() - ::i32_size(0,(::i32)(m_pdraw2dpen->m_dWidth / 2.0)));
         //set_current_point(rectangle.bottom_left());
         //line_to(rectangle.bottom_right());

      }
      else if (estockicon == e_stock_icon_transparent_frame)
      {

      }
      else if (estockicon == e_stock_icon_dock)
      {

         rectangle.deflate(rectangle.height() / 8.0, rectangle.height() / 8.0);

         draw_ellipse(rectangle);

         ::f64_rectangle rect1(rectangle);

         if (::is_set(m_pdraw2dpen))
         {

            rect1.deflate((::i32)(m_pdraw2dpen->m_dWidth / 2.0), (::i32)(m_pdraw2dpen->m_dWidth / 2.0));

         }

         draw_ellipse(rect1);

         ::f64_rectangle rect2(rectangle);

         if (::is_set(m_pdraw2dpen))
         {

            rect2.deflate((::i32)(m_pdraw2dpen->m_dWidth), (::i32)(m_pdraw2dpen->m_dWidth));

         }

         draw_ellipse(rect2);

      }
      else if (estockicon == e_stock_icon_notify)
      {

         rectangle.deflate(rectangle.height() / 2.0, rectangle.height() / 2.0);

         draw_ellipse(rectangle);

         ::f64_rectangle rect1(rectangle);

         rect1.deflate((::i32)(m_pdraw2dpen->m_dWidth / 2.0), (::i32)(m_pdraw2dpen->m_dWidth / 2.0));

         draw_ellipse(rect1);

         ::f64_rectangle rect2(rectangle);

         rect2.deflate((::i32)(m_pdraw2dpen->m_dWidth), (::i32)(m_pdraw2dpen->m_dWidth));

         draw_ellipse(rect2);

      }
      else if (estockicon == e_stock_icon_level_up)
      {

         rectangle.deflate(rectangle.height() / 3.0, rectangle.height() / 3.0);

         f64_point_array pointa;

         pointa.add(rectangle.bottom_left());

         pointa.add(rectangle.bottom_right());

         pointa.add((rectangle.right + rectangle.left) / 2.0, rectangle.top);

         polygon(pointa);

      }
      else if (estockicon == e_stock_icon_level_down)
      {

         rectangle.deflate(rectangle.height() / 3.0, rectangle.height() / 3.0);

         f64_point_array pointa;

         pointa.add(rectangle.top_left());

         pointa.add(rectangle.top_right());

         pointa.add((rectangle.right + rectangle.left) / 2.0, rectangle.bottom);

         polygon(pointa);

      }
      else
      {

         throw ::interface_only();

      }

      //return true;

   }


   void graphics::debug()
   {
   }


   void graphics::draw_error_line(::f64 x1, ::f64 h, ::f64 x2, ::i32 iStyle)
   {



      ::i32 u8Red = m_pdraw2dpen->m_color.u8_red();
      ::i32 u8Green = m_pdraw2dpen->m_color.u8_green();
      ::i32 u8Blue = m_pdraw2dpen->m_color.u8_blue();
      ::i32 u8Opacity = m_pdraw2dpen->m_color.u8_opacity();

      if (iStyle == 0)
      {

         line({ x1, h }, { x2, h });

      }
      else
      {

         auto color = m_pdraw2dpen->m_color;


         ::image::image_pointer pimage;

         ::f64 w = x2 - x1 + 1;

         //auto estatus =

         constructø(pimage);

         //if (!estatus)
         //{

         //   return estatus;

         //}

         //estatus =

         pimage->create_as_descriptor({ (::i32)w, 6 }, draw2d_domain());

         //if (!estatus || pimage->area() <= 0)
         if (pimage->area() <= 0)
         {

            throw ::exception(error_failed);

         }


      {
         auto ppixmapImage = pimage->map();

         // draw_error_line takes an inclusive last pixel, not a width.
         // Keep the mapped pixmap at the size allocated by the image.
         ppixmapImage->draw_error_line(0, 6, pimage->width() - 1, 1, color);
      }
         //
         //
         // ::f64 dStep = 0.125;
         // ::f64 dPeriod = 7.0;
         // ::f64 dTint;
         // ::f64 dHalfH = 1.33;
         // ::f64 dHSpan = 0.7;
         // ::f64 dH = 2.5;
         // ::f64 dCurl = 2.3;
         // ::f64 dBaseTint = 2.0;
         // ::f64 dCircleX;
         // ::f64 dCircleY;
         //
         // auto ppixmapImage = pimage->map();
         //
         // ppixmapImage->fill_byte(0);
         //
         // auto pimage32 = ppixmapImage->image32();
         //
         // auto scan = ppixmapImage->scan_size();
         //
         // auto wscan = scan / sizeof(::color32_t);
         //
         // for (::f64 Δx = 0; Δx < w; Δx += dStep)
         // {
         //    dCircleX = fmod(Δx, (::f64)(dPeriod));
         //    ::f64 dSign = dCircleX < (dPeriod / 2.0) ? 1.0 : -1.0;
         //    dCircleX -= dPeriod / 2.0;
         //    dTint = dBaseTint * 0.51;
         //    dCircleY = dSign * sqrt(dPeriod * dPeriod / 4.0 - dCircleX * dCircleX) * 0.05;
         //    {
         //       ::f64 Δy = (sin((::f64)Δx * 2.0 * 3.1415 / dPeriod) - fmod(Δx, (::f64)(dPeriod / 2.0)) / (dPeriod * dCurl)) + dCircleY;
         //       ;
         //       Δy = (Δy * dHalfH + dH - dHSpan);
         //       ::i32 x = (::i32)round(Δx);
         //       ::i32 y = (::i32)round(Δy);
         //       if (x < 0 || y < 0 || x >= pimage->width() || y >= pimage->height())
         //       {
         //       }
         //       else
         //       {
         //          ::i32 opacity = pimage32[x + wscan * y].u8_opacity(pimage->m_colorindexes);
         //          ::f64 fy = 1.0 - fmod(fabs(Δy), 1.0);
         //          ::f64 fx = 1.0 - fmod(fabs(Δx), 1.0);
         //          opacity = (::i32)(opacity + ((fx * fy) * 255.0 * dStep * dTint));
         //          opacity = minimum(opacity, 255);
         //          pimage32[x + wscan * y].assign(argb((opacity * u8Opacity) / 255, u8Blue, u8Green, u8Red), pimage->color_indexes());
         //       }
         //    }
         //    dTint = dBaseTint * 0.51;
         //    {
         //       ::f64 Δy = (sin((::f64)Δx * 2.0 * 3.1415 / dPeriod) - fmod(Δx, (::f64)(dPeriod / 2.0)) / (dPeriod * dCurl)) + dCircleY;
         //       Δy = (Δy * dHalfH + dH + dHSpan);
         //       ::i32 x = (::i32)round(Δx);
         //       ::i32 y = (::i32)round(Δy);
         //       if (x < 0 || y < 0 || x >= pimage->width() || y >= pimage->height())
         //       {
         //       }
         //       else
         //       {
         //          ::i32 opacity = pimage32[x + wscan * y].u8_opacity(pimage->color_indexes());
         //          ::f64 fy = 1.0 - fmod(fabs(Δy), 1.0);
         //          ::f64 fx = 1.0 - fmod(fabs(Δx), 1.0);
         //          opacity = (::i32)(opacity + ((fx * fy) * 255.0 * dStep * dTint));
         //          opacity = minimum(opacity, 255);
         //          pimage32[x + wscan * y].assign(argb((opacity * u8Opacity) / 255, u8Blue, u8Green, u8Red), pimage->color_indexes());
         //       }
         //
         //    }
         //
         //    dTint = dBaseTint * 2.3;
         //
         //    {
         //       ::f64 Δy = (sin((::f64)Δx * 2.0 * 3.1415 / dPeriod) - fmod(Δx, (::f64)(dPeriod / 2.0)) / (dPeriod * dCurl)) + dCircleY;
         //       Δy = (Δy * dHalfH + dH);
         //       ::i32 x = (::i32)round(Δx);
         //       ::i32 y = (::i32)round(Δy);
         //       if (x < 0 || y < 0 || x >= pimage->width() || y >= pimage->height())
         //       {
         //       }
         //       else
         //       {
         //          ::i32 opacity = pimage32[x + wscan].u8_opacity(pimage->color_indexes());
         //          ::f64 fy = 1.0 - fmod(fabs(Δy), 1.0);
         //          ::f64 fx = 1.0 - fmod(fabs(Δx), 1.0);
         //          opacity = (::i32)(opacity + ((fx * fy) * 255.0 * dStep * dTint));
         //          opacity = minimum(opacity, 255);
         //          pimage32[x + wscan * y].assign(argb((opacity * u8Opacity) / 255, u8Blue, u8Green, u8Red), pimage->color_indexes());
         //
         //       }
         //
         //    }
         //
         // }

         set_alpha_mode(::draw2d::e_alpha_mode_blend);

         auto rectangleTarget = ::f64_rectangle(::f64_point(x1, h), pimage->size());

         {

            ::image::image_source imagesource(pimage);

            ::f64_rectangle rectangle(rectangleTarget);

            ::image::image_drawing_options imagedrawingoptions(rectangle);

            ::image::image_drawing imagedrawing(imagedrawingoptions, imagesource);

            draw(imagedrawing);

         }

      }

      //return true;

   }


   void graphics::draw_ca2_with_border2(::i32 x, ::i32 y, ::i32 z, ::i32 bOut, ::i32 bIn, const ::color::color & colorBk, const ::color::color & color, const ::color::color & colorOut, const ::color::color & colorIn)
   {

      draw_ca2(x + bIn + bOut, y + bIn + bOut, z, colorBk, color);

      draw_ca2_border2(x, y, z, bOut, bIn, colorBk, color, colorOut, colorIn);

   }


   void graphics::draw_ca2_with_border(::i32 x, ::i32 y, ::i32 z, ::i32 b, const ::color::color & colorBk, const ::color::color & color, const ::color::color & colorBorder)
   {

      draw_ca2(x + b, y + b, z, colorBk, color);

      ::i32 w = z / 19;

      if (w < 1)
      {

         w = 1;

      }

      z = w * 19;

      ::i32_rectangle rectangle(x + b, y + b, x + b + z, y + b + z);

      auto pdraw2dpen = createø < ::draw2d::pen >();

      pdraw2dpen->create_solid(1.0, colorBorder);

      for (::i32 i = 0; i < b; i++)
      {

         rectangle.inflate(1, 1);

         draw_rectangle(rectangle, pdraw2dpen);

      }

   }


   void graphics::defer_snapshot_for_composition()
   {



   }



   //void graphics::coordinate_image(::image::image * pimage)
   //{

   //   throw ::interface_only();

   //}

   ::file::path graphics::get_font_path(const ::scoped_string & scopedstrName, ::i32 iWeight, bool bItalic)
   {

      auto penumeration = system()->draw2d()->write_text()->fonts()->enumeration("system");

      // Called with backend/render locks held. Pumping the task loop here can
      // reenter rendering or wait on the task's own synchronization locks.
      if (!penumeration->m_happeningReady._wait(30_s))
      {
         return {};
      }

      critical_section_lock synchronouslock(&system()->draw2d()->write_text()->m_csFont);

      string strFontName(scopedstrName);

      strFontName.make_lower();

      string strPath = system()->draw2d()->write_text()->m_mapFontKeyFaceName[strFontName][iWeight * 10 + (bItalic ? 1 : 0)];

      return strPath;

   }


   bool graphics::fill_contains(const ::f64_point & point)
   {

      throw ::not_implemented();

      return false;

   }


   void graphics::draw_ca2(::i32 x, ::i32 y, ::i32 z, const ::color::color & colorBk, const ::color::color & color)
   {

      ::draw2d::brush_pointer b(e_create, this);

      // black i32_rectangle

      ::i32 w = z / 19;

      if (w < 1)
         w = 1;

      z = w * 19;

      b->create_solid(colorBk);

      ::i32_rectangle rectangle(x, y, x + z, y + z);

      fill_rectangle(rectangle, b);

      // bottom line

      b->create_solid(color);

      rectangle.top += w * 13;
      rectangle.bottom -= w;


      // c

      rectangle.left += w;
      rectangle.right = rectangle.left + w * 5;

      ::f64_rectangle rect2(rectangle);

      // c vertical

      rect2.right = rect2.left + w;

      fill_rectangle(rect2, b);

      rect2 = rectangle;

      rect2.bottom = rect2.top + w;

      fill_rectangle(rect2, b);

      rect2 = rectangle;

      rect2.top = rect2.bottom - w;

      fill_rectangle(rect2, b);


      // a

      rectangle.left += w * 6;
      rectangle.right = rectangle.left + w * 5;

      rect2 = rectangle;

      rect2.bottom = rect2.top + w;

      fill_rectangle(rect2, b);

      rect2 = rectangle;

      rect2.top = rect2.bottom - w;

      fill_rectangle(rect2, b);

      rect2 = rectangle;

      rect2.right = rect2.left + w * 2;
      rect2.top += w * 2;
      rect2.bottom = rect2.top + w;

      fill_rectangle(rect2, b);

      rect2 = rectangle;

      rect2.left += w * 5 / 2;
      rect2.right = rect2.left + w;
      rect2.top += w * 2;
      rect2.bottom = rect2.top + w;

      fill_rectangle(rect2, b);

      rect2 = rectangle;

      rect2.left = rect2.right - w;

      fill_rectangle(rect2, b);

      rect2 = rectangle;

      rect2.right = rect2.left + w;
      rect2.top += w * 2;

      fill_rectangle(rect2, b);





      // 2

      rectangle.left += w * 6;
      rectangle.right = rectangle.left + w * 5;

      rect2 = rectangle;

      rect2.bottom = rect2.top + w;

      fill_rectangle(rect2, b);

      rect2 = rectangle;

      rect2.top = rect2.bottom - w;

      fill_rectangle(rect2, b);

      rect2 = rectangle;

      rect2.top += w * 2;
      rect2.bottom = rect2.top + w;

      fill_rectangle(rect2, b);

      rect2 = rectangle;

      rect2.right = rect2.left + w;
      rect2.top += w * 2;

      fill_rectangle(rect2, b);

      rect2 = rectangle;

      rect2.left = rect2.right - w;
      rect2.bottom -= w * 2;

      fill_rectangle(rect2, b);

   }


   void graphics::draw_ca2_border2(::i32 x, ::i32 y, ::i32 z, ::i32 bOut, ::i32 bIn, const ::color::color & colorBk, const ::color::color & color, const ::color::color & colorOut, const ::color::color & colorIn)
   {
      ::i32 w = z / 19;

      if (w < 1)
         w = 1;

      z = w * 19;

      ::i32_rectangle rectangle(x + bIn + bOut, y + bIn + bOut, x + bIn + bOut + z - 1, y + bIn + bOut + z - 1);

      auto pdraw2dpen = createø < ::draw2d::pen >();

      pdraw2dpen->create_solid(1.0, colorIn);

      for (::i32 i = 0; i < bIn; i++)
      {

         rectangle.inflate(1, 1);

         draw_rectangle(rectangle, pdraw2dpen);

      }

      pdraw2dpen->create_solid(1.0, colorOut);

      for (::i32 i = 0; i < bOut; i++)
      {

         rectangle.inflate(1, 1);

         draw_rectangle(rectangle, pdraw2dpen);

      }

   }


   //void graphics::enum_fonts(::write_text::font_enumeration_item_array & itema)
   //{

   //   __UNREFERENCED_PARAMETER(itema);



   //}


   //void graphics::sorted_fonts(::write_text::font_enumeration_item_array & itema)
   //{

   //   enum_fonts(itema);

   //   ::sort::array::predicate_sort(itema, [&](auto & a, auto & b)
   //   {

   //      return a->m_strName < b->m_strName;

   //   });

   //}





   void graphics::is_valid_update_window_thread()
   {

      //return true;

   }


   ::pointer < ::draw2d::path > graphics::create_path()
   {

      return createø<::draw2d::path>();

   }


   ::pointer < ::draw2d::pen > graphics::create_solid_pen(::f64 dWidth, const ::color::color & color)
   {

      auto pdraw2dpen  =createø<::draw2d::pen>();

      pdraw2dpen->create_solid(dWidth, color);

      return pdraw2dpen;

   }


   ::pointer < ::draw2d::brush > graphics::create_solid_brush(const ::color::color & color)
   {

      auto pdraw2dbrush  =createø<::draw2d::brush>();

      pdraw2dbrush->create_solid(color);

      return pdraw2dbrush;

   }




   void graphics::defer_resize_memory_graphics(const ::i32_size& size)
   {


   }


   //void graphics::begin_draw(::acme::windowing::window * pacmewindowingwindow, const ::f64_rectangle & rectangleFrame)
   void graphics::begin_draw(bool bExternalRendering, ::user::interaction * puserinteraction, const ::i32_rectangle & rectangleFrame, ::image::image * pimageTarget)
   {

      if (::is_set(pimageTarget))
      {

         m_pimageTarget = pimageTarget;

      }

      // Buffered windows are presented from rectangleFrame within the backing
      // image. Use that same origin for drawing: screen_origin() can be zero
      // on Wayland, or refer to a newer layout than the acquired buffer.
      if (bExternalRendering || m_pgraphicsbufferitem)
      {

         m_pointTarget = !bExternalRendering && m_pgraphicsbufferitem && m_pgraphicsbufferitem->m_bTightRawBuffer
            ? ::i32_point{} : rectangleFrame.origin();

         m_sizeTarget = rectangleFrame.size();

      }
      else
      {

         m_pointTarget = puserinteraction->screen_origin();

         m_sizeTarget = puserinteraction->size();

      }

      m_bTargetRectangleModified = false;

      update_matrix();

#if defined(__REACTOS__)
      if (!bExternalRendering && m_pgraphicsbufferitem && m_pimageTarget
         && system()->draw2d()->graphics_context_does_full_redraw())
      {
         // Clear once at the frame boundary, including frames painted through
         // a separate drawable. Do not depend on a transparent GDI+ primitive
         // or on an interaction's parent/drawing flags to replace old pixels.
         // Partial-redraw backends must retain their undamaged backing pixels.
         auto pbitmap = m_pimageTarget->m_pdraw2dbitmap;
         if (pbitmap)
         {
            const auto size = pbitmap->size();
            if (size.cx > 0 && size.cy > 0 && size.cx <= INT_MAX / 4)
            {
               sync_flush();
               const auto stride = size.cx * 4;
               auto & transparentPixels = m_memoryTransparentFrame;
               const auto byteCount = (::u64)stride * (::u64)size.cy;
               if (byteCount > (::u64)::numeric_info<::memsize>::maximum())
               {
                  throw ::exception(error_bad_argument);
               }
               if (transparentPixels.size() != (::memsize)byteCount)
               {
                  transparentPixels.set_size((::memsize)byteCount);
                  ::memory_set(transparentPixels.data(), 0, transparentPixels.size());
               }
               pbitmap->write_pixels(size, {},
                  (const ::image32_t *)transparentPixels.data(), stride, true);
               if (!payload("reactos_frame_clear_traced").is_true())
               {
                  informationf("ReactOSFrameClear bitmap=%p size=(%d,%d) raw pixels replaced",
                     pbitmap.m_p, size.cx, size.cy);
                  payload("reactos_frame_clear_traced") = true;
               }
            }
         }
      }
#endif




      //// Layout and drawing use the same graphics object. Restore
      //// the acquired frame target and clip before drawing so no
      //// layout-time state, or newer window-wide geometry, can
      //// affect the pixels belonging to this buffer item.
      //set_target_rectangle(rectangleFrame);

      //defer_on_target_rectangle_update();

      //reset_clip();



   }


   void graphics::end_draw()
   {


   }


   void graphics::on_present()
   {


   }


   save_context::save_context(graphics * pdraw2dgraphics)
   {

      m_pgraphics = pdraw2dgraphics;

      try
      {

         if (m_pgraphics != nullptr)
         {

            m_iSavedDC = m_pgraphics->save_graphics_context();
            m_sizeScaling = pdraw2dgraphics->m_sizeScaling;
            m_rectangleTarget = pdraw2dgraphics->get_target_rectangle();
            m_matrix = pdraw2dgraphics->m_matrix;

         }

      }
      catch (...)
      {

      }

   }


   save_context::~save_context()
   {

      try
      {

         if (m_pgraphics != nullptr)
         {

            m_pgraphics->restore_graphics_context(m_iSavedDC);
            m_pgraphics->m_sizeScaling = m_sizeScaling;
            m_pgraphics->m_matrix = m_matrix;
            m_pgraphics->set_target_rectangle(m_rectangleTarget);
            m_pgraphics->update_matrix();

         }

      }
      catch (...)
      {

      }

   }


   void graphics::_get(::geometry2d::matrix & matrix)
   {

      //return false;

   }


   void graphics::_set(const ::geometry2d::matrix & matrix)
   {

      //return false;

   }


   ::string graphics::translation_friendly_text()
   {

      return ::string_formatf("(%g, %g)", m_matrix.c1, m_matrix.c2);

   }


   ::string graphics::clip_box_friendly_text()
   {

      ::f64_rectangle rectangle;

      auto iClipBox = get_clip_box(rectangle);

      if (iClipBox <= 0)
      {

         return "(empty)";

      }

      return ::string_formatf("(%g, %g)-(%g, %g)", rectangle.left, rectangle.top, rectangle.right, rectangle.bottom);

   }

   void graphics::get(::geometry2d::matrix & matrix)
   {

      matrix = m_matrix;

      //return true;

   }


   void graphics::set(const ::geometry2d::matrix & matrix)
   {

      m_matrix = matrix;

      update_matrix();

   }


   void graphics::update_matrix()
   {

      auto scaling = ::geometry2d::matrix::scaling(m_sizeScaling);

      //::f64_point pointImage;

      //if (m_pgraphicsbufferitem)
      //{

      //   if (m_pgraphicsbufferitem->m_pimageBufferItem)
      //   {

      //      pointImage = m_pgraphicsbufferitem->m_pimageBufferItem->m_point;

      //   }

      //}

      auto translation = ::geometry2d::matrix::translation(m_pointTarget);

      auto matrix = scaling * m_matrix * translation;

      if (is_y_flip())
      {

         ::f64_size sizeYFlip(1.0, -1.0);

         auto scalingYFlip = ::geometry2d::matrix::scaling(sizeYFlip);

         auto sizeTotal = m_sizeTarget;

         ::f64_size pointYFlip(0, sizeTotal.height());

         auto translationYFlip = ::geometry2d::matrix::translation(pointYFlip);

         matrix = matrix * scalingYFlip * translationYFlip;

      }

      _set(matrix);

   }


   // void graphics::_get(::draw2d::offset_context* poffsetcontext)
   // {
   //
   //    poffsetcontext->m_poffsetable = this;
   //    poffsetcontext->m_point = m_pointOrigin;
   //    poffsetcontext->m_size = impact_size();
   //
   // }
   //
   //
   // void graphics::_set(::draw2d::offset_context* poffsetcontext)
   // {
   //
   //    if (poffsetcontext->m_poffsetable != this)
   //    {
   //
   //       throw ::exception(error_wrong_state);
   //
   //    }
   //
   //    m_pointOrigin = poffsetcontext->m_point;
   //    m_sizeImpact2 = poffsetcontext->m_size;
   //
   //    update_matrix();
   //
   // }



   void graphics::append(const ::geometry2d::matrix & matrix)
   {

      m_matrix.append(matrix);

      update_matrix();

   }


   void graphics::prepend(const ::geometry2d::matrix & matrix)
   {

      m_matrix.prepend(matrix);

      update_matrix();

   }


   void graphics::draw_rect_side(const ::f64_rectangle & rectangle, enum_border eborder)
   {

      if (eborder & e_border_top)
      {

         line(
            rectangle.top_left(),
            rectangle.top_right());

      }

      if (eborder & e_border_right)
      {

         line(
            rectangle.top_right(),
            rectangle.bottom_right());

      }

      if (eborder & e_border_bottom)
      {

         line(
            rectangle.bottom_right(),
            rectangle.bottom_left());

      }

      if (eborder & e_border_left)
      {

         line(
            rectangle.bottom_left(),
            rectangle.top_left());

      }

   }


   void graphics::draw_border(const ::f64_rectangle & rectangleParam, const ::color::color & color, ::i32 iWidth)
   {

      ::f64_rectangle rectangle(rectangleParam);

      rectangle.inflate(iWidth + 1, iWidth + 1);

      auto pdraw2dpenThis = m_pdraw2dpen;

      pen_pointer pdraw2dpen1(e_create, this);

      pdraw2dpen1->create_solid(iWidth, color);

      pdraw2dpen1->m_epenalign = e_pen_align_inset;

      set(pdraw2dpen1);

      draw_rectangle(rectangle);

      set(pdraw2dpenThis);

   }


   void graphics::clear_current_point()
   {

      m_bHasCurrentPoint = false;
      //throw ::exception(todo);

      //return ::success_none;

   }


   void graphics::nanosvg_drawframe(NSVGimage* pnsvgimage, ::i32 x, ::i32 y, ::i32 w, ::i32 h)
   {

      //::f32 impact[4], cx, cy, hw, hh, aspect, px;

      auto pdraw2dpath = createø < ::draw2d::path >();

      pdraw2dpath->nanosvg_drawframe(pnsvgimage, x, y, w, h);

      save_context savecontext(this);

      set_target_rectangle(::f64_rectangle_dimension(x, y, w, h));

      auto pdraw2dpen = createø < ::draw2d::pen >();

      pdraw2dpen->create_solid(1.0, argb(255, 0, 128, 0));

      set(pdraw2dpen);

      draw(pdraw2dpath);

   }


   void graphics::nanosvg(const ::scoped_string & scopedstr, ::i32 x, ::i32 y, ::i32 w, ::i32 h)
   {

      struct NSVGimage* pnsvgimage;

      pnsvgimage = nsvgParse((char_pointer )(const_char_pointer )scopedstr, "px", 96);

      nanosvg_drawframe(pnsvgimage, x, y, w, h);

      nsvgDelete(pnsvgimage);

   }


   bool graphics::_set(::geometry2d::item * pitem)
   {

      auto eitem = pitem->type();

      switch (eitem)
      {
         case ::draw2d::e_item_begin_figure:
            return _set(::draw2d::e_item_begin_figure);
         case ::draw2d::e_item_close_figure:
            return _set(::draw2d::e_item_close_figure);
         case ::draw2d::e_item_end_figure:
            return _set(::draw2d::e_item_end_figure);
         case ::draw2d::e_item_arc:
            return _set(pitem->cast <::geometry2d::arc_item>()->m_item);
            //case ::draw2d::e_item_line:
            //   return _set(pshape->shape < ::line > ());
         case ::draw2d::e_item_line: {

            auto plineitem=pitem->cast<::geometry2d::line_item>();

            if(::is_null(plineitem))
            {

               throw ::exception(error_wrong_state);

            }

            return _set(plineitem->m_item);

         }
            //case ::draw2d::e_item_lines:
            //   return _set(pshape->shape < ::lines > ());
         case ::draw2d::e_item_lines:
            return _set(pitem->cast <::geometry2d::lines_item>()->m_item);
            //case ::draw2d::e_item_rect:
            //   return _set(pshape->shape < ::i32_rectangle > ());
         case ::draw2d::e_item_rectangle:
            return _set(pitem->cast <::geometry2d::rectangle_item>()->m_item);
            //case ::draw2d::e_item_polygon:
            //   return _set(pshape->shape < ::i32_polygon > ());
         case ::draw2d::e_item_ellipse:
            return _set(pitem->cast <::geometry2d::ellipse_item>()->m_item);
         case ::draw2d::e_item_polygon:
            return _set(pitem->cast <::geometry2d::polygon_item>()->m_polygon);
         case ::draw2d::e_item_text_out:
            return _set(pitem->cast <::geometry2d::text_out_item>()->m_item);
         case ::draw2d::e_item_draw_text:
            return _set(pitem->cast <::geometry2d::draw_text_item>()->m_item);
         default:
            throw "unexpected simple os graphics matter type";
      }

      return false;

   }

      bool graphics::_set(const ::draw2d::enum_item & eitem)
      {

      return false;

      }


      bool graphics::_set(const ::f64_arc & arc, const ::pointer<::draw2d::region>& pregion)
      {

         return false;

      }
//      bool graphics::_set(const ::line & line)
//      {
//
//         return false;
//
//      }
//      bool graphics::_set(const ::lines & lines)
//      {
//
//         return false;
//
//      }
      bool graphics::_set(const ::f64_rectangle & rectangle, const ::pointer<::draw2d::region>& pregion)
      {

         return false;

      }
      bool graphics::_set(const ::f64_ellipse & ellipse, const ::pointer<::draw2d::region>& pregion)
      {

         return false;

      }
      bool graphics::_set(const ::f64_polygon_base & polygon, const ::pointer<::draw2d::region>& pregion)
      {

         return false;

      }
      bool graphics::_set(const ::write_text::text_out & textout, const ::pointer<::draw2d::region>& pregion)
      {

         return false;

      }
      bool graphics::_set(const ::write_text::draw_text & drawtext, const ::pointer<::draw2d::region>& pregion)
      {

         return false;

      }


      bool graphics::_set(const ::f64_arc & arc, const ::pointer<::draw2d::path>& pdraw2dpath)
      {

         return false;

      }
      bool graphics::_set(const ::f64_line & line, const ::pointer<::draw2d::path>& pdraw2dpath)
      {

         return false;

      }
      bool graphics::_set(const ::f64_lines & lines, const ::pointer<::draw2d::path>& pdraw2dpath)
      {

         return false;

      }
      bool graphics::_set(const ::f64_rectangle & rectangle, const ::pointer<::draw2d::path>& pdraw2dpath)
      {

         return false;

      }
      bool graphics::_set(const ::f64_ellipse & ellipse, const ::pointer<::draw2d::path>& pdraw2dpath)
      {

         return false;

      }
      bool graphics::_set(const ::f64_polygon_base & polygon, const ::pointer<::draw2d::path>& pdraw2dpath)
      {

         return false;

      }
      bool graphics::_set(const ::write_text::text_out & textout, const ::pointer<::draw2d::path>& pdraw2dpath)
      {

         return false;

      }
      bool graphics::_set(const ::write_text::draw_text & drawtext, const ::pointer<::draw2d::path>& pdraw2dpath)
      {

         return false;

      }


      bool graphics::_set(const ::f64_arc & arc)
      {

         return false;

      }
      bool graphics::_set(const ::f64_line & line)
      {

         return false;

      }
      bool graphics::_set(const ::f64_lines & lines)
      {

         return false;

      }
      bool graphics::_set(const ::f64_rectangle & rectangle)
      {

         return false;

      }
      bool graphics::_set(const ::f64_ellipse & ellipse)
      {

         return false;

      }
      bool graphics::_set(const ::f64_polygon_base & polygon)
      {

         return false;

      }
      bool graphics::_set(const ::write_text::text_out & textout)
      {

         return false;

      }
      bool graphics::_set(const ::write_text::draw_text & drawtext)
      {

         return false;

      }


} // namespace draw2d



