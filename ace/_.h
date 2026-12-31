//
// Created by camilo on 2026-12-28 21:57 <3ThomasBorregaardSørensen!! Mummi!! bilbo!!
//
#pragma once


#if defined(_WIN32) || defined(_WIN64)
#   define ACE_WINDOWS 1
#else
#   define ACE_POSIX 1
#endif

#if defined(__OpenBSD__) || defined(OPENBSD)
#   define ACE_OPENBSD 1
#elif defined(__FreeBSD__) || defined(FREEBSD)
#   define ACE_FREEBSD 1
#elif defined(__NetBSD__) || defined(NETBSD)
#   define ACE_NETBSD 1
#elif defined(__linux__) || defined(LINUX)
#   define ACE_LINUX 1
#elif defined(__APPLE__)
#   define ACE_MACOS 1
#endif
