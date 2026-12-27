// Created by camilo on 2022-01-21 14:57 <3ThomasBorregaardSorensen
#include "platform.h"
#include "button.h"
#include "main_window.h"
#include "popup_button.h"
#include "acme/nano/graphics/context.h"
#include "acme/user/micro/theme.h"
#include "acme/windowing/window.h"


namespace micro
{


   button::button()
   {


   }


   button::~button()
   {


   }


   void button::on_draw(::nano::graphics::context * pgraphicscontext)
   {
      //return;
      //::SelectObject(hdc, m_pinterchange->m_hbrushWindow);

      ::pointer<::nano::graphics::pen>ppenBorder;

      if (has_keyboard_focus())
      {

         if (m_bHover)
         {

            ppenBorder = micro_theme()->m_ppenBorderHoverAndFocus;

         }
         else
         {

            ppenBorder = micro_theme()->m_ppenBorderFocus;

         }

      }
      else if(m_bHover)
      {

         ppenBorder = micro_theme()->m_ppenBorderHover;

      }
      else
      {

         ppenBorder = micro_theme()->m_ppenBorder;

      }
      
      auto rectangle = m_rectangle;
      
      rectangle -= rectangle.top_left();
      
      auto pmain = micro_main_window();
      bool bPressed = m_bHover && pmain && pmain->m_atomLeftButtonDown == id();
      pgraphicscontext->set_brush(bPressed ? micro_theme()->m_pbrushButtonPressed
         : m_bHover ? micro_theme()->m_pbrushButtonHover : micro_theme()->m_pbrushWindow);
      
      pgraphicscontext->set_pen(ppenBorder);

      pgraphicscontext->rectangle(rectangle);

      wstring wstrText(m_strText);

      i32_rectangle rectangleText(rectangle);
      
      rectangleText.deflate(4);

      
      pgraphicscontext->set_brush(bPressed ? micro_theme()->m_pbrushButtonPressedText
         : m_bHover ? micro_theme()->m_pbrushButtonHoverText : micro_theme()->m_pbrushText);
      
      pgraphicscontext->set_font(micro_theme()->m_pnanographicsfont);
      
      pgraphicscontext->draw_text123(
         m_strText,
         rectangleText,
                                              e_draw_text_single_line,
                                     e_align_center);
//         micro_theme()->m_pbrushWindow,
//         micro_theme()->m_pbrushText,
//         micro_theme()->m_pwritetextfont);

   }


   void button::on_char(::i32 iChar)
   {

      if (iChar == '\r' || iChar == ' ')
      {

         ::pointer < ::micro::elemental > pelemental;

         pelemental = acme_windowing_window()->acme_user_interaction();

         if (pelemental)
         {

            pelemental->on_click(id(), nullptr);

         }

      }

   }


   bool button::is_keyboard_focusable()
   {

      return true;

   }


   //void micro_still::resize_to_fit()
   //{
   //
   //   auto pdevice = createø < ::nano::graphics::context >();
   //
   //   auto size = pdevice->get_text_extents(m_strText, m_pinterchange->m_pwritetextfont);
   //
   //   m_rectangle.right = m_rectangle.left + size.cx;
   //
   //   m_rectangle.bottom = m_rectangle.top + size.cy;
   //
   //}

} // namespace micro



