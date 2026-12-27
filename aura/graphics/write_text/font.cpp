#include "platform.h"
#include "font.h"
#include "fonts.h"
#include "internal_font.h"
#include "acme/exception/bad_unit_exception.h"
#include "acme/exception/interface_only.h"
#include "acme/platform/application.h"
#include "acme/platform/node.h"
#include "aura/graphics/draw2d/graphics.h"
#include "aura/graphics/draw2d/graphics_pointer.h"
#include "aura/graphics/draw2d/draw2d.h"


namespace write_text
{


   ::parallelization::mutex *font::s_pmutexFontTextMap = nullptr;


            font::text::text()
            {
            }

   void font::text::item::set_size(const ::f64_size &size)
   {

      m_size = size;

      m_bHasSize = true;
   }

   void font::text::item::set_text(const ::scoped_string &scopedstr)
   {

      m_wstr = scopedstr;

   }


   ::wstring font::text::item::get_text() const
   {

      return m_wstr;

   }

   bool font::text::item::has_size() const { return m_bHasSize; }

   ::f64_size font::text::item::get_size() const { return m_size; }

   ::write_text::font::text::item * font::text::get_item(enum_size esize)
   {

      return &m_itema[esize];

   }

   font::font() :
      m_fontsize(12_pt)
   {

      m_bUpdated = false;
      // m_bTextMetricCalculated = false;
      m_bCacheLayout = true;
      m_dFontWidth = 1.0;
      m_fontweight = e_font_weight_normal;
      m_bItalic = false;
      m_bUnderline = false;
      m_bStrikeout = false;
      //m_erendering = e_rendering_undefined;
      m_echaracterset = e_character_set_none;

   }


   font::font(const font & font)
   {

      operator = (font);

   }


   font::~font()
   {

   }


//   void font::dump(dump_context & dumpcontext) const
//   {
//
//      __UNREFERENCED_PARAMETER(dumpcontext);
//
//      throw ::interface_only();
//
//   }


   void font::create_text_metrics(::draw2d::graphics * pdraw2dgraphics)
   {


   }


   


   bool font::create_font(
      const font_family_pointer & pfontfamily, 
      const font_size & fontsize, 
      const font_weight & fontweight,
      bool bItalic, 
      bool bUnderline, 
      bool bStrikeOut, 
      ::f64 dWidth)
   {

      m_pfontfamily = pfontfamily;
      m_fontsize = fontsize;
      m_fontweight = fontweight;
      m_dFontWidth = 1.0;
      m_bItalic = bItalic;
      m_bUnderline = bUnderline;
      m_bStrikeout = bStrikeOut;

      set_modified();

      return true;

   }


//   bool font::create_point_font(const ::scoped_string & scopedstrFacename, ::f64 dSize, ::i32 iWeight, bool bItalic, bool bUnderline, bool bStrikeOut, ::f64 dWidth)
//   {
//
//      m_strFontFamilyName = pszFacename;
//
//      if (m_dFontSize == 0.0)
//      {
//
//         dSize = 12.0;
//
//      }
//
//      if (dSize != 0.0)
//      {
//#ifdef MACOS
//         m_dFontSize = dSize * 1.2;
//#elif defined(__ANDROID__)
//         m_dFontSize = dSize * 1.6;
//#else
//         m_dFontSize = dSize;
//#endif
//      }
//      m_dFontWidth = 1.0;
//      m_eunitFontSize = ::draw2d::e_unit_point;
//      m_iFontWeight = iWeight;
//      m_bItalic = bItalic;
//      m_bUnderline = bUnderline;
//      m_bStrikeout = bStrikeOut;
//      set_modified();
//
//      return true;
//
//   }


   font & font::operator = (const font & font)
   {

      if (this != &font)
      {

         m_pfontfamily = font.m_pfontfamily->clone();
         m_pathFontFile = font.m_pathFontFile;
         m_fontsize = font.m_fontsize;
         m_dFontWidth = font.m_dFontWidth;
         //m_eunitFontSize = font.m_eunitFontSize;
         m_fontweight = font.m_fontweight;
         m_bItalic = font.m_bItalic;
         m_bUnderline = font.m_bUnderline;
         m_bStrikeout = font.m_bStrikeout;
         m_echaracterseta = font.m_echaracterseta;
         m_echaracterset = font.m_echaracterset;

         set_modified();

      }

      return *this;

   }
   

   bool font::operator==(const font &font) const
   {

      if (::is_null(&font))
      {

         return false;

      }

      if (this == &font)
      {

         return true;

      }

      return *m_pfontfamily == *font.m_pfontfamily
         && m_pathFontFile == font.m_pathFontFile
         && m_fontsize == font.m_fontsize
         && m_dFontWidth ==  font.m_dFontWidth
         // m_eunitFontSize = font.m_eunitFontSize;
         && m_fontweight == font.m_fontweight
         && m_bItalic == font.m_bItalic
         && m_bUnderline == font.m_bUnderline
         && m_bStrikeout == font.m_bStrikeout
         && m_echaracterseta == font.m_echaracterseta
         && m_echaracterset == font.m_echaracterset;

   }



   void font::set_family_name(const ::scoped_string & scopedstrFamilyName)
   {

      m_pfontfamily = font_family_pointer(scopedstrFamilyName);

      set_modified();

   }


   void font::set_size(const font_size & fontsize)
   {

      m_fontsize = fontsize;
      //m_eunitFontSize = eunit;
      set_modified();

   }


   void font::set_bold(bool bBold)
   {

      if (bBold)
      {

         m_fontweight = e_font_weight_bold;

      }
      else
      {

         m_fontweight = e_font_weight_normal;

      }

      set_modified();

   }


   void font::set_italic(bool bItalic)
   {

      m_bItalic = bItalic;
      set_modified();

   }


   void font::set_underline(bool bUnderline)
   {

      m_bUnderline = bUnderline;
      set_modified();

   }


   void font::set_strikeout(bool bStrikeout)
   {

      m_bStrikeout = bStrikeout;
      set_modified();

   }


   ::enum_character_set font::get_character_set(::draw2d::graphics * pdraw2dgraphics)
   {

      if (m_echaracterset == e_character_set_none)
      {

         m_echaracterset = calculate_character_set(pdraw2dgraphics);

      }

      return m_echaracterset;

   }


   ::enum_character_set font::calculate_character_set(::draw2d::graphics * pdraw2dgraphics)
   {

      if (m_echaracterseta.get_count() == 1)
      {

         return m_echaracterseta[0];

      }

      return e_character_set_default;

   }


   string font::get_sample_text(::draw2d::graphics * pdraw2dgraphics)
   {

      auto echaracterset = get_character_set(pdraw2dgraphics);

      string strSampleText = node()->get_character_set_default_sample_text(echaracterset);

      if (strSampleText.has_character())
      {

         return strSampleText;

      }

      return m_pfontfamily->family_name(pdraw2dgraphics);

   }


   string font::get_font_descriptor_face()
   {
      
      return system()->draw2d()->write_text()->get_font_descriptor_face(m_fontdescriptor);
      
   }


//#ifdef WINDOWS
//
//
//   bool font::GetLogFont(LOGFONTW * pfontw)
//   {
//
//      return false;
//
//   }
//
//
//#endif // WINDOWS



   ::f64 font::get_pixel_font_height(::draw2d::graphics * pdraw2dgraphics)
   {

      ::f64 fFontSize = 0.0;

      if (m_fontsize.eunit() == ::e_unit_point)
      {

         fFontSize = (::f32)pdraw2dgraphics->point_pixel((::f32) m_fontsize.as_f64());

      }
      else if (m_fontsize.eunit() == ::e_unit_pixel)
      {

         fFontSize = m_fontsize.as_f64();

      }
      else
      {

         throw ::bad_unit_exception< enum_unit >(m_fontsize.eunit());

      }

      return fFontSize;

   }


   //void font::clear()
   //{

   //   m_glyphset.erase_all();

   //}


//   ::draw2d::font * font::GetFont()
//   {
//
//      return m_pwritetextfont;
//
//   }
//
//
//   void font::embossed_text_out(::draw2d::graphics * pdraw2dgraphics, const ::f64_rectangle & rectangle, ::f64 dRateX, ::f64 dHeight, string & str)
//   {
//
//
//      psystem->draw2d().api().embossed_text_out(pdraw2dgraphics, rectangle, dRateX, dHeight, str);
//
//      return;
//
//
//
//      //      SetDC(pdraw2dgraphics);
//      //      SelectFont();
//      //
//      //      ::f64_rectangle rectangleOffset(rectangle);
//      //      const ::i32_point & pointOffset(rectangleOffset.top_left());
//      //
//      //      glyph * pglyph;

//      //      character_count iSize = str.length();
//      //      for(::i32 i = 0; i < iSize; i++)
//      //      {
//      //         pglyph = GetGlyph(str[i]);

//      //         if(pglyph != nullptr)

//      //         {
//      //            pointOffset.x = ::i32(pdraw2dgraphics->get_text_extent(str.left(i)).cx);
//      //            pglyph->DrawGlyph(

//      //               pdraw2dgraphics,
//      //               true,
//      //               (::f32) dRateX,
//      //               &pointOffset);
//      //         }
//      //      }
//      //
//      //
//      //
//      //      UnselectFont();
//      //      ClearDC();
//
//      /*   SetDC(pdraw2dgraphics);
//         SelectFont();
//
//         pdraw2dgraphics->text_out(x, y, str);
//         pdraw2dgraphics->BeginPath();
//         pdraw2dgraphics->text_out(x, y, str);
//         pdraw2dgraphics->EndPath();
//         pdraw2dgraphics->StrokePath();
//
//         UnselectFont();
//         ClearDC();*/
//
//   }
//
//   void font::embossed_text_out(::draw2d::graphics * pdraw2dgraphics, const ::f64_rectangle & rectangle, ::f64 dRateX, ::f64 dHeight, string & str, LPINT piCharsPositions, ::i32 iCharsPositions, ::i32 iOffset)

//   {
//
//      psystem->draw2d().api().embossed_text_out(pdraw2dgraphics, rectangle, dRateX, dHeight, str, piCharsPositions, iCharsPositions, iOffset);

//
//      return;
//
//
//
//      //      SetDC(pdraw2dgraphics);
//      //      SelectFont();
//      //
//      //      const ::f64_rectangle rectangleOffset(rectangle);
//      //      ::i32_point pointOffset;
//      //
//      //
//      //      glyph * pglyph;

//      //      character_count iSize = str.length();
//      //      for(character_count i = 0; i < iSize; i++)
//      //      {
//      //         pglyph = GetGlyph(str[i]);

//      //         if(pglyph != nullptr)

//      //         {
//      //            pointOffset = rectangleOffset.top_left();
//      //            pointOffset.x += (long) ((piCharsPositions[iOffset + i] - lpiCharsPositions[iOffset]) * dRateX);

//      //            pglyph->DrawGlyph(

//      //               pdraw2dgraphics,
//      //               true,
//      //               (::f32) dRateX,
//      //               &pointOffset);
//      //         }
//      //      }
//
//
//      /*   draw2d::api::embossed_text_out(
//            pdraw2dgraphics,
//            pcrect,

//            f32RateX,
//            f32Height,
//            str,
//            piCharsPositions,

//            iCharsPositions,
//            iOffset);*/
//
//      //      UnselectFont();
//      //      ClearDC();
//      /*   SetDC(pdraw2dgraphics);
//         SelectFont();
//
//         rectangle clipRect;
//
//         ::i32 iOldMapMode = pdraw2dgraphics->GetMapMode();
//         pdraw2dgraphics->SetMapMode(MM_TEXT);
//         pdraw2dgraphics->text_out(x, y, str);
//         pdraw2dgraphics->BeginPath();
//         pdraw2dgraphics->text_out(x, y, str);
//         pdraw2dgraphics->EndPath();
//         pdraw2dgraphics->StrokePath();
//
//         pdraw2dgraphics->SetMapMode(iOldMapMode);
//         UnselectFont();
//         ClearDC();*/
//   }
//
//   void font::simple_text_out(::draw2d::graphics * pdraw2dgraphics, ::i32 x, ::i32 y, string & str, LPINT piCharsPositions, ::i32 iCharsPositions)

//
//   {
//
//
//      __UNREFERENCED_PARAMETER(piCharsPositions);

//      __UNREFERENCED_PARAMETER(iCharsPositions);
//      SetDC(pdraw2dgraphics);
//      SelectFont();
//
//      rectangle clipRect;
//
//      pdraw2dgraphics->text_out(x, y, str);
//
//      UnselectFont();
//
//      ClearDC();
//
//   }
//
//
//   bool font::AddGlyph(WCHAR wchar)
//   {
//
//      return AddGlyph((::u32)wchar);
//
//   }
//
//
//   bool font::AddGlyph(::i8 tch)
//   {
//
//      return AddGlyph((::u32)tch);
//
//   }
//
//
//   bool font::AddGlyph(::u32 user)
//   {
//
//      //   single_lock synchronouslock(m_pmutex);
//      //   synchronouslock.lock(U32_INFINITE_TIMEOUT);
//
//      return TRUE;
//
//#ifdef WINDOWS_DESKTOP
//
//      if (m_glyphset.find_first(user) >= 0)
//         return TRUE;
//
//      glyph glyph;
//      glyph.m_u32 = user;
//      //m_glyphArray.add(pGlyph);
//      MAT2 mat2;
//      mat2.eM11.value = 1;
//      mat2.eM11.fract = 0;
//      mat2.eM12.value = 0;
//      mat2.eM12.fract = 0;
//      mat2.eM21.value = 0;
//      mat2.eM21.fract = 0;
//      mat2.eM22.value = 1;
//      mat2.eM22.fract = 0;
//      GLYPHMETRICS gm;
//
//      ::u32 cbBuffer = m_pDC->GetGlyphOutline(user, GGO_NATIVE, &glyph.m_gm, 0, nullptr, &mat2);
//
//      if (cbBuffer == GDI_ERROR)
//         return FALSE;
//
//      if (cbBuffer == 0)
//      {
//
//         m_glyphset.add(glyph);
//
//         return TRUE;
//
//      }
//
//      LPTTPOLYGONHEADER pPH = (LPTTPOLYGONHEADER)malloc(cbBuffer);

//
//      if (pPH == nullptr)

//         return FALSE;
//
//      m_pDC->GetGlyphOutline(user, GGO_NATIVE, &gm, cbBuffer, pPH, &mat2);

//
//      glyph.Initialize(pPH, cbBuffer, m_iFontHiHeight);

//
//      free(pPH);

//
//      m_glyphset.add(glyph);
//
//      return TRUE;
//
//#endif
//
//   }
//
//   void font::SetDC(::draw2d::graphics * pdraw2dgraphics)
//   {
//      ASSERT(m_pDC == nullptr);
//      ASSERT(pdraw2dgraphics != nullptr);
//      m_pDC = pdraw2dgraphics;
//   }
//
//   void font::SelectFont()
//   {
//      m_pfontOld = m_pDC->set(m_pwritetextfont);
//   }
//
//   void font::ClearDC()
//   {
//      m_pDC = nullptr;
//   }
//
//   void font::UnselectFont()
//   {
//      ASSERT(m_pfontOld != nullptr);
//      m_pDC->set(m_pfontOld);
//      m_pfontOld = nullptr;
//   }
//
//
//
//   glyph * font::GetGlyph(::i8 ch)
//   {
//      return GetGlyph((::u32)ch);
//   }
//
//   glyph * font::GetGlyph(WCHAR wch)
//   {
//      return GetGlyph((::u32)wch);
//   }
//
//   glyph * font::GetGlyph(::u32 user)
//   {
//      return m_glyphset.GetGlyph(user);
//   }
//
//
//   void font::AddXFGlyphs(string_array_array_base  & straaTokens)
//   {
//      ::i8           ch;
//      string         str;
//      ::i32        i, j, k;
//      bool           forceInsertion = FALSE;
//
//      SelectFont();
//      for (i = 0; i < straaTokens.get_size(); i++)
//      {
//         string_array_base & straTokens = straaTokens[i];
//         for (j = 0; j < straTokens.get_size(); j++)
//         {
//            str = straTokens[j];
//            for (k = 0; k < str.length(); k++)
//            {
//               ch = str.operator[](k);
//               if (forceInsertion)
//               {
//                  forceInsertion = FALSE;
//                  AddGlyph(ch);
//               }
//               else if (ch == '\\')
//               {
//                  forceInsertion = TRUE;
//               }
//               else if (ch == '^')
//               {
//                  AddGlyph(' ');
//               }
//               else if (ch == '/')
//               {
//               }
//               else if (ch == '%')
//               {
//               }
//               else if (ch == '<')
//               {
//               }
//               else if (ch == '>')
//               {
//               }
//               else
//               {
//                  AddGlyph(ch);
//               }
//            }
//         }
//      }
//      UnselectFont();
//   }
//
//   void font::AddGlyphs(const ::scoped_string & scopedstrStr)

//   {
//      string str(pStr);

//      SelectFont();
//      for (::i32 i = 0; i < str.length(); i++)
//      {
//         AddGlyph(str[i]);
//      }
//
//   }
//
//   void font::TextOutEx(
//   ::draw2d::graphics * pdraw2dgraphics,
//   const rectangle &               rectangle,
//   ::f64               dRateX,
//   ::f64               dHeight,
//   string                 &str,
//   LPINT                piCharsPositions,

//   ::i32                     iCharsPositions,
//   ::i32                  iOffset,
//   ::i32                     iEffect)
//   {
//
//      switch (iEffect)
//      {
//      case EffectSimple:
//         simple_text_out(pdraw2dgraphics, rectangle.left, rectangle.top, str, piCharsPositions, iCharsPositions);

//         break;
//      case EffectEmbossed:
//         embossed_text_out(
//         pdraw2dgraphics,
//         rectangle,
//         dRateX,
//         dHeight,
//         str,
//         piCharsPositions,

//         iCharsPositions,
//         iOffset);
//         break;
//      default:
//         ASSERT(FALSE);
//
//      }
//
//   }
//
//
//   ::i32 font::GetMegaHeight()
//   {
//
//      return m_tm.tmHeight +
//             m_tm.tmInternalLeading +
//             m_tm.tmExternalLeading;
//
//   }
//
//
//
//   void font::OnSetFont()
//   {
//      OnUpdateFont();
//   }
//
//   void font::OnUpdateFont()
//   {
//
//      ::draw2d::graphics_pointer spgraphics(e_create);
//
//      spgraphics->create_memory_graphics({}, nullptr); // create_compatible_graphics(nullptr);
//
//      ::draw2d::font * pFontOld = spgraphics->set(m_pwritetextfont);
//
//      spgraphics->get_text_metrics(&m_tm);
//
//      m_iFontHiHeight = m_tm.tmAscent + m_tm.tmDescent;
//
//      spgraphics->set(pFontOld);
//      spgraphics->DeleteDC();
//
//   }


   ::string font::family_name()
   {
      
      if(!m_pfontfamily)
      {
         
         return {};
         
      }
      
      return m_pfontfamily->family_name(this);
      
   }


   void font::set_modified()
   {

      m_bUpdated = false;

      //m_bTextMetricCalculated = false;

      ::draw2d::object::set_modified();

      on_changed();

   }


   void font::on_changed()
   {

      _synchronous_lock synchronouslock(s_pmutexFontTextMap);

      m_mapFontText.clear();

   }


   bool font::is_updated() const
   {

      // The native OS-data pointer used to provide this state implicitly.
      // draw2d::object now owns the authoritative realization state.
      return is_up_to_date();

   }


   bool font::defer_load_internal_font(::draw2d::graphics * pdraw2dgraphics)
   {

      if (m_pathFontFile.has_character())
      {

         if (m_pfontfamily && m_pfontfamily->m_strBranch.has_character())
         {

            write_text()->fonts()->enumeration(m_pfontfamily->m_strBranch)->defer_download_font(m_pathFontFile);

         }

         auto pinternalfont = write_text()->internal_font_from_file(pdraw2dgraphics->platform_application(), m_pathFontFile);

         if (pinternalfont)
         {

            on_create_internal_font(pdraw2dgraphics, pinternalfont);

         }

         return true;

      }

      return false;

   }


   void font::on_create_internal_font(::draw2d::graphics * pdraw2dgraphics, ::write_text::internal_font * pinternalfont)
   {

      pinternalfont->on_create_font(pdraw2dgraphics, this);

   }


   void font::destroy()
   {

   }


   //void font::get_text_metric(::draw2d::graphics * pdraw2dgraphics, text_metric & tm)
   //{

   //   if (!has_text_metric())
   //   {

   //      _get_text_metric(pdraw2dgraphics, m_textmetric2);

   //      set_has_text_metric();

   //   }

   //   tm = *get_text_metric_struct();

   //}


//   ::f64 font::get_ascent(::draw2d::graphics * pdraw2dgraphics)
//   {
//
//      defer_update(pdraw2dgraphics);
//
//      return m_textmetric2.m_dAscent;
//
//   }
//
//
//   ::f64 font::get_height(::draw2d::graphics * pdraw2dgraphics)
//   {
//
//      defer_update(pdraw2dgraphics);
//
//      return m_textmetric2.m_dHeight;
//
//   }
//
//
//   ::f64 font::get_leading(::draw2d::graphics * pdraw2dgraphics)
//   {
//
//      defer_update(pdraw2dgraphics);
//
//      return m_textmetric2.m_dInternalLeading + m_textmetric2.m_dExternalLeading;
//
//   }
//
//
//   ::f64 font::get_descent(::draw2d::graphics * pdraw2dgraphics)
//   {
//
//      defer_update(pdraw2dgraphics);
//
//      return m_textmetric2.m_dDescent;
//
//   }


   ::write_text::text_metric & font::text_metric(::draw2d::graphics * pdraw2dgraphics)
   {
      
      defer_update(pdraw2dgraphics);
      
      return m_textmetric4;
      
   }

   //void font::_get_text_metric(::draw2d::graphics * pdraw2dgraphics, text_metric & tm)
   //{

   //   if (::is_null(pdraw2dgraphics))
   //   {

   //      throw ::exception(error_null_pointer);

   //   }

   //   defer_update(pdraw2dgraphics);

   //   tm = m_textmetric2;

   //   //pdraw2dgraphics->set(this);

   //   //pdraw2dgraphics->get_text_metrics(&tm);

   //}


   //text_metric * font::get_text_metric_struct()
   //{

   //   return &m_textmetric2;

   //}
   //const text_metric * font::get_text_metric_struct() const
   //{
   //   return &m_textmetric2;

   //}
   //bool font::has_text_metric() const
   //{
   //   return m_bTextMetricCalculated;

   //}
   //void font::set_has_text_metric()
   //{

   //   m_bTextMetricCalculated = true;

   //}


} // namespace write_text


//bool CLASS_DECL_AURA TextOutU(HDC hdc, ::i32 x, ::i32 y, const ::scoped_string & scopedstrString, ::i32 ca)
//
//{
//
//#ifdef WINDOWS_DESKTOP
//
//   if (pString == nullptr)
//
//   {
//      return ::TextOutW(hdc, x, y, nullptr, ca) != FALSE;
//
//   }
//
//   wstring wstr = utf8_to_unicode(pString, ca);
//
//
//   bool bRet = ::TextOutW(hdc, x, y, wstr, (::i32)wstr.get_length()) != FALSE;
//
//   return bRet;
//
//#else
//
//   throw ::exception(todo);
//
//   /*
//
//      if(pString == nullptr)
//
//      {
//         return ::text_out(hdc, x, y, nullptr, 0) != FALSE;
//      }
//
//      return ::text_out(hdc, x, y, wstr, (::i32) wstr.get_length()) != FALSE;
//   */
//
//#endif
//
//}
//
//
//CLASS_DECL_AURA bool GetTextExtentPoint32U(HDC hdc, const ::scoped_string & scopedstrString, ::i32 ca, LPSIZE32 psizl)
//
//{
//
//#ifdef WINDOWS_DESKTOP
//
//   if (pString == nullptr)
//
//   {
//
//      return ::GetTextExtentPoint32W(hdc, nullptr, ca, psizl) != FALSE;
//
//   }
//
//   wstring wstr = utf8_to_unicode(pString, ca);
//
//
//   bool bRet = ::GetTextExtentPoint32W(hdc, wstr, (::i32)wstr.get_length(), psizl) != FALSE;
//
//   return bRet;
//
//#else
//
//   throw ::exception(todo);
//
//#endif
//
//}
//
//
//CLASS_DECL_AURA ::i32  DrawTextU(HDC hdc, const ::scoped_string & scopedstrchText, ::i32 cchText, RECT32 * prect, ::u32 format)
//
//{
//
//#ifdef WINDOWS_DESKTOP
//
//   if (pchText == nullptr)
//
//   {
//
//      return ::DrawTextW(hdc, nullptr, cchText, prect, format);
//
//
//   }
//
//   wstring wstr = utf8_to_unicode(pchText, cchText);
//
//
//   bool bRet = ::DrawTextW(hdc, wstr, (::i32)wcslen(wstr), prect, format) != FALSE;
//
//
//   return bRet;
//
//#else
//
//   throw ::exception(todo);
//
//#endif
//
//
//} // namespace write_text
//


