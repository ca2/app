// Created by camilo on 2024-05-06 11:06 <3ThomasBorregaardSørensen!!
#pragma once


enum enum_posix_shell : ::i32
{

   e_posix_shell_system_default,
   e_posix_shell_system_with_tool_shell,
#ifdef WINDOWS_DESKTOP
   e_posix_shell_git_bash,
   e_posix_shell_msys2,
   e_posix_shell_git_bash_with_tool_shell,
#endif

};



