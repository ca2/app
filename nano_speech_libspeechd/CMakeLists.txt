cmake_minimum_required(VERSION 3.17)
project(nano_speech_libspeechd CXX)

set(library_source _.cpp _.h _factory.cpp platform.cpp platform.h speech.cpp speech.h)

add_library(${PROJECT_NAME} SHARED ${library_source})
add_library(static_${PROJECT_NAME} STATIC ${library_source})

foreach(speech_target IN ITEMS ${PROJECT_NAME} static_${PROJECT_NAME})
   target_compile_definitions(${speech_target} PRIVATE _${PROJECT_NAME}_project)
   target_include_directories(${speech_target} PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/..)
   target_link_libraries(${speech_target} PRIVATE acme PkgConfig::LIBSPEECHD)
   if(NOT NO_PRECOMPILED_HEADER)
      target_precompile_headers(${speech_target} PRIVATE platform.h)
   endif()
endforeach()
