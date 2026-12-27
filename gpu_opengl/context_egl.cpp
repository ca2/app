#include "platform.h"
#ifdef HAS_WAYLAND_EGL
#include <wayland-egl.h>
#endif
//
//  context_egl.cpp
//  gpu_opengl
//
//  From context_cgl.h by camilo on 2025-12-26 03:30 <3ThomasBorregaardSørensen!!
//  Copyright (c) 2020 Camilo Sasuke Thomas Borregaard Soerensen. All rights reserved.
//

#include <X11/X.h>
#include "_gpu_opengl.h"
#include "device_egl.h"
#include "apex/gpu/approach.h"
#include "bred/gpu/context_lock.h"
#if defined(MACOS)
#include <OpenGL/OpenGL.h>
//#include <glad/glad.h>
//#include <OpenGL/CGLTypes.h>
//////#include <OpenGL/glu.h>
#include <OpenGL/gl3.h>
#include <OpenGL/glext.h>
#endif
#include "context_egl.h"
#include "acme/windowing/native_surface_provider.h"
//#include "opengl.h"
#include "acme/platform/application.h"
#include "aura/graphics/image/image.h"
#include "aura/platform/system.h"
#include "aura/windowing/window.h"
#ifdef HAS_ACME_WINDOWING_X11
#include "acme_windowing_x11/_.h"
#include "acme_windowing_x11/window.h"
#endif
const_char_pointer eglErrorString(EGLint error);
#ifdef WITH_X11
#include <X11/Xlib.h>
#endif

//#define ENABLE_GL_DEBUG_OUTPUT


namespace opengl
{


   void * operating_system_current_context()
   {

      auto eglcontext = eglGetCurrentContext();

      return eglcontext;

   }


}


namespace gpu_opengl
{


   void defer_bind_egl_api();
   bool is_glad_gl_loaded();

   // should be called within a currently selected egl context
   void load_glad_gl(::gpu::context * pgpucontext);



   ::pointer <::gpu::context > allocate_egl_context(::particle * pparticle)
   {

      return pparticle->create_newø < context_egl >();

   }


   context_egl::context_egl()
   {

      //m_emode = e_mode_egl;
      m_bEGLWindowSurface = false;
      m_eglcontext = EGL_NO_CONTEXT;
      m_eglsurface = EGL_NO_SURFACE;
      m_taskindexLock = -1;

   }


   context_egl::~context_egl()
   {
      ::cast<::gpu_opengl::device_egl> device = m_pgpudevice;
      if (device && device->m_bWayland)
      {
         {
            if (eglGetCurrentContext() == m_eglcontext)
               eglMakeCurrent(device->m_egldisplay, EGL_NO_SURFACE, EGL_NO_SURFACE, EGL_NO_CONTEXT);
            if (m_eglsurface != EGL_NO_SURFACE) eglDestroySurface(device->m_egldisplay, m_eglsurface);
            if (m_eglcontext != EGL_NO_CONTEXT) eglDestroyContext(device->m_egldisplay, m_eglcontext);
         }
         if (m_pwaylandEglWindow)
         {
#ifdef HAS_WAYLAND_EGL
            wl_egl_window_destroy(m_pwaylandEglWindow);
#endif
         }
      }
      if (m_pnativeSurfaceProvider) m_pnativeSurfaceProvider->release_external_presentation();
   }

   void context_egl::on_resize(const ::i32_size & size, ::draw2d::domain * domain, ::draw2d::graphics * graphics)
   {
#ifdef HAS_WAYLAND_EGL
      if (m_pwaylandEglWindow && size.cx > 0 && size.cy > 0)
         wl_egl_window_resize(m_pwaylandEglWindow, size.cx, size.cy, 0, 0);
#endif
      ::gpu::context::on_resize(size, domain, graphics);
   }


#ifdef ENABLE_GL_DEBUG_OUTPUT

   void APIENTRY gl_debug_callback(
    GLenum source,
    GLenum type,
    GLuint id,
    GLenum severity,
    GLsizei length,
    const GLchar_pointer message,
    const void* userParam)
   {

      auto pcontextegl = (context_egl *)userParam;

      pcontextegl->informationf("GL DEBUG : src=0x%x typ=0x%x id=%u severity=0x%x", source, type, id, severity);

      pcontextegl->informationf("GL DEBUG : %s", message);

   }

#endif


   void context_egl::__create_egl_context(bool bForWindow)
   {

      auto pgpuapproach = platform_application()->get_gpu_approach();

      ::cast < ::gpu_opengl::device_egl > pegldevice = m_pgpudevice;

      auto egldisplay = pegldevice->m_egldisplay;

      if (egldisplay == EGL_NO_DISPLAY)
      {

         throw ::exception(::error_wrong_state);

      }

      EGLConfig eglconfig;

      if (bForWindow && pegldevice->m_bWayland)
      {
         eglconfig = pegldevice->m_eglconfigWindow;
      }
      else if (bForWindow)
      {

         if (!pegldevice->_simplified_find_config_for_x11_window4(
            pegldevice->m_eglconfigWindow,
            pegldevice->m_lX11NativeVisualId, false))
         {

            warning("Couldn't find window config with transparent visual");

            if (!pegldevice->_simplified_find_config_for_x11_window4(
               pegldevice->m_eglconfigWindow,
               pegldevice->m_lX11NativeVisualId, true))
            {

               warning("Couldn't find window config with opaque visual");

               throw ::exception(::error_failed);

            }

         }

         if (pegldevice->m_eglconfigWindow == EGL_NO_CONFIG_KHR)
         {

            throw ::exception(::error_failed);

         }

         if (pegldevice->m_lX11NativeVisualId < 0)
         {

            throw ::exception(::error_failed);

         }

         eglconfig = pegldevice->m_eglconfigWindow;

      }
      else
      {

         eglconfig = pegldevice->m_eglconfigPBuffer;

      }

      if (eglconfig == EGL_NO_CONFIG_KHR)
      {

         throw ::exception(error_wrong_state);

      }

      defer_bind_egl_api();

      auto eglcontextPrimary = pegldevice->m_eglcontextPrimary;

      EGLint ctx_attribs45[] = {
         EGL_CONTEXT_MAJOR_VERSION, 4,
         EGL_CONTEXT_MINOR_VERSION, 5,
         EGL_CONTEXT_OPENGL_PROFILE_MASK, EGL_CONTEXT_OPENGL_CORE_PROFILE_BIT,
         EGL_NONE
      };

      EGLint ctx_attribs33[] = {
         EGL_CONTEXT_MAJOR_VERSION, 3,
         EGL_CONTEXT_MINOR_VERSION, 3,
         EGL_CONTEXT_OPENGL_PROFILE_MASK, EGL_CONTEXT_OPENGL_CORE_PROFILE_BIT,
         EGL_NONE
      };

      EGLint ctx_attribsDefault[] = { EGL_NONE };

      EGLint error33 = EGL_SUCCESS;
      EGLint error45 = EGL_SUCCESS;

      // Match the OpenGL 3.3 core profile requested by the WGL backend.
      m_eglcontext = eglCreateContext(egldisplay, eglconfig, eglcontextPrimary, ctx_attribs33);

      if (m_eglcontext == EGL_NO_CONTEXT)
      {

         error33 = eglGetError();

         m_eglcontext = eglCreateContext(egldisplay, eglconfig, eglcontextPrimary, ctx_attribs45);

      }

      if (m_eglcontext == EGL_NO_CONTEXT)
      {

         error45 = eglGetError();

         m_eglcontext = eglCreateContext(egldisplay, eglconfig, eglcontextPrimary, ctx_attribsDefault);

      }

      if (m_eglcontext == EGL_NO_CONTEXT)
      {

         ::i32 iError = eglGetError();

         const ::scoped_string & scopedstrError = eglQueryString(egldisplay, iError);

         ::string strError;

         strError.formatf(
            "Failed to create an OpenGL context (4.5 error=0x%x, 3.3 error=0x%x, default error=0x%x; final eglError: %s : 0x%x)",
            error45,
            error33,
            iError,
            ::string(scopedstrError).c_str(),
            iError);

         warning() << strError;

         throw ::exception(::error_failed, strError);

      }

      if (!pegldevice->m_eglcontextPrimary)
      {

         pegldevice->m_eglcontextPrimary = m_eglcontext;

      }

   }


   void context_egl::__on_after_egl_context_and_surface_creation()
   {

      if (!is_glad_gl_loaded())
      {

         ::gpu::context_lock contextlock(this);

         //_context_lock();

         load_glad_gl(this);

         auto pszGlVersion = glGetString(GL_VERSION);

         auto pszGlRenderer = glGetString(GL_RENDERER);

         printf("GL_VERSION = %s\n", pszGlVersion);

         printf("GL_RENDERER = %s\n", pszGlRenderer);


      }

      //m_itaskGpu = ::current_itask();

      //return ::success;



   }


   // void context_egl::swap_buffers()
   // {
   //
   //    ::cast < ::gpu_opengl::device_egl > pegldevice = m_pgpudevice;
   //
   //    pegldevice->_swap_buffers();
   //
   // }


   void context_egl::__create_egl_window_surface(::acme::windowing::window * pacmewindowingwindow)
   {

      ::cast < ::gpu_opengl::device_egl > pegldevice = m_pgpudevice;

      auto egldisplay = pegldevice->m_egldisplay;

      if (egldisplay == EGL_NO_DISPLAY)
      {

         throw ::exception(::error_wrong_state);

      }

      EGLConfig eglconfig = pegldevice->m_eglconfigWindow;

      if (eglconfig == EGL_NO_CONFIG_KHR)
      {

         throw ::exception(error_wrong_state);

      }

      if (pegldevice->m_bWayland)
      {
#ifdef HAS_WAYLAND_EGL
         auto surface = static_cast<::wl_surface *>(pacmewindowingwindow->native_wayland_surface());
         if (!surface) throw ::exception(error_wrong_state, "Native Wayland surface is unavailable");
         m_pwindowSurface = pacmewindowingwindow;
         m_pnativeSurfaceProvider = dynamic_cast<::acme::windowing::native_surface_provider *>(pacmewindowingwindow);
         if (m_pnativeSurfaceProvider) m_pnativeSurfaceProvider->acquire_external_presentation();
         const auto size = pacmewindowingwindow->m_sizeWindow;
         m_pwaylandEglWindow = wl_egl_window_create(surface, maximum(1, size.cx), maximum(1, size.cy));
         if (!m_pwaylandEglWindow) throw ::exception(error_failed, "Cannot create Wayland EGL window");
         m_eglsurface = eglCreateWindowSurface(egldisplay, eglconfig,
            reinterpret_cast<EGLNativeWindowType>(m_pwaylandEglWindow), nullptr);
         if (m_eglsurface == EGL_NO_SURFACE)
         {
            wl_egl_window_destroy(m_pwaylandEglWindow); m_pwaylandEglWindow = nullptr;
            throw ::exception(error_failed, "Cannot create native Wayland EGL surface");
         }
         m_bEGLWindowSurface = true;
         m_pwindowSurface = pacmewindowingwindow;
         return;
#else
         throw ::exception(error_not_supported, "Wayland EGL is not enabled in this build");
#endif
      }

      EGLNativeWindowType window = (EGLNativeWindowType) pacmewindowingwindow->native_x11_window();
#ifdef HAS_ACME_WINDOWING_X11
      ::cast < ::x11::acme::windowing::window > px11window = pacmewindowingwindow;
      if (!window && px11window)
      {
         window = (EGLNativeWindowType) px11window->__x11_window();
      }
#endif

      if (window == None)
      {

         throw ::exception(error_wrong_state);

      }

      m_pnativeSurfaceProvider = dynamic_cast<::acme::windowing::native_surface_provider *>(pacmewindowingwindow);
      if (m_pnativeSurfaceProvider)
      {
         m_pnativeSurfaceProvider->acquire_external_presentation();
      }

#if defined(WITH_X11) && defined(HAS_ACME_WINDOWING_X11)

      // Get the visual ID from the EGL config
      EGLint visualId;
      eglGetConfigAttrib(egldisplay, eglconfig, EGL_NATIVE_VISUAL_ID, &visualId);
      information("EGL config visual ID: {}", visualId);

      // Get the X11 window's visual
      auto display = px11window->__x11_display();
      XWindowAttributes attrs;
      XGetWindowAttributes(display, static_cast<Window>(px11window->__x11_window()), &attrs);
      information("X11 window visual ID: {}", attrs.visual->visualid);

      // They should match!
      if (visualId != (EGLint)attrs.visual->visualid) {
         warning("Visual ID mismatch! EGL={} X11={}", visualId, attrs.visual->visualid);
      }

#endif

      EGLint surface_attribs[] = {
         EGL_RENDER_BUFFER, EGL_BACK_BUFFER,
         EGL_NONE
      };

      // Step 6 - Create a surface to draw to.
      m_eglsurface = eglCreateWindowSurface(egldisplay, eglconfig, window, surface_attribs);

      if (m_eglsurface == EGL_NO_SURFACE)
      {

         ::i32 iError = eglGetError();

         const ::scoped_string & scopedstrError = eglQueryString(egldisplay, iError);

         ::string strError;

         strError.formatf("Failed to create windwo surface (eglError: %s : 0x%x)", ::string(scopedstrError).c_str(), iError);

         warning() << strError;

         throw ::exception(::error_failed, strError);

      }

      m_bEGLWindowSurface = true;

      m_pwindowSurface = pacmewindowingwindow;

   }


   void context_egl::_create_window_context(::acme::windowing::window* pacmewindowingwindow)
   {

      ::cast < ::gpu_opengl::device_egl > pegldevice = m_pgpudevice;

      if (pegldevice->m_bWayland)
      {
         const class ::time timeStart = ::time::now();
         while (!pacmewindowingwindow->native_surface_configured())
         {
            if (timeStart.elapsed() >= 3_s)
               throw ::exception(error_timeout, "Wayland initial configure did not arrive");
            preempt(1_ms);
         }
      }

      pegldevice->m_lX11NativeVisualId = pacmewindowingwindow->m_lX11NativeVisualId;

      __create_egl_context(true);

      __create_egl_window_surface(pacmewindowingwindow);

      __on_after_egl_context_and_surface_creation();

   }


   void context_egl::_create_gpu_context(
      ::gpu::device * pgpudevice,
      const ::gpu::enum_output & eoutput,
      const ::gpu::enum_scene & escene,
      ::draw2d::domain * pdraw2ddomain,
      ::draw2d::graphics * pdraw2dgraphics,
      const ::i32_point & pointInput,
      const ::i32_point & pointOutput,
      const ::i32_size & size,
      const ::i32_size & sizeRaw)
   {

      ::gpu_opengl::context::_create_gpu_context(
         pgpudevice,
         eoutput,
         escene,
         pdraw2ddomain,
         pdraw2dgraphics,
         pointInput,
         pointOutput,
         size,
         sizeRaw);

      if (eoutput == ::gpu::e_output_swap_chain)
      {

         if (!m_puserinteractionTopic)
         {

            throw ::exception(error_wrong_state, "An EGL window context requires its owning interaction");

         }

         auto pacmewindowingwindow = m_puserinteractionTopic->acme_windowing_window();

         if (!pacmewindowingwindow)
         {

            throw ::exception(error_wrong_state, "An EGL window context requires an X11 window");

         }

         _create_window_context(pacmewindowingwindow);

      }
      else
      {

         _create_cpu_buffer(size);

      }

   }


   void context_egl::__create_egl_pbuffer_surface(const ::i32_size & size)
   {

      if (size.is_empty())
      {

         throw ::exception(error_bad_argument);

      }

      //__create_egl_context();

      //  auto pgpuapproach = m_papplication->get_gpu_approach();
      //
      ::cast < ::gpu_opengl::device_egl > pegldevice = m_pgpudevice;

      auto egldisplay = pegldevice->m_egldisplay;

      if (egldisplay == EGL_NO_DISPLAY)
      {

         throw ::exception(::error_wrong_state);

      }

      EGLConfig eglconfig = pegldevice->m_eglconfigPBuffer;

      if (eglconfig == EGL_NO_CONFIG_KHR)
      {

         throw ::exception(error_wrong_state);

      }

      //
      //  defer_bind_egl_api();
      //
      //
      //  EGLint contextAttribs[] = {
      //     EGL_CONTEXT_MAJOR_VERSION, 3,
      //     EGL_CONTEXT_MINOR_VERSION, 3,
      //     //EGL_CONTEXT_OPENGL_PROFILE_MASK, EGL_CONTEXT_OPENGL_CORE_PROFILE_BIT,
      //     // optional debug flag:
      //     //EGL_CONTEXT_FLAGS_KHR, EGL_CONTEXT_OPENGL_DEBUG_BIT_KHR,
      //     EGL_NONE
      // };      // Step 7 - Create a context.
      //  //EGLContext eglContext;
      //  m_eglcontext = eglCreateContext(egldisplay, eglconfig, pegldevice->m_eglcontextPrimary, contextAttribs);
      //  //qDebug() << "egl error" << eglGetError();
      //
      //  if (m_eglcontext == EGL_NO_CONTEXT)
      //  {
      //
      //     ::i32 iError = eglGetError();
      //
      //     const ::scoped_string & scopedstrError = eglQueryString(egldisplay, iError);
      //
      //     ::string strError;
      //
      //     strError.formatf("Failed to create context (eglError: %s : 0x%x)", ::string(scopedstrError).c_str(), iError);
      //
      //     warning() << strError;
      //
      //     throw ::exception(::error_failed, strError);
      //
      //  }
      //
      //  if (!pegldevice->m_eglcontextPrimary)
      //  {
      //
      //     pegldevice->m_eglcontextPrimary = m_eglcontext;
      //
      //  }

      EGLint pbufferAttribs[5];
      pbufferAttribs[0] = EGL_WIDTH;
      pbufferAttribs[1] = size.cx;
      pbufferAttribs[2] = EGL_HEIGHT;
      pbufferAttribs[3] = size.cy;
      pbufferAttribs[4] = EGL_NONE;

      // Step 6 - Create a surface to draw to.
      m_eglsurface = eglCreatePbufferSurface(egldisplay, eglconfig, pbufferAttribs);

      if (m_eglsurface == EGL_NO_SURFACE)
      {

         ::i32 iError = eglGetError();

         const ::scoped_string & scopedstrError = eglQueryString(egldisplay, iError);

         ::string strError;

         strError.formatf("Failed to create pbuffer surface (eglError: %s : 0x%x)", ::string(scopedstrError).c_str(), iError);

         warning() << strError;

         throw ::exception(::error_failed, strError);

      }

      // _on_after_context_and_surface_creation();

      // if (!is_glad_gl_loaded())
      // {
      //
      //    ::gpu::context_lock contextlock(this);
      //
      //    //_context_lock();
      //
      //    load_glad_gl();
      //
      //    auto pszGlVersion = glGetString(GL_VERSION);
      //
      //    auto pszGlRenderer = glGetString(GL_RENDERER);
      //
      //    printf("GL_VERSION = %s\n", pszGlVersion);
      //
      //    printf("GL_RENDERER = %s\n", pszGlRenderer);
      //
      // }
      //
      // //m_itaskGpu = ::current_itask();
      //
      // //return ::success;

   }



   // void context_egl::_create_window_buffer()
   // {
   //
   //    _create_egl_context(m_rectangle.size());
   //
   // }


   void context_egl::_create_cpu_buffer(const ::i32_size & size)
   {

      if (size.is_empty())
      {

         throw ::exception(error_bad_argument);

      }

      __create_egl_context(false);

      __create_egl_pbuffer_surface(size);

      __on_after_egl_context_and_surface_creation();

//       auto pgpuapproach = m_papplication->get_gpu_approach();
//
// //      ::pointer<opengl>popengl = pgpu;
// //
// //      if (::is_null(popengl))
// //      {
// //
// //         return;
// //
// //      }
//
//       //m_itaskGpu = ::current_itask();
//
// //      ulong target = GL_TEXTURE_2D;
// //
// //      ulong internalFormat = GL_RGBA;
// //
// //      long max_level = 0;
// //
// //      CGLError error = CGLCreatePBuffer(size.cx, size.cy, target, internalFormat, max_level, &m_pbuffer);
// //
// //      if(error != kCGLNoError)
// //      {
// //
// //         return ::error_failed;
// //
// //      }
//
// //      EGLint attribList[]=
// //      {
// //
// //         EGL_SURFACE_TYPE, EGL_PBUFFER_BIT,
// //         EGL_RENDERABLE_TYPE, EGL_OPENGL_BIT,
// //         EGL_CONFORMANT, EGL_OPENGL_BIT,
// //         EGL_COLOR_BUFFER_TYPE, EGL_RGB_BUFFER,
// //         EGL_RED_SIZE, 8,
// //         EGL_GREEN_SIZE, 8,
// //         EGL_BLUE_SIZE, 8,
// //         EGL_ALPHA_SIZE, 8,
// //         EGL_LEVEL, 0,
// //         EGL_BUFFER_SIZE, 24,
// //         EGL_NONE
// //
// //      };
//       //check(InMajorVersion > 3 || (InMajorVersion == 3 && InMinorVersion >= 2));
//
// //       CGLPixelFormatAttribute AttribList[] =
// //       {
// //
// //          kCGLPFANoRecovery,
// //          //kCGLPFAAccelerated,
// //          //kCGLPFAOffScreen,
// //          kCGLPFAOpenGLProfile,
// //          (CGLPixelFormatAttribute)kCGLOGLPVersion_3_2_Core,
// //          kCGLPFAColorSize, (CGLPixelFormatAttribute)32,
// //          kCGLPFADepthSize, (CGLPixelFormatAttribute)16,
// //          (CGLPixelFormatAttribute)0
// //
// //       };
// //
// //
// // //      CGLPixelFormatAttribute attribs[] =
// // //      {
// // //          kCGLPFAOffScreen,
// // //          kCGLPFAColorSize, 32,
// // //          NULL
// // //      } ;
// // //      CGLPixelFormatObj pixelFormatObj ;
// // //      long numPixelFormats ;
// // //      CGLChoosePixelFormat( attribs, &pixelFormatObj, &numPixelFormats ) ;
// //
// //       CGLPixelFormatObj PixelFormat;
// //
// //       GLint NumFormats = 0;
// //
// //       auto error = CGLChoosePixelFormat(AttribList, &PixelFormat, &NumFormats);
// //
// //       if(error != kCGLNoError)
// //       {
// //
// //          //return ::error_failed;
// //
// //          return;
// //
// //       }
// //
// //       error = CGLCreateContext(PixelFormat, NULL, &m_context);
// //
// //       if(error != kCGLNoError)
// //       {
// //
// //          //return ::error_failed;
// //
// //          return;
// //
// //       }
// //
// //       error = CGLDestroyPixelFormat(PixelFormat);
// //
// //       if(error != kCGLNoError)
// //       {
// //
// //          //return ::error_failed;
// //
// //          return;
// //
// //       }
// //
// //       defer_make_current();
// //       //::e_status estatus = make_current();
// //
// // //      if(!estatus)
// // //      {
// // //
// // //         //return estatus;
// // //
// // //         return;
// // //
// // //      }
// //
// //       auto cx = context::m_pcpubuffer->m_pimagetarget->m_pimage->width();
// //       auto cy = context::m_pcpubuffer->m_pimagetarget->m_pimage->height();
// //       auto scan = context::m_pcpubuffer->m_pimagetarget->m_pimage->m_iScan;
// //       auto data=context::m_pcpubuffer->m_pimagetarget->m_pimage->data();
// //
// //       error = CGLSetOffScreen(m_context, cx,
// //                               cy, scan, data) ;
// //
// //       if(error != kCGLNoError)
// //       {
// //
// //          //return ::error_failed;
// //
// //          return;
// //
// //       }
//
//       ::cast < ::gpu_opengl::device_egl > pegldevice = m_pgpudevice;
//
//       auto egldisplay = pegldevice->m_egldisplay;
//
//       auto & eglconfig = pegldevice->m_eglconfig;
//
//       defer_bind_egl_api();
//
//
//       EGLint pbufferAttribs[5];
//       pbufferAttribs[0] = EGL_WIDTH;
//       pbufferAttribs[1] = size.cx;
//       pbufferAttribs[2] = EGL_HEIGHT;
//       pbufferAttribs[3] = size.cy;
//       pbufferAttribs[4] = EGL_NONE;
//
//       // Step 6 - Create a surface to draw to.
//       m_eglsurface = eglCreatePbufferSurface(egldisplay, eglconfig, pbufferAttribs);
//
//       if (m_eglsurface == EGL_NO_SURFACE)
//       {
//
//          ::i32 iError = eglGetError();
//
//          const ::scoped_string & scopedstrError = eglQueryString(egldisplay, iError);
//
//          fprintf(stderr, "Failed to create pbuffer surface (eglError: %s : 0x%x)\n", ::string(scopedstrError).c_str(), iError);
//
//          throw ::exception(::error_failed);
//
//       }
//
//       EGLint contextAttribs[] =
//       {
//          EGL_CONTEXT_MAJOR_VERSION, 3, // Specifies OpenGL ES 3.0.
//          EGL_CONTEXT_MINOR_VERSION, 3, // Specifies OpenGL ES 3.0.
//          EGL_NONE
//      };
//       // Step 7 - Create a context.
//       //EGLContext eglContext;
//       m_eglcontext = eglCreateContext(egldisplay, eglconfig, NULL, contextAttribs);
//       //qDebug() << "egl error" << eglGetError();
//
//       if (m_eglcontext == EGL_NO_CONTEXT)
//       {
//
//          ::i32 iError = eglGetError();
//
//          const ::scoped_string & scopedstrError = eglQueryString(egldisplay, iError);
//
//          fprintf(stderr, "Failed to create context (eglError: %s : 0x%x)\n", ::string(scopedstrError).c_str(), iError);
//
//          throw ::exception(::error_failed);
//
//       }
//
//       // Make the context current
//       if (!eglMakeCurrent(egldisplay, m_eglsurface, m_eglsurface, m_eglcontext))
//       {
//          throw ::exception(error_wrong_state);
//
//
//       }
//
//       //m_itaskGpu = ::current_itask();
//
//       //return ::success;

   }



   // void context_egl::defer_make_current()
   // {
   //
   //
   //    //
   //    //
   //    // CGLError error = CGLSetCurrentContext(m_context);
   //    //
   //    // bool bMakeCurrentOk = error == kCGLNoError;
   //    //
   //    // if (!bMakeCurrentOk)
   //    // {
   //    //
   //    //    printf("eglMakeCurrent failed!\n");
   //    //
   //    //    //return ::error_failed;
   //    //
   //    //    return;
   //    //
   //    // }
   //    //
   //    // //return ::success;
   //
   //    auto psystem = system();
   //
   //    auto papproach = psystem->m_papplicationMain->gpu_approach();
   //
   //    auto pgpudevice = papproach->get_gpu_device();
   //
   //    ::cast < ::gpu_opengl::device_egl > pegldevice = pgpudevice;
   //
   //    auto egldisplay = pegldevice->m_egldisplay;
   //
   //    if (egldisplay == EGL_NO_DISPLAY)
   //    {
   //
   //       throw ::exception(error_wrong_state);
   //
   //    }
   //
   //    if (m_eglcontext && m_eglsurface)
   //    {
   //
   //       //auto & eglconfig = pegldevice->m_eglconfig;
   //
   //       if (!eglMakeCurrent(egldisplay, m_eglsurface, m_eglsurface, m_eglcontext))
   //       {
   //
   //          auto error = eglGetError();
   //          ::string strMessage;
   //
   //          strMessage << "eglMakeCurrent failed: " << eglErrorString(error) ;
   //          warning() << strMessage;
   //          throw ::exception(error_wrong_state,strMessage);
   //
   //       }
   //
   //    }
   //
   //
   // }


//   void context_egl::_create_offscreen_window(const i32_size& size)
//   {

//      _create_egl_context(size);

//   }


   void context_egl::destroy_cpu_buffer()
   {

      ::cast < ::gpu_opengl::device_egl > pegldevice = m_pgpudevice;

      auto egldisplay = pegldevice->m_egldisplay;
      //
      //
      // CGLError error = CGLSetCurrentContext(m_contextOld);
      //
      // if(error != kCGLNoError)
      // {
      //
      //    //return ::error_failed;
      //
      // }
      
      //return ::success;

      if (!eglMakeCurrent(egldisplay, EGL_NO_SURFACE, EGL_NO_SURFACE, EGL_NO_CONTEXT))
      {

         throw ::exception(error_wrong_state);

      }


   }


   string context_egl::get_shader_version_text()
   {

      return "version 300 es";

   }


   void context_egl::_translate_shader(string_array_base & stra)
   {

      character_count iFindPrecision = stra.case_insensitive_find_first_begins("precision ");

      if(iFindPrecision >= 0)
      {

         stra[iFindPrecision] = "precision highp float;";

      }
      else
      {

         stra.insert_at(1, "precision highp float;");

         iFindPrecision = 1;

      }

      auto iFind = stra.case_insensitive_find_first_begins("out vec4 ");

      if(::found(iFind))
      {

         stra[iFind] = "out vec4 fragmentColor;";

      }
      else
      {

         stra.insert_at(iFindPrecision + 1, "out vec4 fragmentColor;");

      }

      for(auto & str : stra)
      {
      
         str.find_replace("gl_FragColor", "fragmentColor");
         
      }
   }



   void context_egl::_context_lock()
   {

      ::cast < ::gpu_opengl::device_egl > pegldevice = m_pgpudevice;

      _synchronous_lock synchronouslock(pegldevice->synchronization());

      auto egldisplay = pegldevice->m_egldisplay;

      auto eglcontextCurrent = eglGetCurrentContext();

      if (eglcontextCurrent != EGL_NO_CONTEXT || m_taskindexLock != -1)
      {

         throw ::exception(error_wrong_state);

      }

        // defer_bind_egl_api();

         // Make the context current
      if (!eglMakeCurrent(egldisplay, m_eglsurface, m_eglsurface, m_eglcontext))
      {

         ::i32 iError = eglGetError();

         auto pszError = eglQueryString(egldisplay, iError);

         ::string strError;

         strError.formatf("Failed to set current egl context/surface (eglError: %s : 0x%x)", pszError, iError);

         warning() << strError;

         throw ::exception(error_wrong_state, strError);

      }

      m_taskindexLock = ::current_task_index();

//      load_glad_gl();



         // load_glad_gl();

      //}
      // else
      // {
      //
      //    information() << "Context is already current";
      //
      // }

#ifdef ENABLE_GL_DEBUG_OUTPUT
      if (glEnable)
      {

         glEnable(GL_DEBUG_OUTPUT);
         glEnable(GL_DEBUG_OUTPUT_SYNCHRONOUS);
         glDebugMessageCallback(gl_debug_callback, this);

         /* optional: be very verbose */
         glDebugMessageControl(
             GL_DONT_CARE, GL_DONT_CARE, GL_DONT_CARE,
             0, NULL, GL_TRUE);

      }
#endif

   }

   void context_egl::_context_unlock()
   {

      ::cast < ::gpu_opengl::device_egl > pegldevice = m_pgpudevice;

      _synchronous_lock synchronouslock(pegldevice->synchronization());

      auto egldisplay = pegldevice->m_egldisplay;

      auto taskindex = ::current_task_index();

      auto eglcontextCurrent = eglGetCurrentContext();

      if (taskindex != m_taskindexLock || eglcontextCurrent != m_eglcontext)
      {

         throw ::exception(error_wrong_state);

      }

      if (!eglMakeCurrent(egldisplay, EGL_NO_SURFACE, EGL_NO_SURFACE, EGL_NO_CONTEXT))
      {

         ::i32 iError = eglGetError();

         const ::scoped_string & scopedstrError = eglQueryString(egldisplay, iError);

         ::string strError;

         strError.formatf("Failed to clear current egl context/surface (eglError: %s : 0x%x)", ::string(scopedstrError).c_str(), iError);

         warning() << strError;

         throw ::exception(error_wrong_state, strError);

      }

      m_taskindexLock = -1;

   }


   void context_egl::assert_there_is_current_context()
   {

      auto eglcontextCurrent = eglGetCurrentContext();

      if (eglcontextCurrent == EGL_NO_CONTEXT)
      {

         throw ::exception(error_wrong_state);

      }

   }


   void context_egl::ensure_context_current_for_glad()
   {

      auto eglcontextCurrent = eglGetCurrentContext();

      if (eglcontextCurrent == m_eglcontext && m_eglcontext != EGL_NO_CONTEXT)
      {

         if (m_taskindexLock == -1)
         {

            m_taskindexLock = ::current_task_index();

         }

         return;

      }

      if (eglcontextCurrent != EGL_NO_CONTEXT)
      {

         throw ::exception(error_wrong_state, "A different EGL context is current while initializing OpenGL");

      }

      if (m_eglcontext == EGL_NO_CONTEXT || m_eglsurface == EGL_NO_SURFACE)
      {

         throw ::exception(error_wrong_state, "The EGL context or surface is not ready for OpenGL initialization");

      }

      auto taskindex = ::current_task_index();

      if (m_taskindexLock != -1 && m_taskindexLock != taskindex)
      {

         throw ::exception(error_wrong_state, "The EGL context is locked by a different task");

      }

      ::cast < ::gpu_opengl::device_egl > pegldevice = m_pgpudevice;

      auto egldisplay = pegldevice->m_egldisplay;

      if (!eglMakeCurrent(egldisplay, m_eglsurface, m_eglsurface, m_eglcontext))
      {

         auto iError = eglGetError();

         ::string strError;

         strError.formatf("Failed to restore EGL context before GLAD initialization (eglError=0x%x)", iError);

         throw ::exception(error_wrong_state, strError);

      }

      m_taskindexLock = taskindex;

      if (eglGetCurrentContext() != m_eglcontext)
      {

         throw ::exception(error_wrong_state, "eglMakeCurrent succeeded but did not select the expected EGL context");

      }

   }


   void context_egl::swap_buffers()
   {

      if (m_eoutput != ::gpu::e_output_swap_chain)
      {

         throw ::exception(error_wrong_state);

      }

      if (!m_bEGLWindowSurface)
      {

         throw ::exception(error_wrong_state);

      }

      if (!m_pwindowSurface)
      {

         information("context_egl::swap_buffers No gpu::context");

         return;

      }

      // A hidden Wayland surface is unmapped and must complete a new
      // configure handshake before another buffer may be committed.
      if (m_pwaylandEglWindow && !m_pwindowSurface->native_surface_configured())
      {
         return;
      }

      if (!m_pwaylandEglWindow && m_pwindowSurface->m_lX11MapNotify != 1)
      {

         information("context_egl::swap_buffers m_lX11MapNotify != 1");

         return;

      }

      ::cast < ::gpu_opengl::device_egl > pegldevice = m_pgpudevice;

      auto egldisplay = pegldevice->m_egldisplay;

      // Check for GL errors
      GLenum glError = glGetError();
      if (glError != GL_NO_ERROR) {
         warning("OpenGL error before swap: 0x{:x}", glError);
      }

      // eglSwapBuffers flushes the current context. A readback or eglWaitGL
      // here would unnecessarily wait for every frame on the CPU.
      if (!eglSwapBuffers(egldisplay, m_eglsurface))
      {

         ::i32 iError = eglGetError();

         const ::scoped_string & scopedstrError = eglQueryString(egldisplay, iError);

         ::string strError;

         strError.formatf("Failed to clear current egl context/surface (eglError: %s : 0x%x)", ::string(scopedstrError).c_str(), iError);

         warning() << strError;

         throw ::exception(error_wrong_state, strError);

      }

      eglWaitNative(EGL_CORE_NATIVE_ENGINE);

#if 0
#if defined(WITH_X11) && defined(HAS_ACME_WINDOWING_X11)

      auto pacmewindowingwindow = m_pgpudevice->m_pwindow;
      // Force X11 to update
      auto display = (Display*)pacmewindowingwindow->__x11_Display();
      auto window = (Window)pacmewindowingwindow->__x11_Window();
      XFlush(display);
      XSync(display, False);

      XWindowAttributes attrs;
      XGetWindowAttributes(display, static_cast<Window>(px11window->__x11_window()), &attrs);
      debug("Window map state: {}", attrs.map_state); // Should be 2 (IsViewable)

#endif
#endif

      // if (m_bEGLWindowSurface)
      // {
      //
      //    information() << "seems this is the swap chain context";
      //
      // }

   }


} // namespace gpu_opengl



