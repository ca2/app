#pragma once

#include "apex/platform/terminal_session.h"
#include "acme/parallelization/synchronous_lock.h"
#include "aura/graphics/draw2d/graphics.h"
#include "aura/graphics/draw2d/brush.h"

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
      int m_wheelRemainder = 0;
      ::string m_strFontFamily;
      ::string m_strParameters;
      bool m_bParametersOverflow = false;

      struct colors
      {
         int foreground = -1;
         int background = -1;
      };

      colors m_colors;

      static int palette_color(int index)
      {
         constexpr int basic[] = {
            0x000000, 0x800000, 0x008000, 0x808000, 0x000080, 0x800080, 0x008080, 0xc0c0c0,
            0x808080, 0xff0000, 0x00ff00, 0xffff00, 0x0000ff, 0xff00ff, 0x00ffff, 0xffffff
         };
         if (index < 16)
            return basic[index];
         if (index >= 232)
            return (8 + (index - 232) * 10) * 0x010101;

         constexpr int levels[] = {0, 95, 135, 175, 215, 255};
         index -= 16;
         return (levels[index / 36] << 16) | (levels[index / 6 % 6] << 8) | levels[index % 6];
      }

      static void apply_sgr(colors & style, const char * first, const char * last)
      {
         for (auto p = first; p != last; ++p)
            if ((*p < '0' || *p > '9') && *p != ';')
               return;

         auto read_parameter = [&]()
         {
            int value = 0;
            while (first != last && *first != ';')
            {
               value = minimum(256, value * 10 + (*first - '0'));
               ++first;
            }
            if (first != last)
               ++first;
            return value;
         };

         do
         {
            const int code = read_parameter();
            if (code == 0) style = {};
            else if (code == 39) style.foreground = -1;
            else if (code == 49) style.background = -1;
            else if (code >= 30 && code <= 37) style.foreground = palette_color(code - 30);
            else if (code >= 40 && code <= 47) style.background = palette_color(code - 40);
            else if (code >= 90 && code <= 97) style.foreground = palette_color(code - 90 + 8);
            else if (code >= 100 && code <= 107) style.background = palette_color(code - 100 + 8);
            else if (code == 38 || code == 48)
            {
               if (first == last) break;
               const int mode = read_parameter();
               int rgb;
               if (mode == 2)
               {
                  if (first == last) break;
                  const int red = read_parameter();
                  if (first == last) break;
                  const int green = read_parameter();
                  if (first == last) break;
                  const int blue = read_parameter();
                  if ((red | green | blue) > 255) continue;
                  rgb = (red << 16) | (green << 8) | blue;
               }
               else if (mode == 5)
               {
                  if (first == last) break;
                  const int index = read_parameter();
                  if (index > 255) continue;
                  rgb = palette_color(index);
               }
               else
                  break;
               (code == 38 ? style.foreground : style.background) = rgb;
            }
         }
         while (first != last);
      }

      void begin_line()
      {
         m_strLine.empty();
         for (const int code : {38, 48})
         {
            const int rgb = code == 38 ? m_colors.foreground : m_colors.background;
            if (rgb < 0) continue;
            ::string sequence;
            sequence.formatf("\x1b[%d;2;%d;%d;%dm", code, rgb >> 16, (rgb >> 8) & 255, rgb & 255);
            m_strLine += sequence;
         }
      }

      void reset_output()
      {
         m_colors = {};
         m_strLine.empty();
         m_strParameters.empty();
         m_straCompleted.erase_all();
         m_escape = 0;
         m_bParametersOverflow = false;
         m_bCarriage = false;
      }

      static bool is_column_move(char command)
      {
         return command == 'C' || command == 'a' || command == 'D'
            || command == 'G' || command == '`' || command == 'H' || command == 'f';
      }

      static int cursor_column(int column, char command, const char * first, const char * last)
      {
         for (auto p = first; p != last; ++p)
            if ((*p < '0' || *p > '9') && *p != ';')
               return column;

         // CUP and HVP contain a row followed by a column. Scrollback owns
         // the rows, so only apply the column component to the current line.
         if (command == 'H' || command == 'f')
         {
            while (first != last && *first != ';') ++first;
            if (first != last) ++first;
         }

         constexpr int maxColumn = 32767;
         int count = 0;
         while (first != last && *first != ';')
         {
            count = minimum(maxColumn, count * 10 + (*first - '0'));
            ++first;
         }
         count = maximum(1, count);
         if (command == 'C' || command == 'a')
            return minimum(maxColumn, column + count);
         if (command == 'D')
            return maximum(0, column - count);
         return count - 1;
      }

      static int text_columns(const ::string & text)
      {
         int columns = 0;
         for (auto p = text.c_str(), end = p + text.size(); p != end; ++p)
            if ((static_cast<unsigned char>(*p) & 0xc0) != 0x80)
               ++columns;
         return columns;
      }

      template < typename RUN, typename MOVE >
      static void for_each_run(const ::string & line, RUN run, MOVE move)
      {
         colors style;
         auto start = line.c_str();
         const auto end = start + line.size();
         auto cursor = start;
         while (cursor != end)
         {
            if (*cursor != '\x1b' || cursor + 1 == end || cursor[1] != '[')
            {
               ++cursor;
               continue;
            }
            const auto parameters = cursor + 2;
            auto final = parameters;
            while (final != end && (*final < 0x40 || *final > 0x7e))
               ++final;
            if (cursor != start)
               run(::string(start, cursor - start), style);
            if (final == end)
               return;
            if (*final == 'm')
               apply_sgr(style, parameters, final);
            else if (is_column_move(*final))
               move(*final, parameters, final);
            start = cursor = final + 1;
         }
         if (start != end)
            run(::string(start, end - start), style);
      }

      static ::string plain_text(const ::string & line)
      {
         if (!line.contains("\x1b["))
            return line;
         ::string text;
         int column = 0;
         int written = 0;
         for_each_run(line, [&](const ::string & run, const colors &)
         {
            for (; written < column; ++written)
               text += ' ';
            text += run;
            const int width = text_columns(run);
            column += width;
            written += width;
         }, [&](char command, const char * first, const char * last)
         {
            column = cursor_column(column, command, first, last);
         });
         return text;
      }

      static void draw_line(::draw2d::graphics * graphics, const ::i32_point & point,
         const ::string & line, const ::color::color & defaultColor, int alpha, double rowHeight)
      {
         auto brush = graphics->createø < ::draw2d::brush >();
         if (!line.contains("\x1b["))
         {
            brush->create_solid(defaultColor);
            graphics->set(brush);
            graphics->text_out(point, line);
            return;
         }

         auto x = static_cast<double>(point.x);
         const auto cellWidth = graphics->get_text_extent("M").cx;
         int column = 0;
         auto color = [alpha](int rgb)
         {
            return argb(alpha, rgb >> 16, (rgb >> 8) & 255, rgb & 255);
         };
         for_each_run(line, [&](const ::string & text, const colors & style)
         {
            // The image renderer uses half blocks as two pixels in a single cell.
            // Paint the cell directly so glyph bearings cannot leave gaps in the image.
            const bool upperHalf = style.foreground >= 0 && text == "\xe2\x96\x80";
            const bool lowerHalf = style.foreground >= 0 && text == "\xe2\x96\x84";
            auto end = text.c_str();
            const auto last = end + text.size();
            while (end != last && *end == ' ') ++end;
            const auto width = upperHalf || lowerHalf ? cellWidth
               : end == last ? static_cast<double>(text.size()) * cellWidth
               : graphics->get_text_extent(text).cx;
            if (style.background >= 0)
               graphics->fill_rectangle(::f64_rectangle(x, point.y, x + width, point.y + rowHeight),
                  color(style.background));
            if (upperHalf || lowerHalf)
            {
               const auto middle = point.y + rowHeight / 2;
               graphics->fill_rectangle(::f64_rectangle(x, upperHalf ? point.y : middle,
                  x + width, upperHalf ? middle : point.y + rowHeight), color(style.foreground));
            }
            else
            {
               brush->create_solid(style.foreground < 0 ? defaultColor : color(style.foreground));
               graphics->set(brush);
               graphics->text_out(x, point.y, text);
            }
            x += width;
            if (cellWidth > 0)
               column = static_cast<int>((x - point.x) / cellWidth + 0.5);
         }, [&](char command, const char * first, const char * last)
         {
            column = cursor_column(column, command, first, last);
            x = point.x + column * cellWidth;
         });
      }

      void scroll_wheel(int delta, ::collection::index last)
      {
         m_wheelRemainder += delta;
         const int steps = m_wheelRemainder / 120;
         m_wheelRemainder %= 120;
         scroll(steps * 3, last);
      }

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
                  {
                     m_escape = ch == '[' ? 2 : ch == ']' ? 3 : 0;
                     m_strParameters.empty();
                     m_bParametersOverflow = false;
                  }
                  else if (m_escape == 2)
                  {
                     if (ch == 27)
                        m_escape = 1;
                     else if (ch >= 0x40 && ch <= 0x7e)
                     {
                        if (ch == 'm' && !m_bParametersOverflow)
                        {
                           const auto parameters = m_strParameters.c_str();
                           apply_sgr(m_colors, parameters, parameters + m_strParameters.size());
                           if (!m_bCarriage)
                              m_strLine += "\x1b[" + m_strParameters + "m";
                        }
                        else if (is_column_move(ch) && !m_bParametersOverflow)
                        {
                           if (m_bCarriage)
                           {
                              begin_line();
                              m_bCarriage = false;
                           }
                           m_strLine += "\x1b[" + m_strParameters;
                           m_strLine += static_cast<char>(ch);
                        }
                        m_escape = 0;
                     }
                     else if (m_strParameters.size() < 128)
                        m_strParameters += static_cast<char>(ch);
                     else
                        m_bParametersOverflow = true;
                  }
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
                  begin_line();
                  m_bCarriage = false;
               }
               else if (ch >= 32 || ch == '\t')
               {
                  if (m_bCarriage) begin_line();
                  m_bCarriage = false;
                  m_strLine += static_cast<char>(ch);
               }
            }
         }
         if (m_onOutput) m_onOutput();
      }

      void draw_prompt(::draw2d::graphics * graphics, const ::i32_point & point, double rowHeight) const
      {
         draw_line(graphics, point, m_strLine + "\x1b[0m \xe2\x96\x8c",
            argb(255, 89, 89, 89), 255, rowHeight);
      }
   };
}
