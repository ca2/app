// Recreated by camilo on 2026-02-12 14:30 <3ThomasBorregaardSørensen!!
#include "platform.h"
#include "_gpu_opengl.h"
#include "gpu_opengl/approach.h"
#define STB_USE_HUNTER
#include <glad/glad_wgl.h>
#include "acme/platform/application.h"
#include "approach.h"
#include "context_win32.h"
#include "device.h"
#include "device_win32.h"
#include "model_buffer.h"
#include "windowing_win32/window.h"


namespace gpu_opengl
{


   static ::gpu_opengl::approach * opengl_approach(::particle * pparticle)
   {

      ::cast < ::gpu_opengl::approach > pgpuapproach =
         pparticle->platform_application()->gpu_approach();

      if (!pgpuapproach)
      {

         throw ::exception(
            error_wrong_state,
            "The active GPU approach is not gpu_opengl::approach.");

      }

      return pgpuapproach;

   }


   //extern PFNWGLCREATECONTEXTATTRIBSARBPROC loaded_wglCreateContextAttribsARB;
   //extern PFNWGLCHOOSEPIXELFORMATARBPROC loaded_wglChoosePixelFormatARB;

   wgl_context::wgl_context()
   {

      m_hwnd = nullptr;
      m_hdc = nullptr;
      m_hglrc = nullptr;

      m_bDummy = false;
      m_bOwnWindow = false;

      defer_create_synchronization();

   }

   wgl_context::~wgl_context() { destroy(); }


   void wgl_context::create_window_wgl_context(::windowing_win32::window *pwin32windowingwindow) 
   {

      if (m_hwnd || m_hdc || m_hglrc || m_bDummy)
      {

         throw ::exception(error_wrong_state);

      }
      
      m_bOwnWindow = false;

      {

         scoped_dummy_wgl_context wglcontextDummy(this);

         m_hwnd = (HWND) pwin32windowingwindow->_HWND();

         if (!::IsWindow(m_hwnd))
         {

            warning("IsWindow returned false.");

            throw ::exception(error_wrong_state, "IsWindow returned false.");

         }

         m_hdc = ::GetDC(m_hwnd);

         auto pixelFormatOld = GetPixelFormat(m_hdc);

         if (pixelFormatOld)
         {

            warning("GetPixelFormat before: %d", pixelFormatOld);

            throw ::exception(error_wrong_state, "pixel format is already set");

         }

         i32_array_base pixelAttribs;

         pixelAttribs.append({WGL_DRAW_TO_WINDOW_ARB, GL_TRUE});
         pixelAttribs.append({WGL_SUPPORT_OPENGL_ARB, GL_TRUE});
         pixelAttribs.append({WGL_ACCELERATION_ARB, WGL_FULL_ACCELERATION_ARB});
         pixelAttribs.append({WGL_PIXEL_TYPE_ARB, WGL_TYPE_RGBA_ARB});
         pixelAttribs.append({WGL_DOUBLE_BUFFER_ARB, GL_TRUE}); // must be present
         //pixelAttribs.append({WGL_RED_BITS_ARB, 8});
         //pixelAttribs.append({WGL_GREEN_BITS_ARB, 8});
         //pixelAttribs.append({WGL_BLUE_BITS_ARB, 8});
         pixelAttribs.append({WGL_COLOR_BITS_ARB, 32});
         pixelAttribs.append({WGL_ALPHA_BITS_ARB, 8}); 
         pixelAttribs.append({WGL_DEPTH_BITS_ARB, 24});
         pixelAttribs.append({WGL_STENCIL_BITS_ARB, 8});
         if (platform_application()->m_gpu.m_bMultisample2 && platform_application()->m_gpu.m_iSampleCount > 0)
         {
            pixelAttribs.append({WGL_SAMPLE_BUFFERS_ARB, 1});
            pixelAttribs.append({WGL_SAMPLES_ARB, platform_application()->m_gpu.m_iSampleCount});
         }
         pixelAttribs.add(0);

         for (::i32 i = 0; i < pixelAttribs.size(); i++)
         {

            information("pixelAttribs{}={}", i, pixelAttribs[i]);

         }

         //ASSERT(pixelAttribs.size() == 17);

         ::i32 format[64] = {};

         UINT numFormats = 0;

         //auto hglrcDummy = wglGetCurrentContext();

         //if (!hglrcDummy)
         //{

         //   warning("no hglrcDummy");

         //   throw ::exception(error_wrong_state, "no hglrcDummy");

         //}

         //auto hdcDummy = wglGetCurrentDC();

         //if (!hdcDummy)
         //{

         //   warning("no hdcDummy");

         //   throw ::exception(error_wrong_state, "no hdcDummy");

         //}

         if (!wglChoosePixelFormatARB(m_hdc, pixelAttribs.data(), NULL, 1, format, &numFormats))
         {

            warning("wglChoosePixelFormatARB failed");

            throw ::exception(error_failed, "wglChoosePixelFormatARB failed");

         }

         if (numFormats <= 0)
         {

            warning("no Pixel Formats");

            throw ::exception(error_failed, "no Pixel Formats");


         }

         PIXELFORMATDESCRIPTOR pfd{};

         if (!DescribePixelFormat(m_hdc, format[0], sizeof(pfd), &pfd))
         {

            warning("DescribePixelFormat failed");

            throw ::exception(error_failed, "DescribePixelFormat failed");

         }
         
         if (!SetPixelFormat(m_hdc, format[0], &pfd))
         {

            warning("SetPixelFormat failed. SetPixelFormat must be called only once per HDC");

            throw ::exception(error_failed, "SetPixelFormat failed");

         }

         ::i32 contextAttribs[] = {
            WGL_CONTEXT_MAJOR_VERSION_ARB,    3, WGL_CONTEXT_MINOR_VERSION_ARB, 3, WGL_CONTEXT_PROFILE_MASK_ARB,
            WGL_CONTEXT_CORE_PROFILE_BIT_ARB, 0};

         _create_wgl_context(contextAttribs);

         pwin32windowingwindow->m_hglrcProto = m_hglrc;

      }

      //select();

   }


   void wgl_context::_create_wgl_context(::i32 * contextAttribs)
   {

      ::cast<approach> pgpuapproach = platform_application()->get_gpu_approach();

      synchronous_lock synchronouslock(pgpuapproach->synchronization(), DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);

      if (!pgpuapproach->m_hglrcShare)
      {

         ::SetLastError(ERROR_SUCCESS);

         auto hglrcShare = wglCreateContextAttribsARB(m_hdc, nullptr, contextAttribs);

         if (!hglrcShare)
         {

            auto lasterror = ::windows::last_error();

            throw ::exception(
               error_failed,
               {lasterror},
               "Failed to create dedicated WGL share-root context");

         }

         pgpuapproach->m_hglrcShare = hglrcShare;

      }

      ::SetLastError(ERROR_SUCCESS);

      auto hglrc = wglCreateContextAttribsARB(m_hdc, pgpuapproach->m_hglrcShare, contextAttribs);

      if (!hglrc)
      {

         auto lasterror = ::windows::last_error();

         throw ::exception(
            error_failed,
            {lasterror},
            "Failed to create WGL rendering context sharing with the dedicated root");

      }

      m_hglrc = hglrc;


   }


   void wgl_context::create_offscreen_wgl_context()
   {

      if (m_hwnd || m_hdc || m_hglrc || m_bDummy)
      {

         throw ::exception(error_wrong_state);

      }

      {

         scoped_dummy_wgl_context wglcontextDummy(this);

         m_bOwnWindow = true;

         m_hwnd = create_hidden_gl_window();

         m_hdc = GetDC(m_hwnd);

         // ::i32 pixelAttribs[] = {
         //     WGL_DRAW_TO_WINDOW_ARB, GL_TRUE,
         //     WGL_SUPPORT_OPENGL_ARB, GL_TRUE,
         //     WGL_DOUBLE_BUFFER_ARB, GL_TRUE,
         //     WGL_PIXEL_TYPE_ARB, WGL_TYPE_RGBA_ARB,
         //     WGL_COLOR_BITS_ARB, 32,
         //     WGL_DEPTH_BITS_ARB, 24,
         //     WGL_STENCIL_BITS_ARB, 8,
         //     0
         // };
         auto pixelFormatOld = GetPixelFormat(m_hdc);

         if (pixelFormatOld)
         {

            warning("GetPixelFormat before: %d", pixelFormatOld);

            throw ::exception(error_wrong_state, "pixel format is already set");
         }


         i32_array_base pixelAttribs;


         pixelAttribs.append({WGL_DRAW_TO_WINDOW_ARB, GL_TRUE});
         pixelAttribs.append({WGL_SUPPORT_OPENGL_ARB, GL_TRUE});
         pixelAttribs.append({WGL_ACCELERATION_ARB, WGL_FULL_ACCELERATION_ARB});
         // if (pdevice->m_bAddSwapChainSupport)
         //{
         //    pixelAttribs.append({WGL_DOUBLE_BUFFER_ARB, GL_TRUE}); // <-- ::f64 buffering
         // }
         pixelAttribs.append({WGL_PIXEL_TYPE_ARB, WGL_TYPE_RGBA_ARB});
         // pixelAttribs.append({WGL_COLOR_BITS_ARB, 32}); // total color bits
         pixelAttribs.append({WGL_COLOR_BITS_ARB, 24});
         //pixelAttribs.append({WGL_ALPHA_BITS_ARB, 8});
         //pixelAttribs.append({WGL_RED_BITS_ARB, 8});
         //pixelAttribs.append({WGL_GREEN_BITS_ARB, 8});
         //pixelAttribs.append({WGL_BLUE_BITS_ARB, 8});
         pixelAttribs.append({WGL_ALPHA_BITS_ARB, 8}); // <-- alpha support
         pixelAttribs.append({WGL_DEPTH_BITS_ARB, 24}); // optional, for depth buffer
         pixelAttribs.append({WGL_STENCIL_BITS_ARB, 8}); // optional, for stencil
         pixelAttribs.add(0); // terminator

         ::i32 format = 0;

         UINT numFormats = 0;

         if (!wglChoosePixelFormatARB(m_hdc, pixelAttribs.data(), NULL, 1, &format, &numFormats))
         {

            warning("wglChoosePixelFormatARB failed");

            throw ::exception(error_failed, "wglChoosePixelFormatARB failed");

         }

         PIXELFORMATDESCRIPTOR pfd{};

         if (!DescribePixelFormat(m_hdc, format, sizeof(pfd), &pfd))
         {

            warning("DescribePixelFormat failed");

            throw ::exception(error_failed, "DescribePixelFormat failed");
         }

         /// SetPixelFormat must be called only once per HDC
         if (!SetPixelFormat(m_hdc, format, &pfd))
         {

            warning("SetPixelFormat failed");

            throw ::exception(error_failed, "SetPixelFormat failed");
         }

         ::i32 contextAttribs[] = {
            WGL_CONTEXT_MAJOR_VERSION_ARB,    3, WGL_CONTEXT_MINOR_VERSION_ARB, 3, WGL_CONTEXT_PROFILE_MASK_ARB,
            WGL_CONTEXT_CORE_PROFILE_BIT_ARB, 0};

         _create_wgl_context(contextAttribs);

      }

      //select();
      //// wglMakeCurrent(dc, rc);
      ////
      ////*outRC = rc;
      ////*outDC = dc;*/
      //////::ReleaseDC(hwnd, dc);

      //bool bMakeCurrentOk = wglMakeCurrent(hdc, hglrc);

      //if (!bMakeCurrentOk)
      //{

      //   informationf("MS WGL - wglMakeCurrent failed");

      //   informationf("last-error code: %d\n", GetLastError());

      //   ReleaseDC(hwnd, hdc);

      //   throw ::exception(error_failed);
      //}

   }


   void wgl_context::create_dummy_wgl_context()
   {

      if (m_hwnd || m_hdc || m_hglrc || m_bDummy)
      {

         throw ::exception(error_wrong_state);
      }

      m_bDummy = true;

      m_bOwnWindow = true;

      m_hwnd = create_hidden_gl_window();

      m_hdc = GetDC(m_hwnd);

      PIXELFORMATDESCRIPTOR pixelformatdescriptor{};
      pixelformatdescriptor.nSize = sizeof(PIXELFORMATDESCRIPTOR);
      pixelformatdescriptor.nVersion = 1;
      pixelformatdescriptor.dwFlags = PFD_DRAW_TO_WINDOW | PFD_SUPPORT_OPENGL | PFD_DOUBLEBUFFER;
      pixelformatdescriptor.iPixelType = PFD_TYPE_RGBA;
      pixelformatdescriptor.cColorBits = 32;

      ::i32 iPixelFormat = ChoosePixelFormat(m_hdc, &pixelformatdescriptor);

      SetPixelFormat(m_hdc, iPixelFormat, &pixelformatdescriptor);

      m_hglrc = wglCreateContext(m_hdc);

   }


   void wgl_context::destroy()
   {

      m_bDummy = false;

      if (m_hglrc)
      {

         // Destroying the native context frees its objects. Drop queued names
         // so a subsequently reused HGLRC cannot receive stale deletions.
         discard_pending_context_handles(m_hglrc);
         ::wglDeleteContext(m_hglrc);

         m_hglrc = nullptr;
      }

      if (m_hdc)
      {

         ::ReleaseDC(m_hwnd, m_hdc);

         m_hdc = nullptr;
      }

      if (m_hwnd)
      {

         if (m_bOwnWindow)
         {

            ::DestroyWindow(m_hwnd);

            m_bOwnWindow = false;

         }

         m_hwnd = nullptr;
      }
   }


   void wgl_context::select()
   {

      // WGL permits a rendering context to be current on only one thread.
      // Hold this gate for the complete current-context interval so another
      // thread waits until unselect() has released the native context.
      m_criticalsectionContextCurrent.lock();

      try
      {

      synchronous_lock synchronouslock(
         this->synchronization(),
         DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);

      if (!m_hwnd || !m_hdc || !m_hglrc)
      {

         throw ::exception(error_wrong_state);
      }

      if (m_taskindex)
      {

         throw ::exception(error_wrong_state, "context already selected in this or other thread");
      }

      if (m_itask.is_set())
      {

         throw ::exception(error_wrong_state, "context already selected in this or other thread");
      }

      if (m_htask.is_set())
      {

         throw ::exception(error_wrong_state, "context already selected in this or other thread");
      }

      if (m_bContextSelected)
      {

         throw ::exception(error_wrong_state, "context already selected in this or other thread");
      }

      auto hglrcCurrent = ::wglGetCurrentContext();

      auto hdcCurrent = ::wglGetCurrentDC();

      if (hglrcCurrent != m_hglrc || hdcCurrent != m_hdc)
      {

         if (hglrcCurrent)
         {

            wglMakeCurrent(nullptr, nullptr);

         }

         bool bMakeCurrentOk = wglMakeCurrent(m_hdc, m_hglrc);

         if (!bMakeCurrentOk)
         {

            informationf("MS WGL - wglMakeCurrent failed");

            ::i32 iLastError = GetLastError();

            informationf("last-error code: %d\n", iLastError);

            throw ::exception(error_failed);
         }
      }

      delete_pending_context_handles(m_hglrc);

      m_taskindex = current_task_index();
      m_itask = current_itask();
      m_htask = current_htask();

      m_bContextSelected = true;

      }
      catch (...)
      {

         m_criticalsectionContextCurrent.unlock();
         throw;

      }
   }


   void wgl_context::unselect()
   {

      synchronous_lock synchronouslock(
         this->synchronization(),
         DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);

      if (!m_hwnd || !m_hdc || !m_hglrc)
      {

         throw ::exception(error_wrong_state);
      }

      if (!m_taskindex)
      {

         throw ::exception(error_wrong_state, "context not selected");
      }
      if (!m_itask)
      {

         throw ::exception(error_wrong_state, "context not selected");
      }
      if (!m_htask)
      {

         throw ::exception(error_wrong_state, "context not selected");
      }

      auto taskindexCurrent = ::current_task_index();
      auto itaskCurrent = ::current_itask();
      auto htaskCurrent = ::current_htask();
      if (m_taskindex != taskindexCurrent)
      {

         throw ::exception(error_wrong_state, "context already selected on other thread");
      }
      if (m_itask != itaskCurrent)
      {

         throw ::exception(error_wrong_state, "context already selected on other thread");
      }
      if (m_htask != htaskCurrent)
      {

         throw ::exception(error_wrong_state, "context already selected on other thread");
      }

      if (!m_bContextSelected)
      {

         throw ::exception(error_wrong_state, "context is not currently selected");
      }


      if (wglGetCurrentContext() != m_hglrc || wglGetCurrentDC() != m_hdc)
      {

         throw ::exception(error_wrong_state, "wrong state");
      }

      bool bReleaseOk = wglMakeCurrent(nullptr, nullptr);

      if (!bReleaseOk)
      {

         informationf("MS WGL - wglMakeCurrent failed");

         informationf("last-error code: %d\n", GetLastError());

         throw ::exception(error_failed);
      }
      m_bContextSelected = false;
      m_taskindex = 0;
      m_itask = nullptr;
      m_htask = nullptr;
      m_criticalsectionContextCurrent.unlock();
   }


      ATOM g_atomGlWindowClass = 0;


   static LRESULT CALLBACK hidden_gl_window_procedure(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
   {

      return DefWindowProcW(hwnd, msg, wParam, lParam);
   }


   LPCWSTR hidden_gl_window_class_name() { return L"hidden_gl_window_class"; }


   ATOM defer_register_hidden_gl_window_class()
   {

      if (g_atomGlWindowClass)
      {

         return g_atomGlWindowClass;
      }

      WNDCLASSW windowclass{};

      windowclass.style = CS_OWNDC; // IMPORTANT for OpenGL
      windowclass.lpfnWndProc = hidden_gl_window_procedure;
      windowclass.hInstance = (HINSTANCE) ::windows::hinstance_from_function(hidden_gl_window_procedure);
      windowclass.lpszClassName = hidden_gl_window_class_name();
      windowclass.cbWndExtra = 40;

      auto atom = RegisterClassW(&windowclass);

      g_atomGlWindowClass = atom;

      return atom;
   }


   //PFNWGLCREATECONTEXTATTRIBSARBPROC loaded_wglCreateContextAttribsARB = NULL;
   //PFNWGLCHOOSEPIXELFORMATARBPROC loaded_wglChoosePixelFormatARB = NULL;
   //// Load only required WGL extensions
   //void load_wgl_extensions()
   //{
   //   loaded_wglCreateContextAttribsARB =
   //      (PFNWGLCREATECONTEXTATTRIBSARBPROC)wglGetProcAddress("wglCreateContextAttribsARB");
   //   loaded_wglChoosePixelFormatARB = (PFNWGLCHOOSEPIXELFORMATARBPROC)wglGetProcAddress("wglChoosePixelFormatARB");
   //}


   void defer_load_wgl_extensions(::particle * pparticle)
   {

      if (wglCreateContextAttribsARB && wglChoosePixelFormatARB)
      {

         return;

      }

      //scoped_dummy_wgl_context wglcontextDummy(pparticle);

      ::cast < ::gpu_opengl::approach > pgpuapproach = pparticle->platform_application()->gpu_approach();

//      load_wgl_extensions();

      if (!gladLoadWGL(pgpuapproach->dummy_wgl_context()->m_hdc))
      {

         throw ::exception(error_failed, "Failed to load glad using WGL");
      }

      if (!gladLoadGL())
      {

         throw ::exception(error_failed, "Failed to load glad using OpenGL");

      }

   }


   HWND create_hidden_gl_window()
   {

      defer_register_hidden_gl_window_class();

      auto pszClassName = hidden_gl_window_class_name();

      auto pHINSTANCE = ::windows::hinstance_from_function(hidden_gl_window_procedure);

      HWND hwnd =
         CreateWindowExW(0, pszClassName, L"", WS_OVERLAPPED, 0, 0, 1, 1, nullptr, nullptr, (HINSTANCE)pHINSTANCE, nullptr);

      return hwnd;

   }


   //dummy_wgl_context::dummy_wgl_context()
   //{

   //   create_dummy_wgl_context();

   //}


   //dummy_wgl_context::~dummy_wgl_context()
   //{



   //}


   scoped_dummy_wgl_context::scoped_dummy_wgl_context(::particle * pparticle) :
      m_pparticle(pparticle),
      m_pgpuapproach(opengl_approach(pparticle)),
      m_synchronouslock(m_pgpuapproach->synchronization(), pparticle, SYNCHRONOUS_LOCK_SUFFIX)
   {

      auto pwglcontextDummy = m_pgpuapproach->dummy_wgl_context();

      pwglcontextDummy->select();

      try
      {

         defer_load_wgl_extensions(pparticle);

      }
      catch (...)
      {

         pwglcontextDummy->unselect();

         throw;

      }
         
   }


   scoped_dummy_wgl_context::~scoped_dummy_wgl_context()
   {

      m_pgpuapproach->dummy_wgl_context()->unselect();


   }


} // namespace gpu_opengl




