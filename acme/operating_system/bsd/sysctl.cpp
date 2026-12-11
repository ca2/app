// Create by camilo on 2024-09-02 20:12 <3ThomasBorregaardSorensen!!
#include "platform.h"

#if !defined(OPENBSD)
#if defined(OPENBSD)
#include <sys/types.h>
#endif
#include <sys/sysctl.h>
#endif

::file::path deduct_module_path_from_current_directory(const_char_pointer pszOptionalExecutableRelativePath = nullptr);


//https://stackoverflow.com/questions/1528298/get-path-of-executable
::file::path get_module_path()
{
	
   ::string strName;
	
#if !defined(OPENBSD)

   ::i32 mib[4]{0};
   
   size_t size = 0;
  
#if defined(NETBSD) || defined(__NetBSD__)
   mib[0] = CTL_KERN;
   
   mib[1] = KERN_PROC_ARGS;
   
   mib[2] = -1;
   
   mib[3] = KERN_PROC_PATHNAME;
#else
   mib[0] = CTL_KERN;
   
   mib[1] = KERN_PROC;
   
   mib[2] = KERN_PROC_PATHNAME;
   
   mib[3] = -1;
#endif
   
   ::i32 result = sysctl(mib, 4, nullptr, &size, nullptr, 0);
   
   if (-1 == result || size == 0)
   {
   
      return {};
   
   }
  
   auto p = strName.get_range_buffer(size);
   
   result = sysctl(mib, 4, p.m_begin, &size, nullptr, 0);

   if (-1 == result)
   {

      strName.release_buffer(0);

      return {};
   
   }

   while (size > 0 && p.m_begin[size - 1] == '\0')
   {

      size--;

   }

   strName.release_buffer(size);

   informationf("get_module_path: exe:%s", strName.c_str());

   if(strName.begins("/"))
   {

      return strName;

   }

#endif

   auto path = deduct_module_path_from_current_directory(strName);
   
   return path;

}

