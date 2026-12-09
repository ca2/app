#include "platform.h"
//#include "acme/platform/static_start.h"
//#include "acme/platform/static_start_internal.h"
#include "acme/platform/acme.h"

#include "acme/operating_system/ansi/_pthread.h"
#undef USE_MISC



//#include <stdbool.h>
#include <sys/types.h>
#include <sys/sysctl.h>
#include <unistd.h>
#include <errno.h>
#include <stdio.h>

#ifndef PS_TRACED
#define PS_TRACED 0x00000200
#endif

::i32 gdb_check();


::i32 __node_is_debugger_attached()
{

   return gdb_check();

}



::i32
gdb_check(void)
{
   // PT_TRACE_ME changes process state and makes the parent process its
   // tracer, causing the process to stop (TX+) on the first signal (e.g. SIGCHLD).
   // Read the exported process flags instead, without logging here:
   // the logger itself calls this function.
   const int saved_errno = errno;
   struct kinfo_proc process = {};
   int mib[] = { CTL_KERN, KERN_PROC, KERN_PROC_PID, (int)getpid(),
                 (int)sizeof(process), 1 };
   size_t size = sizeof(process);
   const int result = sysctl(mib, 6, &process, &size, nullptr, 0);
   const bool traced = result == 0 && size == sizeof(process)
      && (process.p_psflags & PS_TRACED) != 0;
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

//       if(scopedstrFormat == "font_list")
//       {

//          output_debug_string("a");

//       }

//       printf("%s", ::string(scopedstrFormat).c_str());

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



// void output_debug_string_flush()
// {

//    if (::platform::get()->m_bOutputDebugString)
//    {

//       fflush(stdout);

//    }

// }




