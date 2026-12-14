#pragma once

#include "apex/platform/terminal_session.h"
#include "acme/parallelization/synchronous_lock.h"
#include "aura/graphics/draw2d/graphics.h"

namespace axis
{
   // Inline terminal pane for line-oriented commands. The host owns scrollback
   // and the view layout. Calls are serialized by the host's output lock.
   class terminal_widget : public ::apex::terminal_session
   {
   public:
      ::particle * m_pmutex = nullptr;
      ::procedure m_onOutput;
      bool m_bActive = false;
      ::string m_strInput;
      ::string m_strLine;
      ::string_array m_straCompleted;
      bool m_bCarriage = false;
      int m_escape = 0;
      ::collection::index m_scrollback = 0;

      void scroll(int lines, ::collection::index last)
      {
         m_scrollback = maximum(static_cast<::collection::index>(0),
            minimum(last, m_scrollback + lines));
      }

      bool send_input(const ::scoped_string & text)
      {
         if (!m_bActive || m_strInput.size() + text.size() > 4096)
            return false;
         m_strInput += text;
         return true;
      }

      ::string take_input() override
      {
         _synchronous_lock lock(m_pmutex);
         auto input = m_strInput;
         m_strInput.empty();
         return input;
      }

      void receive_output(const void * data, memsize size) override
      {
         {
            _synchronous_lock lock(m_pmutex);
            const auto bytes = static_cast<const char *>(data);
            for (memsize i = 0; i < size; ++i)
            {
               const unsigned char ch = bytes[i];
               if (m_escape)
               {
                  if (m_escape == 1)
                     m_escape = ch == '[' ? 2 : ch == ']' ? 3 : 0;
                  else if (m_escape == 2 && ch >= 0x40 && ch <= 0x7e)
                     m_escape = 0;
                  else if (m_escape == 3 && (ch == 7 || ch == 27))
                     m_escape = ch == 27 ? 4 : 0;
                  else if (m_escape == 4)
                     m_escape = ch == '\\' ? 0 : 3;
                  continue;
               }
               if (ch == 27) m_escape = 1;
               else if (ch == '\r') m_bCarriage = true;
               else if (ch == '\n')
               {
                  m_straCompleted.add(m_strLine);
                  m_strLine.empty();
                  m_bCarriage = false;
               }
               else if (ch >= 32 || ch == '\t')
               {
                  if (m_bCarriage) m_strLine.empty();
                  m_bCarriage = false;
                  m_strLine += static_cast<char>(ch);
               }
            }
         }
         if (m_onOutput) m_onOutput();
      }

      void draw_prompt(::draw2d::graphics * graphics, const ::i32_point & point) const
      {
         graphics->text_out(point, m_strLine + " \xe2\x96\x8c");
      }
   };
}
