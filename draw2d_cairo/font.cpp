#include "platform.h"
#include "font.h"
#include "draw2d.h"
#include "graphics.h"
#include "acme/parallelization/synchronous_lock.h"
#include "acme/platform/application.h"
#include "aura/user/user/interaction.h"



namespace draw2d_cairo
{


#ifdef WINDOWS


   class font_fam_c2
   {
   public:

      ENUMLOGFONTW lf;

   };

   ::i32 CALLBACK EnumFamCallBack(
   _In_ ENUMLOGFONTW   *lpelf,
   _In_ NEWTEXTMETRICW *lpntm,
   _In_ ::u32         FontType,
   _In_ LPARAM        lParam
   )
   {

      font_fam_c2 * pc2 = (font_fam_c2 *)lParam;

      pc2->lf = *lpelf;

      return true;

   }


#endif


   font::font()
   {

      m_dFontScalerUsed = -1.0;

      //m_pthis = this;

#if defined(USE_PANGO)

      m_ppangofontdescription = nullptr;

#else

      m_bToyQuotedFontSelection = false;

      m_pcairoscaledfont = nullptr;
      m_ftface = nullptr;
      m_pcairofontface = nullptr;
      zero(m_cairouserdatakeyDone);

#endif

   }


   font::~font()
   {

      destroy();

   }


   void font::destroy()
   {

//#if defined(USE_PANGO)
//
//      // this structure stores a description of the style of font you'd most like
//      PangoFontDescription* m_ppangofontdescription;
//
//#else
//
//      FT_Face                    m_ftface;
//      cairo_user_data_key_t      m_cairouserdatakeyDone;
//      cairo_scaled_font_t* m_pcairoscaledfont;
//
//#endif
//
//      cairo_font_face_t* m_pcairofontface;
//      bool                       m_bToyQuotedFontSelection;

#if defined(USE_PANGO)

      if (m_ppangofontdescription != nullptr)
      {

         auto pdescription = m_ppangofontdescription;
         m_ppangofontdescription = nullptr;
         pango_font_description_free(pdescription);

      }

#else

      if (::is_set(m_pcairofontface))
      {

         auto pfontface = m_pcairofontface;
         m_pcairofontface = nullptr;
         cairo_font_face_destroy(pfontface);

      }

#endif

      //return ::success;

   }

//
//   void font::destroy()
//   {
//
//      _synchronous_lock ml(::draw2d_cairo::mutex(), DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);
////      if(m_ppangofontdescription != nullptr)
////      {
//// // the fonts are stored and managed by "font cache"
////         cairo_scaled_font_destroy(m_ppangofontdescription);
////
////         m_ppangofontdescription = nullptr;
////
////      }
//
////      if(m_pface != nullptr)
////      {
//// // the fonts are stored and managed by "font cache"
////         cairo_font_face_destroy(m_pface);
////
////         m_pface = nullptr;
////
////      }
//
////      if(m_ftface != nullptr)
//      {
//
//         //FT_Done_Face (m_ftface);
//
//         //       m_ftface = nullptr;
//
//      }
//
//      destroy_os_data();
//
//      ::write_text::font::destroy();
//
//      //return ::success;
//
//   }


//   void font::dump(dump_context & dumpcontext) const
//   {
//
//      ::write_text::font::dump(dumpcontext);
//
//   }


   void font::update(::draw2d::graphics * pdraw2dgraphics)
   {

      bool bFont = false;

      ::pointer<::draw2d_cairo::graphics>pdraw2dcairographics = pdraw2dgraphics;

      if (m_pathFontFile.has_character())
      {

         ::pointer<::draw2d_cairo::draw2d>pdraw2d = system()->draw2d();

         auto pfontface = pdraw2d->private_ftface_from_file(pdraw2dgraphics->platform_application(), m_pathFontFile);

         // The private-font cache owns its reference; this font needs its own.
         m_pcairofontface = pfontface ? cairo_font_face_reference(pfontface) : nullptr;

         //m_osdata[1] = m_pcairofontface;

         //m_osdata[0] = nullptr;

         return ;

      }

#if defined(USE_PANGO)

      ::i32 iPangoSize = (::i32) (m_fontsize.as_f64() * PANGO_SCALE);

      if(iPangoSize <= 0)
      {

         warning() <<"Invalid size for font: pango_font_description_set_size: assertion 'size >= 0' failed";

         //return false;

         throw ::exception(error_wrong_state);

      }

      m_mapPangoLayout.erase_all();

      m_ppangofontdescription = pango_font_description_new();

      ::f64 dFontScaler = 1.0;

      if(::is_set(pdraw2dgraphics->m_puserinteractionTopic))
      {

         dFontScaler = pdraw2dgraphics->m_puserinteractionTopic->scaler();

      }
      else
      {

         dFontScaler = pdraw2dgraphics->get_density_dpi() / 96.0f;

      }

      m_dFontScalerUsed = dFontScaler;

      pango_font_description_set_family(m_ppangofontdescription, family_name());

      pango_font_description_set_style(m_ppangofontdescription, m_bItalic ? PANGO_STYLE_ITALIC : PANGO_STYLE_NORMAL);

      pango_font_description_set_weight(m_ppangofontdescription, (PangoWeight)m_fontweight.as_i32());

      // Use device pixels for both font units so drawing and Pango text extents
      // use the same window density. Pixel fonts are logical UI pixels here.
      auto dPixelSize = m_fontsize.as_f64() * dFontScaler;

      if (m_fontsize.eunit() == ::e_unit_point)
      {

         dPixelSize *= 96.0 / 72.0;

      }

      pango_font_description_set_absolute_size(m_ppangofontdescription, dPixelSize * PANGO_SCALE);

      //m_osdata[0] = m_ppangofontdescription;

#elif TOY_FONT_SELECTION

      m_bToyQuotedFontSelection = true;

      toy_font_selection();

#else

      ::cast < ::draw2d_cairo::graphics > pcairographics = pdraw2dgraphics;

      FT_Face ftface = pcairographics->ftface(
         m_pfontfamily->family_name(pdraw2dgraphics),
         m_fontweight.as_i32(), m_bItalic);

      if (!ftface)
      {

         toy_font_selection();

      }
      else
      {

         cairo_font_face_t * pfontface = cairo_ft_font_face_create_for_ft_face(ftface, 0);

         cairo_status_t status = cairo_font_face_status(pfontface);

         m_pcairofontface = pfontface;

         //m_osdata[1] = m_pcairofontface;

      }

#endif


#if defined(USE_PANGO)

      PangoFontDescription * pdesc = (PangoFontDescription *)m_ppangofontdescription;

      if (::is_set(pdesc))
      {


         PangoFontMap * pfontmap = pango_cairo_font_map_get_default();

         PangoContext * pcontext = pango_font_map_create_context(pfontmap);

         PangoFont * ppangofont = pango_font_map_load_font(pfontmap, pcontext, pdesc);

         ::i32 iHeight = 0;

         PangoLayout * playout;                            // layout for a paragraph of text

         playout = pango_cairo_create_layout(pdraw2dcairographics->m_pcairo);                 // init pango layout ready for use

         pango_layout_set_text(playout, "IAUMGpqg", -1);          // sets the text to be associated with the layout (final arg is length, -1
         // to calculate automatically when passing a nul-terminated string)
         pango_layout_set_font_description(playout,
                                           pdesc);            // assign the previous font description to the layout

         pango_cairo_update_layout(pdraw2dcairographics->m_pcairo,
                                   playout);                  // if the target surface or transformation properties of the cairo instance
         // have changed, update the pango layout to reflect this
         ::i32 width = 0;

         PangoRectangle pos;

         pango_layout_get_pixel_size(playout, &width, &iHeight);

         //      iHeight = pango_font_description_get_size(pdesc);
         //
         //      if(pango_font_description_get_size_is_absolute(pdesc))
         //      {
         //
         //         iHeight /= PANGO_SCALE;
         //
         //      }
         //      else
         //      {
         //
         //         iHeight = iHeight * 1.333333333333333333 / PANGO_SCALE;
         //
         //      }

         PangoFontMetrics * pfontmetrics = pango_font_get_metrics(ppangofont, nullptr);

         ::i32 iAscent = pango_font_metrics_get_ascent(pfontmetrics);

         m_textmetric4.m_dAscent = iAscent / PANGO_SCALE;

         ::i32 iDescent = pango_font_metrics_get_descent(pfontmetrics);

         m_textmetric4.m_dDescent = iDescent / PANGO_SCALE;

         m_textmetric4.m_dHeight = (::i32)iHeight;

         m_textmetric4.m_dExternalLeading = (m_textmetric4.m_dHeight - (m_textmetric4.m_dAscent + m_textmetric4.m_dDescent));

         m_textmetric4.m_dInternalLeading = (::i32)0;

         pango_font_metrics_unref(pfontmetrics);

         g_object_unref(pcontext);

      }
      else

#endif // USE_PANGO

      {

         // _set(m_pwritetextfont);

         cairo_font_extents_t fontextents;

         ::cast < ::draw2d_cairo::graphics > pdraw2dcairographics = pdraw2dgraphics;

         cairo_font_extents(pdraw2dcairographics->m_pcairo, &fontextents);

         m_textmetric4.m_dAscent = fontextents.ascent;

         m_textmetric4.m_dDescent = fontextents.descent;

         m_textmetric4.m_dHeight = fontextents.height;

         m_textmetric4.m_dInternalLeading = 0.;

         m_textmetric4.m_dExternalLeading = 0.;

         //lpMetrics->m_dInternalLeading = lpMetrics->m_dAscent * 0.2;

         //lpMetrics->m_dExternalLeading = lpMetrics->m_dAscent * 0.2;

      }

      //set_has_text_metric();

      // = *lpMetrics;


      //return m_osdata[0];

   }


   void font::defer_update(::draw2d::graphics * pdraw2dgraphics)
   {

      auto dFontScaler = 1.0;

      if (::is_set(pdraw2dgraphics->m_puserinteractionTopic))
      {

         dFontScaler = pdraw2dgraphics->m_puserinteractionTopic->scaler();

      }
      else
      {

         dFontScaler = pdraw2dgraphics->get_density_dpi() / 96.0;

      }

      if (::abs(m_dFontScalerUsed - dFontScaler) > 0.001)
      {

         set_modified();

      }

      ::draw2d::object::defer_update(pdraw2dgraphics);

   }


   void font::toy_font_selection()
   {

      cairo_font_slant_t slant = get_cairo_font_slant();

      cairo_font_weight_t weight = get_cairo_font_weight();

      cairo_font_face_t* pfontface = cairo_toy_font_face_create(
         m_pfontfamily->family_name(this),
         slant, 
         weight);

      cairo_status_t status = cairo_font_face_status(pfontface);

      m_pcairofontface = pfontface;

      //m_osdata[1] = m_pcairofontface;

      if (pfontface)
      {

         m_bToyQuotedFontSelection = true;

      }

   }


   cairo_font_slant_t font::get_cairo_font_slant()
   {

      if (m_bItalic)
      {

         return CAIRO_FONT_SLANT_ITALIC;

      }
      else
      {

         return CAIRO_FONT_SLANT_NORMAL;

      }

   }


   cairo_font_weight_t font::get_cairo_font_weight()
   {

      if (m_fontweight.as_i32() >= 700)
      {

         return CAIRO_FONT_WEIGHT_BOLD;

      }
      else
      {

         return CAIRO_FONT_WEIGHT_NORMAL;

      }

   }



   ::enum_character_set font::calculate_character_set(::draw2d::graphics * pdraw2dgraphics)
   {

      return ::write_text::font::calculate_character_set(pdraw2dgraphics);

   }


} // namespace draw2d_cairo



