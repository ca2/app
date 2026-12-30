#include "platform.h"
#include "dialog.h"
#include "icon.h"
#include "still.h"
#include "acme/platform/system.h"
#include "aura/graphics/draw2d/draw2d.h"
#include "aura/graphics/draw2d/graphics.h"
#include "aura/graphics/image/image.h"
#include "aura/graphics/write_text/font.h"


namespace innate_ui_berg
{


   still::still()
   {

   }


   still::~still()
   {

   }


   void still::create_child(::innate_ui::window * pwindowParent)
   {

      ::innate_ui_berg::window::create_child(pwindowParent);

      if (auto pdialogParent = dynamic_cast<::innate_ui_berg::dialog *>(pwindowParent))
      {

         if (pdialogParent->m_pbergdialog)
         {

            realize_on_dialog(pdialogParent->m_pbergdialog);

         }

      }

   }


   void still::create_icon_still(::innate_ui::window * pwindowParent)
   {

      m_bIcon = true;

      create_child(pwindowParent);

   }


   void still::realize_on_dialog(berg_dialog_window * pbergdialog)
   {

      if (!pbergdialog || m_pbergstill)
      {

         return;

      }

      construct_newø(m_pbergstill);

      m_puserinteraction = m_pbergstill;

      m_pbergstill->create_child(pbergdialog);

      if (m_bIcon)
      {

         m_pbergstill->set_still_type(::user::e_still_image);

         if (m_pimageIcon)
         {

            m_pbergstill->m_pimage = m_pimageIcon;

         }

      }
      else
      {

         m_pbergstill->set_text_align(e_align_left_center);

         if (m_strText.has_character())
         {

            m_pbergstill->set_window_text(m_strText);

         }

         _update_font();

      }

      m_pbergstill->display(e_display_normal);

   }


   void still::set_icon(::innate_ui::icon * picon)
   {

      if (picon && picon->m_pimage)
      {

         m_pimageIcon = picon->m_pimage;

         if (m_pbergstill)
         {

            m_pbergstill->set_still_type(::user::e_still_image);
            m_pbergstill->m_pimage = m_pimageIcon;
            m_pbergstill->set_need_redraw();
            m_pbergstill->post_redraw();

         }

      }

   }


   void still::set_font_size(::f64 dSizeEm)
   {

      ::innate_ui::still::set_font_size(dSizeEm);

      _update_font();

   }


   void still::set_font_weight(::i32 iWeight)
   {

      ::innate_ui::still::set_font_weight(iWeight);

      _update_font();

   }


   void still::_update_font()
   {

      if (!m_pbergstill)
      {

         return;

      }

      ::f64 dScale = 1.0;

      if (m_pwindowParent)
      {

         dScale = m_pwindowParent->scaler();

      }

      ::f64 dEm = m_dFontSizeEm > 0.0 ? m_dFontSizeEm : 1.0;

      constructø(m_pbergstill->m_pwritetextfont);

      m_pbergstill->m_pwritetextfont->create_font(
         e_font_sans_ui,
         ::write_text::font_size(14.0 * dEm * dScale, e_unit_pixel),
         (::enum_font_weight) m_iFontWeight);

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

         auto pdraw2d = system()->draw2d();

         auto pgraphics = pdraw2d->create_memory_graphics({16, 16}, pdraw2d->main_draw2d_domain());

         ::write_text::font_pointer pfont;

         constructø(pfont);

         pfont->create_font(
            e_font_sans_ui,
            ::write_text::font_size(14.0 * dEm * dScale, e_unit_pixel),
            (::enum_font_weight) m_iFontWeight);

         pgraphics->set(pfont);

         auto sizeText = pgraphics->get_text_extent(m_strText.has_character() ? m_strText : ::string("Ag"));

         if (sizeText.cx > 0.0)
         {

            iWidth = (::i32) (sizeText.cx + 8.0 * dScale);

         }

         if (sizeText.cy > 0.0)
         {

            iHeight = (::i32) (sizeText.cy + 6.0 * dScale);

         }

      }
      catch (...)
      {

      }

      m_iLayoutWidth = maximum(iWidth, 1);
      m_iLayoutHeight = maximum(iHeight, (::i32) (18.0 * dScale));

   }


} // namespace innate_ui_berg
