#pragma once

#include "acme/platform/shell.h"

namespace apex
{
   // The runner owns process lifetime. The host supplies input and consumes
   // output on the worker thread while the platform drains the terminal.
   class terminal_session
   {
   public:
      virtual ~terminal_session() = default;
      virtual ::string take_input() = 0;
      virtual void receive_output(const void * data, memsize size) = 0;

      bool run(::acme::shell & shell, const ::scoped_string & command,
         const ::file::path & directory, const trace_function & trace, ::i32 & exitCode)
      {
         return shell.run_terminal_command(command, directory, trace,
            [this]() { return take_input(); },
            [this](auto, const void * data, memsize size) { receive_output(data, size); },
            exitCode);
      }
   };
}
