// Note: intentionally avoids ca2 headers so FreeBSD <sys/user.h> (struct user / struct file)
// does not collide with ca2 namespaces ::user and ::file.
#include <sys/types.h>
#include <sys/sysctl.h>
#include <sys/user.h>
#include <unistd.h>
#include <errno.h>

int gdb_check();


int __node_is_debugger_attached()
{

   return gdb_check();

}



/*
::i32 gdb_check()
{
  ::i32 pid = fork();
  ::i32 status;
  ::i32 res;

  if (pid == -1)
    {
      fprintf(stderr, "fork");
      return -1;
    }

  if (pid == 0)
    {
      ::i32 ppid = getppid();

      // Child
      if (ptrace(PTRACE_ATTACH, ppid, nullptr, nullptr) == 0)
        {
          // Wait for the parent to stop and continue it
          waitpid(ppid, nullptr, 0);
          ptrace(PTRACE_CONT, nullptr, nullptr);

          // Detach
          ptrace(PTRACE_DETACH, getppid(), nullptr, nullptr);

          // We were the tracers, so gdb is not present
          res = 0;
        }
      else
        {
  // Trace failed so gdb is present
          res = 1;
        }
      exit(res);
    }
  else
    {
      waitpid(pid, &status, 0);
      res = WEXITSTATUS(status);
    }
  return res;
}
*/

int
gdb_check(void)
{
   // PT_TRACE_ME changes process state and makes the desktop session its
   // tracer, causing signals (even SIGKILL) to freeze the process in
   // ptracestop (TX). Read the exported process flags via sysctl instead,
   // without logging here since the logger itself calls this function.
   const int saved_errno = errno;
   struct kinfo_proc process = {};
   int mib[] = { CTL_KERN, KERN_PROC, KERN_PROC_PID, (int)getpid() };
   size_t size = sizeof(process);
   const int result = sysctl(mib, 4, &process, &size, nullptr, 0);
   const bool traced = result == 0 && size == sizeof(process)
      && (process.ki_flag & P_TRACED) != 0;
   errno = saved_errno;
   return traced;
}



//
//  macos_debug.cpp
//  acme
//
//  Created by Camilo Sasuke Thomas Borregaard Soerensen on 2013-09-17.
//
//

//
//  macos_debug.cpp
//  ca
//
//  Created by Lion User on 26/05/2012.
//  Copyright (c) 2012 ca2 Desenvolvimento de Sofware Ltda. All rights reserved.
//








//::u32
//WINAPI
//FormatMessage(
//::u32 dwFlags,
//const void * pSource,
//
//::u32 dwMessageId,
//::u32 dwLanguageId,
//char_pointer pBuffer,
//
//::u32 nSize,
//va_list *Arguments
//)
//{
//
//
//   return 0;
//
//
//}


// void output_debug_string(const scoped_string & scopedstrFormat)
// {

//    //if(::acme::g_bOutputDebugString)
//    {

// //      if(scopedstrFormat == "font_list")
// //      {
// //
// //         output_debug_string("a");
// //
// //      }

//       auto pszBegin = scopedstrFormat.m_begin;

//       auto pszEnd = scopedstrFormat.m_end;

//       fwrite(pszBegin, 1, scopedstrFormat.size(), stdout);

//       //fflush(stdout);

//    }

// }


// void output_debug_string(const ::wide_character * pOutputString)
// {

//    //if(::acme::g_bOutputDebugString)
//    {

//       output_debug_string(string(pOutputString));

//    }

// }




////CLASS_DECL_BERG extern fixed_alloc_array * g_pfixedallocaWstring;
//
////CLASS_DECL_BERG fixed_alloc_array * new_wstring_manager();
//
//void CLASS_DECL_ACME __cdecl _ca2_purecall()
//{
//    throw ::exception(::exception());
//}


//void __cdecl _null_se_translator(::u32 uiCode, EXCEPTION_POINTERS * ppointers);
//
//
//
//void __cdecl _null_se_translator(::u32 uiCode, EXCEPTION_POINTERS * ppointers)
//{
//   __UNREFERENCED_PARAMETER(uiCode);
//   __UNREFERENCED_PARAMETER(ppointers);
//}

//
//
//void output_debug_string_flush()
//{
//
//   if (::platform::get()->m_bOutputDebugString)
//   {
//
//      fflush(stdout);
//
//   }
//
//}
//
//
//

