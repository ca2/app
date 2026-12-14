// Created by camilo 2024-03-07 18:41 <3ThomasBorregaardSoresen!!
#include "platform.h"
#include "shell.h"
#include "acme/constant/posix_shell.h"
#include "acme/exception/interface_only.h"
#include "acme/exception/status.h"
#include "acme/filesystem/filesystem/directory_system.h"
#include "acme/platform/node.h"


namespace acme
{

   shell::shell()
   {

      m_pshellComposite = this;

   }


   shell::~shell()
   {


   }


   void shell::prepare_argc_argv(::i32& argc, char_pointer * argv, char_pointer cmd_line)
   {

      char_pointer pPtr = nullptr;

      char_pointer p;

      char_pointer psz = cmd_line;

      enum enum_state
      {

         e_state_initial,

         state_quote,

         state_non_space,

      };

      enum_state e = e_state_initial;

      ::i8 quote = '\0';

      while (psz != nullptr && *psz != '\0')
      {

         if (e == e_state_initial)
         {

            if (*psz == ' ')
            {

               psz = (char_pointer ) unicode_next(psz);

            }
            else if (*psz == '\"')
            {

               quote = '\"';

               psz = (char_pointer ) unicode_next(psz);

               argv[argc++] = (char_pointer )psz;

               e = state_quote;

            }
            else if (*psz == '\'')
            {

               quote = '\'';

               psz = (char_pointer ) unicode_next(psz);

               argv[argc++] = (char_pointer )psz;

               e = state_quote;

            }
            else
            {

               argv[argc++] = (char_pointer )psz;

               psz = (char_pointer ) unicode_next(psz);

               e = state_non_space;

            }

         }
         else if (e == state_quote)
         {

            if (*psz == '\\')
            {

               memory_transfer(psz, psz + 1, ansi_len(psz));

               psz = (char_pointer ) unicode_next(psz);

            }
            else if (*psz == quote)
            {

               p = (char_pointer ) unicode_next(psz);

               *psz = '\0';

               psz = p;

               e = e_state_initial;

            }
            else
            {

               psz = (char_pointer ) unicode_next(psz);

            }

         }
         else
         {

            if (*psz == ' ')
            {

               p = (char_pointer ) unicode_next(psz);

               *psz = '\0';

               psz = p;

               e = e_state_initial;

            }
            else
            {

               psz = (char_pointer ) unicode_next(psz);

            }

         }

      }

      argv[argc] = nullptr;

   }


   ::i32 shell::command_system(const ::scoped_string& scopedstr, const class ::time& timeOut, const ::file::path& pathWorkingDirectory, ::e_display edisplay)
   {

      trace_function tracefunction = std_inline_log();

      tracefunction.set_timeout(timeOut);

      return command_system(scopedstr, tracefunction, pathWorkingDirectory, edisplay);

   }


   bool shell::is_executable_in_path(const ::scoped_string& scopedstr)
   {

      return m_pshellComposite->is_executable_in_path(scopedstr);

   }


   ::string shell::get_output(const ::scoped_string& scopedstr, const class ::time& timeOut)
   {

      status_pointer <::string> pstring;

      construct_newø(pstring);

      trace_function tracefunction = [pstring](enum_trace_level eTraceLevel, const scoped_string& str, bool bCarriage)
         {

            pstring->m_payload += str + (bCarriage ? "\r" : "\n");

         };

      tracefunction.set_timeout(timeOut);

      auto iExitCode = command_system(scopedstr, tracefunction);

      if (iExitCode != 0)
      {

         throw ::exception(error_failed);

      }

      return pstring->m_payload;

   }


   ::string shell::get_command_output(const ::scoped_string& scopedstr, const class ::time& timeOut, ::string * pstrError, ::i32 * piExitCode)
   {

      ::string strOutput;

      ::string strError;

      auto iExitCode = get_command_output(strOutput, strError, scopedstr, timeOut);

      if (piExitCode)
      {

         *piExitCode = iExitCode;

      }
      else if (iExitCode != 0)
      {

         throw ::exception(error_failed);

      }

      if (pstrError)
      {

         *pstrError = strError;

      }

      return strOutput;

   }


   ::memory shell::get_command_output_memory(const ::scoped_string& scopedstr, bool bInteractive, const class ::time& timeOut, ::memory * pmemoryError, ::i32 * piExitCode)
   {

      ::memory memoryOutput;

      ::memory memoryError;

      auto iExitCode = get_command_output_memory(memoryOutput, memoryError, scopedstr, bInteractive, timeOut);

      if (piExitCode)
      {

         *piExitCode = iExitCode;

      }
      else if (iExitCode != 0)
      {

         throw ::exception(error_failed);

      }

      if (pmemoryError)
      {

         *pmemoryError = memoryError;

      }

      return memoryOutput;

   }


   ::i32 shell::get_command_output(::string& strOutput, ::string & strError, const ::scoped_string& scopedstr, const class ::time& timeOut)
   {

      status_pointer <::string> pstringOutput;

      construct_newø(pstringOutput);

      status_pointer <::string> pstringError;

      construct_newø(pstringError);

      trace_function tracefunction = [pstringOutput, pstringError](enum_trace_level etracelevel, const scoped_string& str, bool bCarriage)
         {

            if (etracelevel == e_trace_level_information)
            {

               pstringOutput->m_payload += str + (bCarriage ? "\r":"\n");

            }
            else
            {

               pstringError->m_payload += str + (bCarriage ? "\r":"\n");

            }

         };

      tracefunction.set_timeout(timeOut);

      auto iExitCode = command(scopedstr, tracefunction);

      strOutput = pstringOutput->m_payload;

      strError = pstringError->m_payload;

      return iExitCode;

   }


   ::i32 shell::get_command_output_memory(::memory& memoryOutput, ::memory & memoryError, const ::scoped_string& scopedstr, bool bInteractive, const class ::time& timeOut)
   {

      auto pmemoryOutput = ::as_pointer(&memoryOutput);

      auto pmemoryError = ::as_pointer(&memoryError);

      memory_dump_function memorydumpfunction = [pmemoryOutput, pmemoryError](enum_trace_level etracelevel, const void * p, memsize s)
      {

         if (etracelevel == e_trace_level_information)
         {

            pmemoryOutput->append(p, s);

         }
         else
         {

            pmemoryError->append(p, s);

         }

      };

      memorydumpfunction.set_timeout(timeOut);

      auto iExitCode = command_memory(scopedstr, bInteractive, memorydumpfunction);

      return iExitCode;

   }


   ::string shell::get_posix_shell_command_output(const ::scoped_string& scopedstr, enum_posix_shell eposixshell, ::string * pstrError, ::i32 * piExitCode,  const class ::time& timeOut)
   {

      ::string strOutput;

      ::string strError;

      auto iExitCode = get_posix_shell_command_output(strOutput, strError, scopedstr, eposixshell, timeOut);

      if (piExitCode)
      {
         
         *piExitCode = iExitCode;

      }
      else if (iExitCode != 0)
      {

         throw ::exception(error_failed);

      }

      if (pstrError)
      {

         *pstrError = strError;

      }

      return strOutput;

   }


   ::i32 shell::get_posix_shell_command_output(::string& strOutput, ::string & strError, const ::scoped_string& scopedstr, enum_posix_shell eposixshell, const class ::time& timeOut)
   {

      status_pointer <::string> pstringOut;

      construct_newø(pstringOut);

      status_pointer <::string> pstringErr;

      construct_newø(pstringErr);

      trace_function tracefunction = [pstringOut, pstringErr]
      (enum_trace_level etracelevel, const scoped_string& str, bool bCarriage)
         {

         if (etracelevel == e_trace_level_information)
         {

            pstringOut->m_payload += str + (bCarriage ? "\r":"\n" );

         }
         else
         {

            pstringErr->m_payload += str + (bCarriage ? "\r":"\n" );

         }

         };

      tracefunction.set_timeout(timeOut);

      auto iExitCode = posix_shell_command(scopedstr, eposixshell, tracefunction);

      strOutput = pstringOut->m_payload;

      strError = pstringErr->m_payload;

      return iExitCode;

   }


   ::i32 shell::command(const ::scoped_string& scopedstr, const trace_function& tracefunction)
   {

      return command_system(scopedstr, tracefunction);

   }


   ::i32 shell::command_memory(const ::scoped_string& scopedstr, bool bInteractive, const memory_dump_function& memorydumpfunction)
   {

      return command_system_memory(scopedstr, bInteractive, memorydumpfunction);

   }


   bool shell::run_terminal_command(const ::scoped_string & command, const ::file::path & directory,
      const trace_function & trace, const ::function < ::string() > & input,
      const memory_dump_function & output, ::i32 & exitCode)
   {
      return m_pshellComposite && m_pshellComposite != this
         && m_pshellComposite->run_terminal_command(command, directory, trace, input, output, exitCode);
   }


   ::i32 shell::command_system(const ::scoped_string& scopedstr, const trace_function& tracefunction, const ::file::path& pathWorkingDirectory, ::e_display edisplay)
   {

      return m_pshellComposite->command_system(scopedstr, tracefunction, pathWorkingDirectory, edisplay);

   }


   ::i32 shell::command_system_memory(const ::scoped_string& scopedstr, bool bInteractive, const memory_dump_function & memorydumpfunction, const ::file::path& pathWorkingDirectory, ::e_display edisplay)
   {

      return m_pshellComposite->command_system_memory(scopedstr, bInteractive, memorydumpfunction, pathWorkingDirectory, edisplay);

   }


   ::i32 shell::pty2(const ::string_array_base& straCommands)
   {
      return m_pshellComposite->pty2(straCommands);
   }


   // ::i32 shell::interactive_command_system(const ::scoped_string& scopedstrPrompt, const ::scoped_string& scopedstrCommand, const trace_function& tracefunction, const ::file::path& pathWorkingDirectory, ::e_display edisplay)
   // {
   //
   //    return m_pshellComposite->interactive_command_system(scopedstrPrompt, scopedstrCommand, tracefunction, pathWorkingDirectory, edisplay);
   //
   // }
   //
   // ::i32 shell::interactive_command_system_memory(const ::scoped_string& scopedstrPrompt, const ::scoped_string& scopedstrCommand, const memory_dump_function& memorydumpfunction, const ::file::path& pathWorkingDirectory, ::e_display edisplay)
   // {
   //
   //    return m_pshellComposite->interactive_command_system_memory(scopedstrPrompt, scopedstrCommand, memorydumpfunction, pathWorkingDirectory, edisplay);
   //
   // }


   //void shell::open_terminal_and_run(const ::scoped_string& scopedstr)
   //{

   //   this->command_system(scopedstr, ::std_inline_log());

   //}


   void shell::launch_command_system(const ::scoped_string& scopedstr, const ::file::path& pathWorkingDirectory, ::e_display edisplay)
   {

      throw ::interface_only();

   }



   bool shell::has_command(const ::scoped_string& scopedstrCommand)
   {

      throw ::interface_only();

      //return has_posix_shell_command(scopedstrCommand, eposix);

      return false;

   }


   bool shell::has_posix_shell_command(const ::scoped_string& scopedstrCommand, enum_posix_shell eposixshell)
   {

      try
      {

         ::string strCommand;

         strCommand.formatf("command -v %s", scopedstrCommand.as_string().c_str());

         ::string strOut;

         ::string strErr;

         auto iExitCode = get_posix_shell_command_output(strOut, strErr, strCommand, eposixshell, 1_min);

         return iExitCode == 0 || strOut.has_character();

      }
      catch (...)
      {

      }

      return false;

   }


   bool shell::posix_shell_protocol_begins_eat(enum_posix_shell& eposixshell, ::string& str)
   {

      if (str.case_insensitive_begins_eat("posix://"))
      {
         
#if defined(WINDOWS_DESKTOP)

         eposixshell = e_posix_shell_git_bash;
         
#else
         
         eposixshell = e_posix_shell_system_default;
         
#endif

         return true;

      }
#if defined(WINDOWS_DESKTOP)
      else if (str.case_insensitive_begins_eat("msys2://"))
      {

         eposixshell = e_posix_shell_msys2;

         return true;

      }
#endif
      else if (str.case_insensitive_begins_eat("tool-shell://"))
      {

#if defined(WINDOWS_DESKTOP)

         eposixshell = e_posix_shell_git_bash_with_tool_shell;

#else

         eposixshell = e_posix_shell_system_with_tool_shell;

#endif

         return true;

      }

      return false;

   }


   void shell::defer_install_posix_shell_command(const ::scoped_string& scopedstr, enum_posix_shell eposixshell, const trace_function& tracefunction)
   {

      ::i32 iTry = 0;

      ::string strOutput;

      for(; iTry < 3; iTry++)
      {

         if (has_posix_shell_command(scopedstr, eposixshell))
         {

            return;

         }

         if (iTry > 0)
         {

            ::string strLine;
            
            strLine.append_formatf("Retrying to install_posix_shell_command(\"%s\",...) Attempt no. %d...", scopedstr.as_string().c_str(), iTry + 2);

            tracefunction(e_trace_level_warning, strOutput, false);

         }

         install_posix_shell_command(scopedstr, eposixshell, tracefunction);

         preempt((iTry + 1) * 3_s);

      }

      ::string strMessage;

      strMessage.formatf("Failed to install command \"%s\" after %d attempts with output: \"%s\"",
         scopedstr.as_string().c_str(), iTry, strOutput.c_str());

      tracefunction(e_trace_level_error, strMessage, false);

      throw ::exception(error_failed, strMessage);

   }

   
   //bool shell::has_posix_shell_command(const ::scoped_string& scopedstr, enum_posix_shell eposixshell)
   //{

   //   throw ::interface_only();

   //   return false;

   //}

   
   void shell::install_posix_shell_command(const ::scoped_string& scopedstr, enum_posix_shell eposixshell, const ::trace_function & tracefunction)
   {

      throw ::interface_only();

   }


   ::string shell::posix_shell_command_install_package(const ::scoped_string& scopedstr, enum_posix_shell eposixshell)
   {

      return scopedstr;

   }


   ::i32 shell::synchronous_posix_terminal(const ::scoped_string& scopedstrCommand, enum_posix_shell eposixshell, const trace_function& tracefunction)
   {

      throw interface_only();

      return -1;

   }


   ::i32 shell::posix_shell_command(const ::scoped_string& scopedstrCommand, enum_posix_shell eposixshell, const trace_function& tracefunction)
   {
      
      if(m_pshellComposite != this)
      {
       
         return m_pshellComposite->posix_shell_command(scopedstrCommand, eposixshell, tracefunction);
         
      }

      try
      {

         string strEscaped = scopedstrCommand;

         ::string strCommand;

         information("Current Directory: {}", directory_system()->current());
         information("{}", strEscaped);

#ifdef WINDOWS_DESKTOP

         if (eposixshell == e_posix_shell_msys2)
         {

            strCommand = "\"C:\\msys64\\usr\\bin\\bash.exe\" -l -c \'" + strEscaped + "\'";

         }
         else
         {

            strCommand = "\"C:\\Program Files\\Git\\bin\\bash.exe\" -l -c \"" + strEscaped + "\"";

         }

#else

         strCommand = strEscaped;

#endif 

         auto iExitCode = this->command_system(strCommand, tracefunction);

         ///command_system("cmd.exe -c \"C:\\msys64\\msys2_shell.cmd\" \"" + strEscaped + "\"");

         return iExitCode;

      }
      catch (...)
      {

      }

      return -1;

   }


   ::i32 shell::posix_shell_command_memory(const ::scoped_string& scopedstrCommand, bool bInteractive, enum_posix_shell eposixshell, const memory_dump_function& memorydumpfunction)
   {

      if(m_pshellComposite != this)
      {

         return m_pshellComposite->posix_shell_command_memory(scopedstrCommand, bInteractive, eposixshell, memorydumpfunction);

      }

      try
      {

         string strEscaped = scopedstrCommand;

         ::string strCommand;

         information("Current Directory: {}", directory_system()->current());
         information("{}", strEscaped);

#ifdef WINDOWS_DESKTOP

         if (eposixshell == e_posix_shell_msys2)
         {

            strCommand = "\"C:\\msys64\\usr\\bin\\bash.exe\" -l -c \'" + strEscaped + "\'";

         }
         else
         {

            strCommand = "\"C:\\Program Files\\Git\\bin\\bash.exe\" -l -c \"" + strEscaped + "\"";

         }

#else

         strCommand = strEscaped;

#endif

         auto iExitCode = this->command_system_memory(strCommand, bInteractive, memorydumpfunction);

         ///command_system("cmd.exe -c \"C:\\msys64\\msys2_shell.cmd\" \"" + strEscaped + "\"");

         return iExitCode;

      }
      catch (...)
      {

      }

      return -1;

   }


//    ::i32 shell::interactive_posix_shell(const ::scoped_string& scopedstrCommand, enum_posix_shell eposixshell)
//    {
//
//       if (m_pshellComposite != this)
//       {
//
//          return m_pshellComposite->interactive_posix_shell(scopedstrCommand, eposixshell);
//
//       }
//
//       try
//       {
//
//          //string strEscaped = scopedstrCommand;
//
//          ::string strPrompt;
//          ::string strCommand = scopedstrCommand;
//          ////if (m_bInteractive)
//          //{
//
//          //   strCommand = "bash --noprofile --norc -i -c ";
//          //   strCommand += scopedstrCommand;
//          //   strCommand += "; echo __END_OF_COMMAND:$?__\n";
//
//          //}
//
//          information("Current Directory: {}", directory_system()->current());
//          //information("{}", scopedstrCommand);
//
// #ifdef WINDOWS_DESKTOP
//
//          if (eposixshell == e_posix_shell_msys2)
//          {
//
//             //strPrompt = "\"C:\\msys64\\usr\\bin\\bash.exe\" --noprofile --norc -i -c ";
//             //strPrompt = "\"C:\\msys64\\usr\\bin\\bash.exe\" -i -l";
//             strPrompt = "\"C:\\msys64\\usr\\bin\\bash.exe\" --noprofile --norc -i";
//
//          }
//          else
//          {
//
//             //strPrompt = "\"C:\\Program Files\\Git\\bin\\bash.exe\" -i -l";
//             strPrompt = "\"C:\\Program Files\\Git\\bin\\bash.exe\" --noprofile --norc -i";
//
//          }
//
// #else
//
//          //strCommand = strEscaped;
//
// #endif
//
//          //::string strCommand;
// //if (m_bInteractive)
//          //{
//
//          //   strPrompt += "\"";
//          //   strPrompt += scopedstrCommand;
//          //   strPrompt += "; echo __END_OF_COMMAND:$?__\"";
//
//          //}
//
//
//
//          auto iExitCode = this->interactive_command_system_memory(strPrompt, strCommand, std_inline_memory_dump(), {}, e_display_none);
//
//          ///command_system("cmd.exe -c \"C:\\msys64\\msys2_shell.cmd\" \"" + strEscaped + "\"");
//
//          return iExitCode;
//
//       }
//       catch (...)
//       {
//
//       }
//
//       return -1;
//
//    }
//
//    //::string shell::posix_shell_command_string(const ::scoped_string& scopedstrCommand, enum_posix_shell eposixshell)
//    //{
//
//    //   ::string strLog;
//
//    //   auto iExitCode = posix_shell_command(scopedstrCommand, eposixshell, [&strLog](auto etracelevel, auto str, bool bCarriage)
//    //      {
//
//    //         strLog += ::string(str) + (bCarriage? "\r":"\n");
//
//    //      });
//
//    //   return strLog;
//
//    //}


#ifdef WINDOWS_DESKTOP


   ::file::path shell::_get_power_shell_path()
   {

      throw interface_only();

      return {};

   }


   ::file::path shell::_get_cmd_path()
   {

      throw interface_only();

      return {};

   }


   //::i32 shell::_msys2_shell_command_output(::string& strOutput, const ::scoped_string& scopedstr, const class ::time& timeOut)
   //{

   //   status_pointer <::string> pstring;

   //   construct_newø(pstring);

   //   trace_function tracefunction = [pstring](enum_trace_level eTraceLevel, const scoped_string& str, bool bCarriage)
   //      {

   //         pstring->m_payload += str + (bCarriage ? "\r" : "\n");

   //      };

   //   tracefunction.m_timeTimeout = timeOut;

   //   auto iExitCode = posix_shell_command(scopedstr, eposixshell, tracefunction);

   //   strOutput = pstring->m_payload;

   //   return iExitCode;

   //}


#endif

   void shell::launch_process(const ::scoped_string & scopedstr)
   {
      
      
   }
   
} // namespace acme



