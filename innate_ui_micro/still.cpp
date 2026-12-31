#include "platform.h"
#include "dialog.h"
#include "icon.h"
#include "still.h"
#include "acme/nano/graphics/context.h"
#include "acme/nano/graphics/font.h"
#include "acme/nano/graphics/icon.h"
#include "acme/nano/nano.h"
#include "acme/platform/system.h"
#include "acme/user/micro/theme.h"


namespace innate_ui_micro
{


   micro_still_elemental::micro_still_elemental()
   {

      m_bHyperlink = false;

   }


   micro_still_elemental::~micro_still_elemental()
   {

   }


   ::pointer < ::nano::graphics::font > micro_still_elemental::get_effective_font()
   {

      if (m_dFontSizeEm == 1.0 && m_iFontWeight < 600)
      {

         if (auto ptheme = micro_theme())
         {

            return ptheme->m_pnanographicsfont;

         }

      }

      if (!m_pfontCustom)
      {

         if (auto ptheme = micro_theme(); ptheme && ptheme->m_pnanographicsfont)
         {

            auto pfontBase = ptheme->m_pnanographicsfont;

            constructø(m_pfontCustom);

            ::f64 dBaseSize = pfontBase->m_fFontSize > 0.0f ? (::f64) pfontBase->m_fFontSize : 14.0;
            ::f64 dScaledSize = dBaseSize * (m_dFontSizeEm > 0.0 ? m_dFontSizeEm : 1.0);
            bool bBold = m_iFontWeight >= 600;

            if (pfontBase->m_bPixelSize)
            {

               m_pfontCustom->create_pixel_font(pfontBase->m_pfontfamily, dScaledSize, bBold);

            }
            else
            {

               m_pfontCustom->create_point_font(pfontBase->m_pfontfamily, dScaledSize, bBold);

            }

         }

      }

      return m_pfontCustom ? m_pfontCustom : (micro_theme() ? micro_theme()->m_pnanographicsfont : nullptr);

   }


   void micro_still_elemental::on_draw(::nano::graphics::context * pgraphicscontext)
   {

      if (m_picon)
      {

         pgraphicscontext->draw_icon(0, 0, m_rectangle.width(), m_rectangle.height(), m_picon);

         return;

      }

      auto ptheme = micro_theme();

      if (!ptheme)
      {

         return;

      }

      auto pfontText = get_effective_font();

      ::i32_rectangle rectangleText(m_rectangle.size());

      pgraphicscontext->set_brush(ptheme->m_pbrushText);

      if (pfontText)
      {

         pgraphicscontext->set_font(pfontText);

      }

      pgraphicscontext->draw_text123(
         m_strText,
         rectangleText,
         e_draw_text_single_line,
         e_align_left_center);

   }


   still::still()
   {

   }


   still::~still()
   {

   }


   void still::create_child(::innate_ui::window * pwindowParent)
   {

      ::innate_ui_micro::window::create_child(pwindowParent);

      construct_newø(m_pmicrostill);

      m_pelemental = m_pmicrostill;

      if (auto pdialogParent = dynamic_cast<::innate_ui_micro::dialog *>(pwindowParent))
      {

         if (pdialogParent->m_pmicrodialog)
         {

            pdialogParent->m_pmicrodialog->add_child(m_pmicrostill);

         }

      }

   }


   void still::create_icon_still(::innate_ui::window * pwindowParent)
   {

      m_bIcon = true;

      create_child(pwindowParent);

   }


   void still::set_icon(::innate_ui::icon * picon)
   {

      if (auto piconMicro = dynamic_cast<::innate_ui_micro::icon *>(picon))
      {

         if (m_pmicrostill && piconMicro->m_pnanographicsicon)
         {

            m_pmicrostill->set_icon(piconMicro->m_pnanographicsicon);

         }

      }

   }


   void still::set_font_size(::f64 dSizeEm)
   {

      ::innate_ui::still::set_font_size(dSizeEm);

      if (m_pmicrostill)
      {

         m_pmicrostill->m_dFontSizeEm = dSizeEm;
         m_pmicrostill->m_pfontCustom.release();

      }

   }


   void still::set_font_weight(::i32 iWeight)
   {

      ::innate_ui::still::set_font_weight(iWeight);

      if (m_pmicrostill)
      {

         m_pmicrostill->m_iFontWeight = iWeight;
         m_pmicrostill->m_pfontCustom.release();

      }

   }


   void still::layout()
   {

      ::f64 dScale = 1.0;

      if (m_pwindowParent)
      {

         dScale = m_pwindowParent->scaler();

      }

      ::f64 dEm = m_dFontSizeEm > 0.0 ? m_dFontSizeEm : 1.0;

      ::i32 iWidth = (::i32) (maximum(1, (::i32) m_strText.length()) * 9.0 * dEm * dScale);
      ::i32 iHeight = (::i32) (22.0 * dEm * dScale);

      try
      {

         system()->nano()->graphics();

         auto pcontext = createø < ::nano::graphics::context >();

         if (pcontext)
         {

            pcontext->create({16, 16});

            if (m_pmicrostill)
            {

               if (auto pfont = m_pmicrostill->get_effective_font())
               {

                  pcontext->set_font(pfont);

               }

            }

            auto sizeText = pcontext->get_text_extents(m_strText.has_character() ? m_strText : ::string("Ag"));

            if (sizeText.cx > 0.0)
            {

               iWidth = (::i32) (sizeText.cx + 8.0 * dScale);

            }

            if (sizeText.cy > 0.0)
            {

               iHeight = (::i32) (sizeText.cy + 6.0 * dScale);

            }

         }

      }
      catch (...)
      {

      }

      m_iLayoutWidth = maximum(iWidth, 1);
      m_iLayoutHeight = maximum(iHeight, (::i32) (18.0 * dScale));

   }


} // namespace innate_ui_micro
