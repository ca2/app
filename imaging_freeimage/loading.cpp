#include "platform.h"
#include "image_context.h"
#include "acme/parallelization/critical_section.h"
////#include "acme/exception/exception.h"
#include "aura/platform/context.h"
#include "acme/filesystem/filesystem/file_system.h"
#include "acme/filesystem/filesystem/file_context.h"
#include "acme/graphics/image/frame_array.h"
#include "aura/graphics/image/image.h"
#include "aura/graphics/image/load_image.h"


#if defined(USE_PORT_FREEIMAGE)
//#error "Using port freeimage"
#include <port_freeimage/FreeImage.h>
#else
//#error "Shoudl Use system Freeimage"
#include <FreeImage.h>
#endif

#include <mutex>


CLASS_DECL_APEX void set_bypass_cache_if_empty(::payload& payloadFile);


namespace imaging_freeimage
{


   static ::critical_section g_freeimageMutex;


   bool pixmap_from_freeimage(::pixmap * ppixmap, FIBITMAP* pfibitmap)
   {
      if (pfibitmap == nullptr)
      {
         return false;
      }

      FIBITMAP* image32 = FreeImage_ConvertTo32Bits(pfibitmap);

      if (image32 == nullptr)
      {
         return false;
      }

      ::i32 w = FreeImage_GetWidth(image32);

      ::i32 h = FreeImage_GetHeight(image32);

      ppixmap->create_as_descriptor({w, h});

      ////if (!pimage->create_as_descriptor({ w, h}))
      //{

      //   return false;

      //}

      void* pdata = FreeImage_GetBits(image32);

      ::i32 iSrcScan = FreeImage_GetPitch(image32);

      ::i32 iLineSize = w * sizeof(color32_t);

      auto ppixmapPixmap = ppixmap->map();

#if defined(__ANDROID__) && defined(ARM)

      for (::collection::index y = 0; y < pimage->height(); y++)
      {

         ::u8 * pbDst = ((::u8 *)pimage->get_data()) + ((pimage->height() - y - 1) * pimage->scan_size());

         ::u8 * pbSrc = (::u8 *)pdata + (y * iSrcScan);

         for (::collection::index x = 0; x < pimage->width(); x++)
         {

            pbDst[0] = pbSrc[2];

            pbDst[1] = pbSrc[1];

            pbDst[2] = pbSrc[0];

            pbDst[3] = pbSrc[3];

            pbDst += 4;

            pbSrc += 4;

         }

      }

#elif defined(APPLEOS)

      ::u8 * pbDst = (::u8 *)ppixmapPixmap->data();

      ::u8 * pbSrc = (::u8 *)pdata;

      ::collection::count c = (count)mapPixmap.area();

      while (c-- > 0)
      {

         pbDst[0] = pbSrc[2];

         pbDst[1] = pbSrc[1];

         pbDst[2] = pbSrc[0];

         pbDst[3] = pbSrc[3];

         pbDst += 4;

         pbSrc += 4;

      }


#else

      //auto h =  ppixmapPixmap->height();

      auto pdataPixmap = ppixmapPixmap->data();

      auto iScanPixmap = ppixmapPixmap->m_iScan;

      for (::i32 i = 0; i < ppixmapPixmap->height(); i++)
      {
         ::memory_copy(
            &((::u8 *)pdataPixmap)[iScanPixmap * (h - i - 1)],
            &((::u8 *)pdata)[iSrcScan * i],
            iLineSize);
      }

#endif

      ppixmapPixmap->mult_alpha_fast();

      FreeImage_Unload(image32);

      return true;
   }


   namespace draw2d
   {
      void free_FreeImage(FIBITMAP* pfibitmap)
      {
#ifdef UNIVERSAL_WINDOWS

         throw ::exception(todo);

#else
         FreeImage_Unload(pfibitmap);
#endif
      }
   }


   /*FIBITMAP * imaging::LoadImageFile(CArchive & ar)
   {
   ASSERT(!ar.IsStoring());

   return LoadImageFile(ar.GetFile());

   }
   */
   /*HBITMAP imaging::LoadBitmap(
   const ::scoped_string & scopedstrType,

   const ::scoped_string & scopedstrId)

   {
   throw ::interface_only();

   ::memory_file file(this);

   ::aura::Resource resource;

   if(!resource.ReadResource(*file.get_memory(), (::u32) MAKEINTRESOURCE(scopedstrId), pszType))

   return false;

   file.seek_to_begin();

   file_pointer  pfile = &file;

   FreeImageIO io;
   io.read_proc   = ___Ex1File__ReadProc;
   io.seek_proc   = ___Ex1File__SeekProc;
   io.tell_proc   = ___Ex1File__TellProc;
   io.write_proc  = ___Ex1File__WriteProc;

   FREE_IMAGE_FORMAT format;
   format = FreeImage_GetFileTypeFromHandle(&io, pfile ,16);
   FIBITMAP *pfi = nullptr;
   if(true)
   {
   pfi = FreeImage_LoadFromHandle(format, &io, pfile);
   }

   if(pfi == nullptr)
   return nullptr;

   BITMAPINFO * pbi = FreeImage_GetInfo(pfi);
   void * pData = FreeImage_GetBits(pfi);


   HDC hdcSource = CreateDC(
   "DISPLAY",
   nullptr,
   nullptr,
   nullptr);

   HBITMAP hBitmapSource = ::CreateCompatibleBitmap(
   hdcSource,
   pbi->bmiHeader.biWidth,
   pbi->bmiHeader.biHeight);

   if(pbi->bmiHeader.biHeight != SetDIBits(
   hdcSource,
   hBitmapSource,
   0,
   pbi->bmiHeader.biHeight,
   pData,
   pbi,
   DIB_RGB_COLORS))
   {
   FreeImage_Unload(pfi);
   DeleteDC(hdcSource);
   delete_object(hBitmapSource);
   return nullptr;
   }

   FreeImage_Unload(pfi);
   DeleteDC(hdcSource);

   return hBitmapSource;
   */
   //}
   //*/


   //#endif // WINDOWS_DESKTOP

const_char_pointer getFreeImageFormatName(FREE_IMAGE_FORMAT format) {
    switch (format) {
        case FIF_UNKNOWN: return "Unknown Format";
        case FIF_BMP:     return "BMP";
        case FIF_ICO:     return "ICO";
        case FIF_JPEG:    return "JPEG";
        case FIF_JNG:     return "JNG";
        case FIF_PNG:     return "PNG";
        case FIF_PPM:     return "PPM";
        case FIF_TIFF:    return "TIFF";
        case FIF_WBMP:    return "WBMP";
        case FIF_PSD:     return "PSD";
        case FIF_CUT:     return "CUT";
        case FIF_XPM:     return "XPM";
        case FIF_DDS:     return "DDS";
        case FIF_GIF:     return "GIF";
#if defined(USE_PORT_FREEIMAGE)
        case FIF_FAXG3:   return "FAXG3";
#endif
        case FIF_SGI:     return "SGI";
        case FIF_EXR:     return "EXR";
        case FIF_TARGA:     return "TARGA";
        case FIF_J2K:     return "J2K";
        case FIF_PFM:     return "PFM";
        case FIF_HDR:     return "HDR";
        default:          return "Unknown Format";
    }
}

// Function to print FreeImage messages
void FreeImageErrorHandler(FREE_IMAGE_FORMAT fif, const_char_pointer message) {
    printf("FreeImage Error [format %d]: %s\n", fif, message);
}



   void image_context::_load_image(::image::load_image* ploadimage, const ::payload& varFileParam)
   {

      if (::is_null(ploadimage))
      {

         throw ::exception(error_null_pointer);

      }

      memory memory;

      ::payload payloadFile;

      payloadFile = varFileParam;

      {
         auto tmp = payloadFile.as_file_path();

         if (tmp.case_insensitive_ends(".gif"))
         {

            informationf("GIF!!");

         }
      }

      set_bypass_cache_if_empty(payloadFile);

      // Network/cache reads must not block all other image decoders.
      std::unique_lock<::critical_section> freeimageLock(g_freeimageMutex, std::defer_lock);

      //::file::path path = payloadFile.as_file_path();

      //::file::path pathProcess = m_papplication->defer_process_matter_path(path);

      FIBITMAP* pfibitmap = nullptr;

      FIMEMORY* pmem = nullptr;

      for(::i32 i = 0; i < 2; i++)
      {

         if (freeimageLock.owns_lock())
            freeimageLock.unlock();

         if(i == 1)
         {
            if (get_bypass_cache(payloadFile))
            {
               return;
            }
            else
            {
               set_bypass_cache(payloadFile);

            }
         }

         try
         {

            file()->as_memory(payloadFile, memory);

         }
         catch (...)
         {
            continue;
         }

         auto p1 = memory.data();

         auto s1 = memory.size();

         const_char_pointer psz = (const_char_pointer )memory.data();

         if (::is_null(psz))
         {
            continue;
         }

         if (memory.is_empty())
         {
            continue;
         }

         auto pszData = memory.data();

         auto size = memory.size();

         const ::u8 pngSignature[] = {137, 80, 78, 71, 13, 10, 26, 10};

         bool bPng = false;

         const auto iPngSignatureSize = sizeof(pngSignature);

         if(size >= iPngSignatureSize)
         {

            bPng = ::memory_order(
               pszData,
               pngSignature,
               iPngSignatureSize) == 0;

         }

         informationf("bPng: %s", (bPng ? "true" : "false"));

         bool bJpegBegins = false;

         bool bJpegEnds = false;

         bool bJpeg = false;

         if(!bPng)
         {

            const ::u8 jpegBeginSignature[] = {0xff, 0xd8};

            const ::u8 jpegEndSignature[] = {0xff, 0xd9};

            bJpegBegins = memory.begins(::block(jpegBeginSignature, sizeof(jpegBeginSignature)));

            informationf("bJpegBegins: %s", (bJpegBegins ? "true" : "false"));

            bJpegEnds = memory.ends(::block(jpegEndSignature, sizeof(jpegEndSignature)));

            informationf("bJpegEnds: %s", (bJpegEnds ? "true" : "false"));

            bJpeg = bJpegBegins && bJpegEnds;

            informationf("bJpeg: %s", (bJpeg ? "true" : "false"));

         }

         bool bGif87a = false;

         bool bGif89a = false;

         bool bGif = false;

         if(!bPng && !bJpeg)
         {

            bGif87a = memory.begins("GIF87a");

            informationf("bGif87a: %s", (bGif87a ? "true" : "false"));

            bGif89a = memory.begins("GIF89a");

            informationf("bGif89a: %s", (bGif89a ? "true" : "false"));

            bGif = bGif87a || bGif89a;

            informationf("bGif: %s", (bGif ? "true" : "false"));

         }

         bool bJfif = false;

         if(!bPng && !bJpeg && !bGif)
         {

            bJfif = memory.begins("JFIF");

            informationf("bJfif: %s", (bJfif ? "true" : "false"));

         }

         bool bExif = false;

         if(!bPng && !bJpeg && !bGif && !bJfif)
         {

            bExif = memory.begins("Exif");

            informationf("bExif: %s", (bExif ? "true" : "false"));

         }

         bool bBinary = *pszData == '\0';

         if (!bPng
             && !bBinary
             && !bJpeg
             && !bJfif
             && !bExif
             && !bGif
         )
         {
            //estatus =

            image()->load_svg(ploadimage, memory);

            if (ploadimage->is_ok())
            {

               return;

            }

         }
         else if (bGif)
         {

            freeimageLock.lock();

            //file_system()->put_contents("/home/camilo/a.gif", memory);

            const char * pszStage = "decode";
            try
            {

               _load_multi_frame_image(ploadimage, memory);

               if (ploadimage->has_failed_status())
               {

                  throw ::exception(error_failed, "GIF decoding did not produce valid frames");

               }

               pszStage = "attach frames";
               // This override bypasses image_context::_task_load_image.
               freeimageLock.unlock();
               ploadimage->on_image_loaded(::success);

            }
            catch (const ::exception & exception)
            {

               errorf("[image.gif] failed path=%s stage=%s reason=%s details=%s stack_trace=%s",
                  payloadFile.as_file_path().c_str(), pszStage,
                  exception.get_message().c_str(), exception.m_strDetails.c_str(),
                  exception.m_strCallStackTrace.c_str());
               throw;

            }
            catch (...)
            {

               errorf("[image.gif] failed path=%s stage=%s reason=unknown exception",
                  payloadFile.as_file_path().c_str(), pszStage);
               throw;

            }

            //if (!)
            /*        {

                       pimage->set_nok();

                       return pimage->m_estatus;

                    }*/

            //ploadimage->m_ppixmap->on_load_image();

            //ploadimage->m_ppixmap->set_ok_flag();

            //ploadimage->m_ppixmap->m_estatus = ::success;

            return;

            // return pimage->m_estatus;
         }

         freeimageLock.lock();

         pmem = FreeImage_OpenMemory(memory.data(), (::u32)memory.size());

         if (pmem == nullptr)
         {
            continue;
         }

         try
         {
				 
				     FreeImage_SetOutputMessage(FreeImageErrorHandler);


	            FREE_IMAGE_FORMAT format = FIF_UNKNOWN;

            if (bPng)
            {

               format = FIF_PNG;

            }
            else if (bJpeg)
            {

               format = FIF_JPEG;

            }
            else
            {

               format = FreeImage_GetFileTypeFromMemory(pmem);

            }

            auto pszImageFormat = getFreeImageFormatName(format);

            information() << "FreeImage_GetFileTypeFromMemory returned: " << (::i32) format << " = "<< pszImageFormat;

            if (format == FIF_UNKNOWN)
            {

               FreeImage_CloseMemory(pmem);

               pmem = nullptr;

               continue;

            }

            pfibitmap = FreeImage_LoadFromMemory(format, pmem);

            if(pfibitmap)
            {

					information() << "FreeImage Bitmap is set";

		               break;
            }
            else
            {

					information() << "FreeImage Bitmap is not set";

					}

         }
         catch (...)
         {
         }

         if (pfibitmap == nullptr && pmem != nullptr)
         {

            FreeImage_CloseMemory(pmem);

            pmem = nullptr;

         }
      }

      if (pfibitmap == nullptr)
      {
				  
			  information() << "FreeImage Bitmap is not set (2)";

	         if (pmem != nullptr)
         {

            FreeImage_CloseMemory(pmem);

            pmem = nullptr;

         }

            //ploadimage->m_ppixmap->m_estatus = error_failed;

            //ploadimage->m_ppixmap->set_nok();

         return;
      }

      ::i32 iExifOrientation = -1;

      bool bOrientation = false;

      FITAG* tag = nullptr;

      FIMETADATA* mdhandle = FreeImage_FindFirstMetadata(FIMD_EXIF_MAIN, pfibitmap, &tag);

      if (mdhandle)
      {
			  
			  information() << "FreeImage Could get Exif information";

	         do
         {
            if (!ansi_icmp(FreeImage_GetTagKey(tag), "orientation"))
            {

					information() << "FreeImage Could get Exif Orientation";

	               bOrientation = true;

               auto type = FreeImage_GetTagType(tag);

               if (type == FIDT_SHORT)
               {
                  auto value = FreeImage_GetTagValue(tag);

                  iExifOrientation = *((::u16 *)value);

                  ploadimage->get_pixmap()->set_exif_orientation(iExifOrientation);
               }
            }

            if (bOrientation)
            {
               break;
            }
         }

         while (FreeImage_FindNextMetadata(mdhandle, &tag));

         FreeImage_FindCloseMetadata(mdhandle);
      }

      if (!pixmap_from_freeimage(ploadimage->get_pixmap(), pfibitmap))
      {
			  
			  information() << "image_from_freeimage failed";

	         FreeImage_Unload(pfibitmap);

         FreeImage_CloseMemory(pmem);

         throw ::exception(error_failed);
      }

      information() << "image_from_freeimage Success";

      FreeImage_Unload(pfibitmap);

      FreeImage_CloseMemory(pmem);


      //   if (iExifOrientation >= 0)
      //   {
      //
      //      ::image::image_pointer pimage2;
      //
      //      //::f64 dPiQuarter = ::atan(1.0);
      //
      //      //::f64 dPi = dPiQuarter * 4.0;
      //
      //      // http://sylvana.net/jpegcrop/exif_orientation.html
      //      //1) transform = "";;
      //      //2) transform = "-flip horizontal";;
      //      //3) transform = "-rotate 180";;
      //      //4) transform = "-flip vertical";;
      //      //5) transform = "-transpose";;
      //      //6) transform = "-rotate 90";;
      //      //7) transform = "-transverse";;
      //      //8) transform = "-rotate 270";;
      //      //*) transform = "";;
      //      switch (iExifOrientation)
      //      {
      //      case 2:
      //         pimage2->flip_horizontal(pimage);
      //         pimage->from(pimage2);
      //         break;
      //      case 3:
      //         pimage2->rotate(pimage, 180.0);
      //         pimage->from(pimage2);
      //         break;
      //      case 4:
      //         pimage2->flip_vertical(pimage);
      //         pimage->from(pimage2);
      //         break;
      //      case 5:
      //         pimage2->flip_horizontal(pimage);
      //         pimage->rotate(pimage2, -270.0);
      //         break;
      //      case 6:
      //         pimage2->rotate(pimage, -90.0);
      //         pimage->from(pimage2);
      //         break;
      //      case 7:
      //         pimage2->flip_horizontal(pimage);
      //         pimage->rotate(pimage2, -90.0);
      //         break;
      //      case 8:
      //         pimage2->rotate(pimage, -270.0);
      //         pimage->from(pimage2);
      //         break;
      //      case 1:
      //      default:
      //         break;
      //
      //      }
      //
      //   }

      // Loaded callbacks can take application/UI locks; decoding is complete.
      freeimageLock.unlock();
      ploadimage->on_image_loaded(::success);

      // ploadimage->m_ppixmap->on_load_image();
      //
      // ploadimage->m_ppixmap->set_ok_flag();
      //
      // ploadimage->m_ppixmap->m_estatus = ::success;
      //
      // if (loadoptions.functionLoaded)
      // {
      //
      //    auto pimageframearray = create_newø<::image::image_frame_array>();
      //
      //    pimageframearray->create_from_pixmap(ploadimage->m_ppixmap);
      //
      //    loadoptions.functionLoaded(pimageframearray);
      //
      // }

      //      return pimage->m_estatus;
   }
} // namespace imaging_freeimage


//bool os_init_imaging()
//{

//   FreeImage_Initialise(false);

//   return true;
//}


//void os_term_imaging()
//{

//   FreeImage_DeInitialise();


//}
