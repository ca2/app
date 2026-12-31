cmake_minimum_required(VERSION 3.16)
project(ace CXX)


list(APPEND ace_source
   _.h
   ace.h
   ace.cpp
)

set(ACE_HAS_OS_BACKEND FALSE)

if(OPENBSD OR CMAKE_SYSTEM_NAME STREQUAL "OpenBSD")
   list(APPEND ace_source openbsd.cpp)
   set(ACE_HAS_OS_BACKEND TRUE)
endif()

add_library(static_${PROJECT_NAME} STATIC ${ace_source})

target_include_directories(static_${PROJECT_NAME} PUBLIC
   ${CMAKE_CURRENT_SOURCE_DIR}/..
)

if(ACE_HAS_OS_BACKEND)
   target_compile_definitions(static_${PROJECT_NAME} PRIVATE ACE_HAS_OS_BACKEND=1)
endif()

# Emit per-function / per-data sections and avoid exceptions/RTTI so linkers
# can dead-strip every unused symbol from tiny bootstrap executables.
if(MSVC)
   target_compile_options(static_${PROJECT_NAME} PRIVATE
      /Gy
      /Gw
      /GR-
      $<$<NOT:$<CONFIG:Debug>>:/O1>
   )
else()
   target_compile_options(static_${PROJECT_NAME} PRIVATE
      -ffunction-sections
      -fdata-sections
      -fno-exceptions
      -fno-rtti
      $<$<NOT:$<CONFIG:Debug>>:-Os>
   )
endif()
