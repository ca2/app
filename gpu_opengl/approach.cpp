#include "platform.h"
#include "_gpu_opengl.h"
#include "approach.h"
#include "device.h"
#include "acme/filesystem/file/file.h"
#include "acme/filesystem/filesystem/file_context.h"
#include "acme/platform/application.h"
#include "acme/user/user/interaction.h"
#include "acme/windowing/window.h"
#if defined(LINUX) || defined(__BSD__)
#include "acme/windowing/display.h"
#include "acme/windowing/windowing.h"
#include "aura/platform/system.h"
#endif
#include "bred/gpu/context.h"
#if defined(WINDOWS_DESKTOP)
#include "wgl_context.h"
#endif
//
//#if defined(WINDOWS_DESKTOP)
//#include "windowing_win32/window.h"
//#include <glad/glad_wgl.h>
//#include <dwmapi.h>
//
//namespace gpu_opengl
//{
//
//   // void opengl_on_create_window(HWND hwnd, HINSTANCE hInstance, HGLRC* outRC, HDC* outDC)
//   void opengl_on_create_window(HWND hwnd, HINSTANCE hInstance);
//
//} // namespace gpu_opengl
//
//
//#endif


namespace gpu_opengl
{


   approach::approach()
   {

      m_bGpuLibraryInit = false;

#ifdef WINDOWS_DESKTOP

      m_atomClass = 0;

#endif

   }


   approach::~approach()
   {

#ifdef WINDOWS_DESKTOP

      synchronous_lock synchronouslock(this->synchronization(), DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);

      if (m_hglrcShare)
      {

         if (!::wglDeleteContext(m_hglrcShare))
         {

            auto lasterror = ::windows::last_error();

            warning(
               "wglDeleteContext failed for dedicated share root; last error: %d",
               (int)lasterror.m_uLastError);

         }

         m_hglrcShare = nullptr;

      }

#endif

   }


#ifdef WINDOWS_DESKTOP


   LRESULT CALLBACK Draw2OpenGLWndProc(HWND hwnd, UINT message, WPARAM wparam, LPARAM lparam)
   {

      return DefWindowProc(hwnd, message, wparam, lparam);

   }


#endif // WINDOWS_DESKTOP


   void approach::initialize(::particle * pparticle)
   {

      ::object::initialize(pparticle);

      defer_create_synchronization();

#if defined(LINUX) || defined(__BSD__)
      if (platform_application()->use_gpu_swap_chain())
      {
         // Native EGL window surfaces in this backend currently require X11.
         // Qt/Wayland presents the offscreen result through its image buffers.
         auto pdisplay = system()->acme_windowing()->acme_display();
         if (!pdisplay || (!pdisplay->native_wayland_display() && !pdisplay->_get_x11_display()))
         {
            warning("Native EGL window presentation requires a supported native display; using offscreen presentation");
            platform_application()->m_gpu.m_bUseSwapChainWindow2 = false;
         }
      }
#endif

      if (platform_application()->use_gpu_swap_chain())
      {

         platform_application()->m_gpu.m_eoutputDraw2d = ::gpu::e_output_gpu_buffer;
         platform_application()->m_gpu.m_eoutputEngine = ::gpu::e_output_gpu_buffer;

      }
      else
      {

         platform_application()->m_gpu.m_eoutputDraw2d = ::gpu::e_output_aaa_cpu_buffer;
         platform_application()->m_gpu.m_eoutputEngine = ::gpu::e_output_aaa_cpu_buffer;

      }

#ifdef WINDOWS_DESKTOP

      if (!m_atomClass)
      {

         WNDCLASSW wndclass = {};

         wndclass.style = CS_OWNDC;
         wndclass.lpfnWndProc = &Draw2OpenGLWndProc;
         wndclass.hInstance = ::GetModuleHandleW(L"gpu_opengl.dll");
         wndclass.lpszClassName = L"draw2d_opengl_offscreen_buffer_window";

         m_atomClass = RegisterClassW(&wndclass);

         if (!m_atomClass)
         {

            throw ::exception(error_failed);

         }

      }

#endif

   }




   void approach::defer_init_gpu_library()
   {

      if (m_bGpuLibraryInit)
      {

         return;

      }

//#if !defined(LINUX) && !defined(__APPLE__) && !defined(__BSD__)
#if !defined(__APPLE__)
      
      gladLoadGL();
      
#endif

      informationf("GL Version: %s\n", glGetString(GL_VERSION));

      m_bGpuLibraryInit = true;

//#endif

//      if (!m_bGlewInit)
//      {
//         
//#if !defined(__APPLE__) && !defined(__ANDROID__)
//
//         glewExperimental = GL_TRUE;
//
//         GLenum err = glewInit();
//
//         if (err != GLEW_OK)
//         {
//
//            const_char_pointer pszErrorString = (const_char_pointer )glewGetErrorString(err);
//
//            //throw ::exception(error_resource);
//            // Problem: glewInit failed, something is seriously wrong.
//            informationf("glewInit failed: %s (%d)\n", pszErrorString, err);
//
//            throw ::exception(error_failed);
//
//         }
//         
//#endif
//
//         m_bGlewInit = true;

//      }

      //return ::success;

   }


#define FOURCC_DXT1 0x31545844 // Equivalent to "DXT1" in ASCII
#define FOURCC_DXT3 0x33545844 // Equivalent to "DXT3" in ASCII
#define FOURCC_DXT5 0x35545844 // Equivalent to "DXT5" in ASCII

   ::i32 approach::fread(void* data, ::i32 c, ::i32 s, ::file::file* pfile)
   {

      return (::i32) (pfile->read(data,s * c) / c);

   }

#if defined(WINDOWS_DESKTOP)

   ::gpu_opengl::wgl_context * approach::dummy_wgl_context()
   {

      synchronous_lock synchronouslock(this->synchronization(), DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);

      if (!m_pwglcontextDummy)
      {

         construct_newø(m_pwglcontextDummy);

         m_pwglcontextDummy->create_dummy_wgl_context();

         //m_pwglcontextDummy->select();

         //defer_load_wgl_extensions(this);

         //m_pwglcontextDummy->unselect();

      }

      return m_pwglcontextDummy;

   }


#endif
   
   //void approach::gpu_on_before_create_window(::acme::windowing::window* pwindow)
   //{

   //   //::cast < ::gpu_opengl::approach > papproach = m_papplication->get_gpu_approach();

   //   //papproach->_on_before_create_window(pwindow);
   //   //      defer_load_wgl_extensions();

   //}


} // namespace gpu_opengl



