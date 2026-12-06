//
// Created by camilo on 11/04-April/2022. 22:34 <3ThomasBorregaardSorensen!!
//
#include "platform.h"
#include "acme/constant/windowing2.h"
#include <sys/utsname.h>


#if defined(__BSD__)
#include <stdio.h>
#include <strings.h>
#endif


namespace windowing
{


   ::windowing::enum_operating_ambient g_eoperatingambient = ::windowing::e_operating_ambient_none;


   ::windowing::enum_operating_ambient calculate_edesktop()
   {

#if defined(__ANDROID__)

      printf_line("calculate_edesktop e_operating_ambient_android");

      return ::windowing::e_operating_ambient_android;

#elif defined(APPLE_IOS)

      printf_line("calculate_edesktop e_operating_ambient_ios");

      return ::windowing::e_operating_ambient_ios;

#elif defined(MACOS)

      printf_line("calculate_edesktop e_operating_ambient_macos");

      return ::windowing::e_operating_ambient_macos;
      
#else

      const_char_pointer pszDesktop = getenv("XDG_CURRENT_DESKTOP");

      printf_line("XDG_CURRENT_DESKTOP %s", pszDesktop);

      string strDesktop(pszDesktop);

      if (strDesktop.is_empty())
      {

         const_char_pointer pszSystemAmbient = getenv("__SYSTEM_AMBIENT");

         if (pszSystemAmbient && *pszSystemAmbient)
         {

            printf_line("__SYSTEM_AMBIENT %s", pszSystemAmbient);

            strDesktop = pszSystemAmbient;

         }

      }

      if (strDesktop.case_insensitive_order("kde") == 0)
      {

         printf_line("calculate_edesktop e_operating_ambient_kde");

         return ::windowing::e_operating_ambient_kde;
         
      }
      else if (strDesktop.case_insensitive_order("gnome") == 0)
      {

         printf_line("calculate_edesktop e_operating_ambient_gnome");

         return ::windowing::e_operating_ambient_gnome;
         
      }
      else if (strDesktop.case_insensitive_order("lxde") == 0)
      {

         printf_line("calculate_edesktop e_operating_ambient_lxde");

         return ::windowing::e_operating_ambient_lxde;
         
      }
      else if (strDesktop.case_insensitive_order("mate") == 0)
      {

         printf_line("calculate_edesktop e_operating_ambient_mate");

         return ::windowing::e_operating_ambient_mate;
         
      }
      else if (strDesktop.case_insensitive_begins("lxqt:")
         || strDesktop.case_insensitive_ends(":lxqt")
         || strDesktop.case_insensitive_contains(":lxqt:")
         || strDesktop.case_insensitive_equals("lxqt"))
      {

         printf_line("calculate_edesktop e_operating_ambient_lxqt");

         return ::windowing::e_operating_ambient_lxqt;

      }
      else if (strDesktop.case_insensitive_order("xfce") == 0)
      {

         printf_line("calculate_edesktop e_operating_ambient_xfce");

         return ::windowing::e_operating_ambient_xfce;

      }
      else if (strDesktop.case_insensitive_order("unity") == 0)
      {

         printf_line("calculate_edesktop e_operating_ambient_unity_gnome");

         return ::windowing::e_operating_ambient_unity;
         
      }
      else if (strDesktop.case_insensitive_contains("labwc"))
      {

         printf_line("calculate_edesktop e_operating_ambient_labwc");

         return ::windowing::e_operating_ambient_labwc;
         
      }

      // // utsname name;

      // // memory_set(&name, 0, sizeof(utsname));

      // // uname(&name);

      // if(scopedstrDesktop != nullptr)
      // {

      //    if(strcasecmp(scopedstrDesktop, "Unity") == 0)
      //    {

      //       return ::windowing::e_operating_ambient_unity_gnome;

      //    }

      // }

      else if (file_exists("/usr/bin/plasmashell")
         || file_exists("/usr/local/bin/plasmashell")
         || file_exists("/usr/pkg/bin/plasmashell"))
      {

         printf_line("calculate_edesktop e_operating_ambient_kde (plasmashell)");

         return ::windowing::e_operating_ambient_kde;

      }
      else if (is_directory("/etc/xdg/lubuntu"))
      {

         printf_line("calculate_edesktop e_operating_ambient_lxde");

         return ::windowing::e_operating_ambient_lxde;
         
      }
      else if (file_exists("/usr/bin/xfconf-query") || file_exists("/usr/pkg/bin/xfconf-query") || file_exists("/usr/local/bin/xfconf-query"))
      {

         printf_line("calculate_edesktop e_operating_ambient_xfce (2)");

         return ::windowing::e_operating_ambient_xfce;
         
      }
      else if (file_exists("/usr/bin/cinnamon"))
      {

         printf_line("calculate_edesktop e_operating_ambient_cinnamon");

         return ::windowing::e_operating_ambient_cinnamon;
         
      }
      else if (file_exists("/usr/bin/mate-about"))
      {

         printf_line("calculate_edesktop e_operating_ambient_mate");

         return ::windowing::e_operating_ambient_mate;
         
      }
      else if (file_exists("/usr/bin/unity"))
      {

         printf_line("calculate_edesktop e_operating_ambient_unity_gnome");

         return ::windowing::e_operating_ambient_unity;
         
      }
      else if (strDesktop.case_insensitive_order("ubuntu:gnome") == 0)
      {

         printf_line("calculate_edesktop e_operating_ambient_ubuntu_gnome");

         return ::windowing::e_operating_ambient_unity;
         
      }
      else if (strDesktop.case_insensitive_order("gnome") == 0)
      {

         printf_line("calculate_edesktop e_operating_ambient_gnome");

         return ::windowing::e_operating_ambient_gnome;
         
      }
      else
      {
#if defined(HAS_KDE6) || defined(HAS_KDE5)
         printf_line("calculate_edesktop Fallback to e_operating_ambient_kde");

         return ::windowing::e_operating_ambient_kde;
#elif defined(HAS_LXQ2) || defined(HAS_LXQ1)
         printf_line("calculate_edesktop Fallback to e_operating_ambient_lxqt");

         return ::windowing::e_operating_ambient_lxqt;
#else
         printf_line("calculate_edesktop Fallback to e_operating_ambient_gnome");

         return ::windowing::e_operating_ambient_gnome;
#endif
      }
      
#endif
      
   }


   ::windowing::enum_operating_ambient get_eoperating_ambient()
   {

      if (g_eoperatingambient == ::windowing::e_operating_ambient_none)
      {

         g_eoperatingambient = calculate_edesktop();
      }

      return g_eoperatingambient;
   }
   
   
} // namespace windowing
