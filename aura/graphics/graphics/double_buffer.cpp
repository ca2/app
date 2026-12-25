#include "platform.h"
#include "buffer_item.h"
#include "double_buffer.h"
#include "acme/parallelization/mutex.h"
#include "acme/parallelization/synchronous_lock.h"
#include "acme/platform/application.h"
#include "acme/prototype/geometry2d/_text_stream.h"
#include "aura/graphics/image/image.h"
#include "aura/graphics/image/image_pixmap_lease.h"
#include "aura/windowing/window.h"
#include "aura/windowing/window_buffer.h"


namespace graphics
{


   double_buffer_graphics::double_buffer_graphics()
   {

      m_iCurrentBuffer = 0;
      //m_bSingleBufferMode = true;
      //m_bSingleBufferMode = false;

   }


   double_buffer_graphics::~double_buffer_graphics()
   {

   }


   void double_buffer_graphics::initialize_graphics_graphics(::windowing::window * pwindow)
   {

      //auto estatus = 

      graphics::initialize_graphics_graphics(pwindow);

      //if (!estatus)
      //{

      //   return estatus;

      //}
      m_bufferitema.set_size(2);

      construct_newø(m_bufferitema[0]);
      constructø(m_bufferitema[0]->m_pimageBufferItem);
      m_bufferitema[0]->m_pmutex = create_newø<::parallelization::mutex>();
      m_bufferitema[0]->m_pimageBufferItem->id() = 0;

      construct_newø(m_bufferitema[1]);
      constructø(m_bufferitema[1]->m_pimageBufferItem);
      m_bufferitema[1]->m_pmutex = create_newø<::parallelization::mutex>();
      m_bufferitema[1]->m_pimageBufferItem->id() = 1;

      //return estatus;

   }


   bool double_buffer_graphics::is_single_buffer_mode() const
   {

      return true;

   }


   //::particle * double_buffer_graphics::get_draw_lock()
   //{

   //   return get_buffer_item()->m_pmutex;

   //}


   void double_buffer_graphics::_on_configure_window(buffer_item * pbufferitem)
   {


   }


   bool double_buffer_graphics::_on_begin(buffer_item * pbufferitem)
   {

      return ::graphics::graphics::_on_begin(pbufferitem);
      //auto pbufferitem = get_buffer_item();

      //buffer_size_and_position(pbufferitem);

      //if (pbufferitem->m_size.is_empty())
      //{

      //   if (egraphics & e_graphics_layout)
      //   {

      //      pbufferitem->m_size = { 512, 256 };

      //   }
      //   else
      //   {

      //      information() << "window size is zero in begin draw!!";

      //      return nullptr;

      //   }

      //}

      //if (!m_bDibIsHostingBuffer)
      //{

      //   auto & pimageBufferItem = pbufferitem->m_pimageBufferItem;

      //   auto sizeImage = pimageBufferItem->is_ok() ? pimageBufferItem->get_size() : ::i32_size(0, 0);

      //   auto sizeReserved = ::i32_size(1920, 1080);

      //   if (pbufferitem->m_sizeBufferItem.cx > sizeImage.cx)
      //   {

      //      sizeImage.cx = pbufferitem->m_sizeBufferItem.cx;

      //   }

      //   if (pbufferitem->m_sizeBufferItem.cy > sizeImage.cy)
      //   {

      //      sizeImage.cy = pbufferitem->m_sizeBufferItem.cy;

      //   }

      //   if (sizeReserved.cx > sizeImage.cx)
      //   {

      //      sizeImage.cx = sizeReserved.cx;

      //   }

      //   if (sizeReserved.cy > sizeImage.cy)
      //   {

      //      sizeImage.cy = sizeReserved.cy;

      //   }

      //   debug() << "double_buffer_graphics::_on_begin_draw Going to create image : " << sizeImage;

      //   //pimageBufferItem->create_as_descriptor(sizeImage);

      //   if (pimageBufferItem.nok())
      //   {

      //      information() << "double_buffer_graphics::_on_begin_draw Image Nok : " << sizeImage;

      //      return false;

      //   }

      //   debug() << "double_buffer_graphics::_on_begin_draw Deferred image Creation/Update : " << sizeImage;

      //   auto pgraphicsBufferItem = pimageBufferItem->acquire_graphics();
      //   
      //   if (pgraphicsBufferItem)
      //   {

      //      //pbufferitem->m_pgraphics = pdraw2dgraphics;
      //      
      //      pgraphicsBufferItem->resize(pbufferitem->m_sizeBufferItem);

      //   }
      //   
      //}

      //return pbufferitem;

      //return true;

   }


   buffer_item * double_buffer_graphics::get_buffer_item()
   {

      auto iBuffer = get_buffer_index();

      if (iBuffer < 0 || iBuffer >= m_bufferitema.size())
      {

         return nullptr;

      }

      return m_bufferitema[iBuffer];

   }


   //::image::image_pointer & double_buffer_graphics::get_buffer_image()
   //{

   //   return get_buffer_item()->m_pimage;

   //}


   //::particle * double_buffer_graphics::get_buffer_sync()
   //{

   //   return get_buffer_item()->m_pparticleSynchronization;

   //}


   buffer_item * double_buffer_graphics::get_screen_item()
   {

      auto iScreen = get_screen_index();

      if (iScreen < 0 || iScreen >= m_bufferitema.size())
      {

         return nullptr;

      }

      return m_bufferitema[iScreen];

   }


   //::image::image_pointer & double_buffer_graphics::get_screen_image()
   //{

   //   return get_screen_item()->m_pimage;

   //}


   //::particle * double_buffer_graphics::get_screen_sync()
   //{

   //   return get_screen_item()->m_pmutex;

   //}


   ::collection::index double_buffer_graphics::get_buffer_index() const
   {

      if (is_single_buffer_mode())
      {

         return 0;

      }
      else if (m_iCurrentBuffer == 0)
      {

         return 0;

      }
      else
      {

         return 1;

      }

   }


   ::collection::index double_buffer_graphics::get_screen_index() const
   {

      if (is_single_buffer_mode())
      {

         return 0;

      }
      else if (m_iCurrentBuffer == 0)
      {

         return 1;

      }
      else
      {

         return 0;

      }

   }



   bool double_buffer_graphics::buffer_lock_round_swap_key_buffers()
   {

      if (m_pwindowbuffer)
      {

         m_pwindowbuffer->buffer_lock_round_swap_key_buffers();

      }

      if (is_single_buffer_mode())
      {

         _synchronous_lock sl(this->synchronization(), DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);

         auto pbufferitem = get_buffer_item();

         if (pbufferitem)
         {

            if (pbufferitem->m_pimageBufferItem)
            {

               pbufferitem->m_pointBufferItemWindow = pbufferitem->m_pointBufferItem;

               pbufferitem->m_sizeBufferItemWindow = pbufferitem->m_sizeBufferItem;

            }

         }

         m_iCurrentBuffer = 0;

         return true;

      }

      _synchronous_lock sl(this->synchronization(), DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);

      ::pointer<buffer_item> pitemBuffer = get_buffer_item();
      ::pointer<buffer_item> pitemScreen = get_screen_item();

      if (!pitemBuffer || !pitemScreen || !pitemBuffer->m_pmutex || !pitemScreen->m_pmutex)
      {

         return false;

      }

      auto pmutexBuffer = pitemBuffer->m_pmutex;
      auto pmutexScreen = pitemScreen->m_pmutex;

      _synchronous_lock slBuffer(pmutexBuffer, DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);

      _synchronous_lock slScreen(pmutexScreen, DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);

      if (m_iCurrentBuffer == 0)
      {

         m_iCurrentBuffer = 1;

         //informationf("buffer_lock_round_swap_key_buffers (1)\n");

      }
      else
      {

         m_iCurrentBuffer = 0;

         //informationf("buffer_lock_round_swap_key_buffers (0)\n");

      }

      if(!is_single_buffer_mode())
      {

         auto pscreenitem = get_screen_item();

         auto pimageNewScreen = pscreenitem->m_pimageBufferItem;

         auto pimageNewBuffer = get_buffer_item()->m_pimageBufferItem;

         if (pimageNewBuffer->size() == pimageNewScreen->size())
         {

            auto ppixmapImageNewBuffer = pimageNewBuffer->map();

            auto ppixmapImageNewScreen = pimageNewScreen->map();

            ppixmapImageNewBuffer->copy(ppixmapImageNewScreen);

         }

         pscreenitem->m_pointBufferItemWindow = pscreenitem->m_pointBufferItem;

         pscreenitem->m_sizeBufferItemWindow = pscreenitem->m_sizeBufferItem;

      }

      //      m_pimpl->m_puserinteraction->payload("bQueuedPostRedraw") = false;

            //if (get_buffer_image()->is_ok())
            //{

            //   get_buffer_image()->fill(0);

            //}

      //      ::i32 debug = 1;
      //
      //      if (debug)
      //      {
      //
      //         auto pimageScreen = get_screen_image();
      //
      //         if(::is_null(pimageScreen))
      //         {
      //
      //            return false;
      //
      //         }
      //
      //         pimageScreen->map();
      //
      //         auto pdata = pimageScreen->get_data();
      //
      //         ::u8 * p = (::u8 *)pdata;
      //
      //         ::u8 r = p[0];
      //
      //         ::u8 g = p[1];
      //
      //         ::u8 b = p[2];
      //
      //         ::u8 a = p[3];
      //
      //         //informationf("argb " +as_string(r) + "," + as_string(g) + "," +as_string(b) + "," + as_string(a));
      //
      //      }

      return true;

   }


   void double_buffer_graphics::update_screen()
   {

      _synchronous_lock synchronouslock(this->synchronization(), DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);

      ::pointer<buffer_item> pitemScreen = get_screen_item();

      if (!pitemScreen || !pitemScreen->m_pmutex)
      {

         return;

      }

      auto pmutexScreen = pitemScreen->m_pmutex;

      _synchronous_lock synchronouslockScreen(pmutexScreen, DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);

      synchronouslock.unlock();

      if (!pitemScreen->m_pimageBufferItem.ok())
      {

         if (!platform_application()->use_gpu_swap_chain())
         {

            warning() << "pitemScreen->m_pimage2 not ok!";

         }

         _on_configure_window(pitemScreen);

         return;

      }

      // A GPU swap chain presents the completed frame itself. Calling the
      // native CPU-image path here can force a full GPU readback only to have
      // its buffer rejected by the external presentation owner. Bitmap-source
      // publication remains in the completed-buffer swap path.
      if (!platform_application()->use_gpu_swap_chain())
         on_update_screen(pitemScreen);

      m_pwindow->record_output_frame();

   }


   void double_buffer_graphics::destroy_buffer()
   {

      graphics::graphics::destroy_buffer();
      //m_bufferitema[0].defer_destroy();
      //m_bufferitema[1].defer_destroy();

   }


} // namespace graphics



