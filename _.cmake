

set(USE_PRECOMPILED_HEADER FALSE)



# Single-configuration generators (such as Ninja) need an explicit build type.
# Preserve a type supplied by the user or IDE, and default an empty value to Debug.
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE "Debug" CACHE STRING "Build type (Debug, Release, RelWithDebInfo, MinSizeRel)" FORCE)
endif()
set_property(CACHE CMAKE_BUILD_TYPE PROPERTY STRINGS Debug Release RelWithDebInfo MinSizeRel)



# Refresh the entry-point compilation timestamp whenever this application is built.
# Only the entry point is recompiled; the remaining application objects stay incremental.
function(refresh_application_build_timestamp target entry_source)
    set(stamp "${CMAKE_CURRENT_BINARY_DIR}/${target}-build-time.h")
    if(NOT EXISTS "${stamp}")
        file(WRITE "${stamp}" "// Build timestamp refresh dependency.\n")
    endif()
    add_custom_target(${target}_build_time
        COMMAND "${CMAKE_COMMAND}" -E touch "${stamp}"
        BYPRODUCTS "${stamp}"
        VERBATIM)
    set_property(SOURCE "${entry_source}" APPEND PROPERTY OBJECT_DEPENDS "${stamp}")
    # Force inclusion also gives Visual Studio/MSVC a normal tracked header dependency.
    if(MSVC)
        set_property(SOURCE "${entry_source}" APPEND PROPERTY COMPILE_OPTIONS "/FI${stamp}")
    else()
        set_property(SOURCE "${entry_source}" APPEND PROPERTY COMPILE_OPTIONS "-include" "${stamp}")
    endif()
    add_dependencies(${target} ${target}_build_time)
endfunction()

# Copy a build target to a shared deployment path, including after configuration switches.
# The check always runs when copy_target is requested; identical bytes are not rewritten.
function(add_up_to_date_copy copy_target source_target destination)
    if(NOT ARGC EQUAL 3)
        message(FATAL_ERROR "add_up_to_date_copy expects: copy_target source_target destination")
    endif()
    if(NOT TARGET "${source_target}")
        message(FATAL_ERROR "Copy source target does not exist: ${source_target}")
    endif()
    get_filename_component(destination_directory "${destination}" DIRECTORY)
    if(destination_directory STREQUAL "")
        set(destination_directory ".")
    endif()
    # Do not declare the shared destination as OUTPUT/BYPRODUCTS: another build
    # configuration can overwrite it with a newer file containing different bytes.
    add_custom_target("${copy_target}"
        COMMAND "${CMAKE_COMMAND}" -E echo
            "Checking ${copy_target} [$<CONFIG>]: $<TARGET_FILE:${source_target}> -> ${destination}"
        COMMAND "${CMAKE_COMMAND}" -E make_directory "${destination_directory}"
        COMMAND "${CMAKE_COMMAND}" -E copy_if_different
            "$<TARGET_FILE:${source_target}>" "${destination}"
        VERBATIM)
    add_dependencies("${copy_target}" "${source_target}")
endfunction()

# Resolve the generated-source root (build/<target>/source) used by
# `application_build_helper --prepare-applications`.
function(resolve_generated_source_dir out_var)
    set(_allow_missing FALSE)
    if(ARGC GREATER 1 AND "${ARGV1}" STREQUAL "OPTIONAL")
        set(_allow_missing TRUE)
    endif()

    if(DEFINED CA2_GENERATED_SOURCE_DIR AND NOT "${CA2_GENERATED_SOURCE_DIR}" STREQUAL "")
        set(${out_var} "${CA2_GENERATED_SOURCE_DIR}" PARENT_SCOPE)
        return()
    endif()

    if(DEFINED GENERATED_SOURCE_DIR AND NOT "${GENERATED_SOURCE_DIR}" STREQUAL "")
        set(${out_var} "${GENERATED_SOURCE_DIR}" PARENT_SCOPE)
        return()
    endif()

    set(_workspace_root "${WORKSPACE_FOLDER}")
    if("${_workspace_root}" STREQUAL "")
        set(_workspace_root "${CMAKE_SOURCE_DIR}")
    endif()

    set(_target_id "${__SYSTEM_AMBIENT_RELEASE_ARCHITECTURE}")
    if("${_target_id}" STREQUAL "" AND DEFINED ENV{__SYSTEM_AMBIENT_RELEASE_ARCHITECTURE})
        set(_target_id "$ENV{__SYSTEM_AMBIENT_RELEASE_ARCHITECTURE}")
    endif()

    if("${_target_id}" STREQUAL "")
        set(_env_file "${_workspace_root}/_project_root_instance/_environment")
        if(EXISTS "${_env_file}")
            file(STRINGS "${_env_file}" _env_lines
                REGEX "^[ \t]*export[ \t]+__SYSTEM_AMBIENT_RELEASE_ARCHITECTURE=")
            if(_env_lines)
                list(GET _env_lines 0 _env_line)
                if(_env_line MATCHES "__SYSTEM_AMBIENT_RELEASE_ARCHITECTURE=['\"]?([^'\" \t]+)['\"]?")
                    set(_target_id "${CMAKE_MATCH_1}")
                endif()
            endif()
        endif()
    endif()

    if("${_target_id}" STREQUAL "" AND DEFINED SLASHED_OPERATING_SYSTEM AND NOT "${SLASHED_OPERATING_SYSTEM}" STREQUAL "")
        if(DEFINED __TARGET_SYSTEM_ARCHITECTURE AND NOT "${__TARGET_SYSTEM_ARCHITECTURE}" STREQUAL "")
            set(_target_id "${SLASHED_OPERATING_SYSTEM}/${__TARGET_SYSTEM_ARCHITECTURE}")
        elseif(DEFINED TARGET_ARCH AND NOT "${TARGET_ARCH}" STREQUAL "")
            set(_target_id "${SLASHED_OPERATING_SYSTEM}/${TARGET_ARCH}")
        endif()
    endif()

    if("${_target_id}" STREQUAL "")
        if(_allow_missing)
            set(${out_var} "" PARENT_SCOPE)
            return()
        endif()
        message(FATAL_ERROR
            "Could not determine generated-source target directory (build/<target>/source). "
            "Set CA2_GENERATED_SOURCE_DIR or __SYSTEM_AMBIENT_RELEASE_ARCHITECTURE, "
            "or ensure ${_workspace_root}/_project_root_instance/_environment exists.")
    endif()

    set(${out_var} "${_workspace_root}/build/${_target_id}/source" PARENT_SCOPE)
endfunction()

# Link the pre-generated POSIX/BSD/SunOS/Haiku `_matter.zip.o` object from
# `build/<target>/source/<relative_dir>/.link_object/_matter.zip.o`.
function(add_matter_link_object target)
    if(ARGC GREATER 1)
        set(_source_dir "${ARGV1}")
    else()
        set(_source_dir "${CMAKE_CURRENT_SOURCE_DIR}")
    endif()

    set(_workspace_root "${WORKSPACE_FOLDER}")
    if("${_workspace_root}" STREQUAL "")
        set(_workspace_root "${CMAKE_SOURCE_DIR}")
    endif()

    resolve_generated_source_dir(_generated_source_root)
    get_filename_component(_source_root_abs "${_workspace_root}/source" ABSOLUTE)
    get_filename_component(_source_dir_abs "${_source_dir}" ABSOLUTE)
    file(RELATIVE_PATH _rel_dir "${_source_root_abs}" "${_source_dir_abs}")

    if(_rel_dir MATCHES "^\\.\\.")
        message(FATAL_ERROR
            "add_matter_link_object: '${_source_dir_abs}' is outside '${_source_root_abs}'")
    endif()

    set(_matter_object "${_generated_source_root}/${_rel_dir}/.link_object/_matter.zip.o")
    set_source_files_properties("${_matter_object}" PROPERTIES
        EXTERNAL_OBJECT TRUE
        GENERATED TRUE)
    target_sources("${target}" PRIVATE "${_matter_object}")
endfunction()

# Created by camilo on 2023-02 <3ThomasBorregaardSorensen!!
# default configuration
message(STATUS "source/app/_.cmake")
set(WITH_AUDIO FALSE)
set(INCLUDE_AUDIO FALSE)
set(INCLUDE_ICONV FALSE)
set(INCLUDE_IDN FALSE)
set(INCLUDE_DRAW2D_CAIRO FALSE)
set(INCLUDE_FREETYPE FALSE)
set(USE_PORT_FREEIMAGE FALSE)
set(USE_PORT_SQLITE FALSE)
set(INCLUDE_IMAGING_FREEIMAGE FALSE)
set(INCLUDE_FREEIMAGE FALSE)
set(INCLUDE_OPENGL FALSE)
set(INCLUDE_VULKAN FALSE)
set(INCLUDE_DIRECTX11 FALSE)
set(INCLUDE_DIRECTX12 FALSE)
set(INCLUDE_DIRECT2D FALSE)
if(NOT DEFINED INCLUDE_GPU)
   set(INCLUDE_GPU FALSE)
endif()
set(INCLUDE_OPENGL FALSE)
set(HAS_SYSTEM_UNAC FALSE)
set(HAS_APP_VERIWELL FALSE)
set(USE_SYSTEM_JPEG TRUE)
set(HAS_CHROMIUM_EMBEDDED_FRAMEWORK TRUE)
#set(HAS_AUDIO_SYSTEM FALSE)
set(CURL_NANO_HTTP FALSE)
set(FREEBSD FALSE)
set(OPENBSD FALSE)
set(NETBSD FALSE)
set(DARWIN FALSE)
set(__BSD__ FALSE)
set(__SUNOS__ FALSE)
set(LINUX FALSE)
set(__APPLE__ FALSE)
set(APPLE FALSE)
set(SOLARIS FALSE)
set(MACOS FALSE)
set(SUSE FALSE)
set(FREEBSD FALSE)
set(NETBSD FALSE)
set(OPENBSD FALSE)
set(UBUNTU FALSE)
set(DEBIAN FALSE)
set(__HAIKU__ FALSE)
set(__ANDROID__ FALSE)
if(NOT DEFINED ANDROID)
   set(ANDROID FALSE)
endif()
set(__HAIKU__ FALSE)
set(__SUNOS__ FALSE)
set(WIN32 FALSE)
set(UWP FALSE)
set(OPERATING_SYSTEM_POSIX FALSE)
set(ENABLE_SUBSYSTEM FALSE)
set(HAS_NO_APPINDICATOR FALSE)
set(FILE_SYSTEM_INOTIFY FALSE)
set(DEBIAN_LIKE FALSE)
set(USE_PKGCONFIG FALSE)


if(!WITH_X11_OPERATING_AMBIENT)
	set(WITH_X11_OPERATING_AMBIENT FALSE)
endif()


#set(INCLUDE_IMAGING_FREEIMAGE FALSE)
#set(WIN32 FALSE)
#set(UWP FALSE)


set(CMAKE_CXX_STANDARD 20)

if(DEFINED ENV{HOME})
   set(HOME_DIR $ENV{HOME})
elseif(DEFINED ENV{USERPROFILE})
   set(HOME_DIR $ENV{USERPROFILE})
else()
   message(FATAL_ERROR "Cannot determine home directory")
endif()

message(STATUS "HOME_DIR is ${HOME_DIR}")

message(STATUS "CMAKE_SYSTEM_PROCESSOR is ${CMAKE_SYSTEM_PROCESSOR}")

if (CMAKE_SYSTEM_PROCESSOR MATCHES "(x86)|(X86)|(amd64)|(AMD64)")
   message(STATUS "Target system is x86 or x86_64 architecture.")
   # You can set a variable or perform specific actions here
   set(IS_X86_ARCH TRUE)
elseif (CMAKE_SYSTEM_PROCESSOR MATCHES "(aarch64)")
   message(STATUS "Target system is aarch64 architecture.")
   # You can set a variable or perform specific actions here
   set(IS_AARCH64_ARCH TRUE)
else()
   message(STATUS "Target system is not x86 or x86_64 or aarch64 architecture.")
   set(IS_X86_ARCH FALSE)
endif()


if("${CMAKE_BUILD_TYPE}" STREQUAL "")

   set(__CMAKE_BUILD_TYPE "Debug")

else()

   set(__CMAKE_BUILD_TYPE "${CMAKE_BUILD_TYPE}")

endif()



message(STATUS "CMAKE_SYSTEM_NAME is ${CMAKE_SYSTEM_NAME}")
message(STATUS "PATH is $ENV{PATH}")




set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(ROOT_SOURCE_DIR ${CMAKE_CURRENT_SOURCE_DIR})
set(WORKSPACE_FOLDER ${ROOT_SOURCE_DIR})


if (CMAKE_CXX_COMPILER_ID STREQUAL "GNU")

   message(STATUS "GNU Compiler")

   string(APPEND CMAKE_CXX_FLAGS "-fPIC -fexceptions -fnon-call-exceptions -frtti")

   #set(EXTRA_CXX_TARGET_COMPILER_OPTIONS "-ansi")

else()

   #set(EXTRA_CXX_TARGET_COMPILER_OPTIONS "")

endif ()




include_directories(${WORKSPACE_FOLDER})
include_directories(${HOME_DIR}/__config)
include_directories(${WORKSPACE_FOLDER}/source)
include_directories(${WORKSPACE_FOLDER}/source/app)
include_directories(${WORKSPACE_FOLDER}/source/app/include)
include_directories(${WORKSPACE_FOLDER}/source/app/_include)
include_directories(${WORKSPACE_FOLDER}/source/include)
include_directories(${WORKSPACE_FOLDER}/port/_)
include_directories(${WORKSPACE_FOLDER}/port/include)
include_directories(${WORKSPACE_FOLDER}/operating_system)



message(STATUS "going to include \"operating_system/__.cmake\"")
include(operating_system/__.cmake)


if(__ANDROID__)
   set(CMAKE_TRY_COMPILE_TARGET_TYPE "STATIC_LIBRARY")
endif()

option(CA2_ENABLE_HWASAN "Instrument Android ARM64 native code with HWAddressSanitizer" OFF)
if(CA2_ENABLE_HWASAN)
   if(NOT __ANDROID__ OR NOT ANDROID_ABI STREQUAL "arm64-v8a")
      message(FATAL_ERROR "CA2_ENABLE_HWASAN requires Android arm64-v8a")
   endif()
   if(NOT CMAKE_C_COMPILER_ID STREQUAL "Clang" OR NOT CMAKE_CXX_COMPILER_ID STREQUAL "Clang")
      message(FATAL_ERROR "CA2_ENABLE_HWASAN requires the Android NDK Clang compilers")
   endif()
   if(NOT ANDROID_STL STREQUAL "c++_shared")
      message(FATAL_ERROR "CA2_ENABLE_HWASAN requires -DANDROID_STL=c++_shared")
   endif()
   # Set before including the project tree so all native subdirectories inherit these.
   add_compile_options("$<$<COMPILE_LANGUAGE:C,CXX>:-fsanitize=hwaddress>"
      "$<$<COMPILE_LANGUAGE:C,CXX>:-fno-omit-frame-pointer>"
      "$<$<COMPILE_LANGUAGE:C,CXX>:-g>")
   add_link_options(-fsanitize=hwaddress)
   message(STATUS "ca2: HWAddressSanitizer enabled (run with LD_HWASAN=1 on Android 14+)")
endif()

if(__ANDROID__ AND DEFINED ANDROID_ABI)
   foreach(_android_storage_root_candidate
      "${CMAKE_CURRENT_LIST_DIR}/../../../../../operating_system/storage-android"
      "${CMAKE_CURRENT_LIST_DIR}/../../operating_system/storage-android")
      if(EXISTS "${_android_storage_root_candidate}")
         get_filename_component(_android_storage_root "${_android_storage_root_candidate}" ABSOLUTE)
         break()
      endif()
   endforeach()

   if(_android_storage_root)
      set(_android_storage_library_dir "${_android_storage_root}/${ANDROID_ABI}/library")
      set(_android_storage_pkg_config_dir "${_android_storage_library_dir}/pkgconfig")
   endif()

   if(EXISTS "${_android_storage_library_dir}")
      link_directories("${_android_storage_library_dir}")
   endif()

   if(EXISTS "${_android_storage_pkg_config_dir}")
      if(DEFINED ENV{PKG_CONFIG_PATH} AND NOT "$ENV{PKG_CONFIG_PATH}" STREQUAL "")
         set(ENV{PKG_CONFIG_PATH} "${_android_storage_pkg_config_dir};$ENV{PKG_CONFIG_PATH}")
      else()
         set(ENV{PKG_CONFIG_PATH} "${_android_storage_pkg_config_dir}")
      endif()
   endif()
endif()



message(STATUS "going to include \"port/__.cmake\"")
include(port/__.cmake)


message(STATUS "going to include \"source/_.cmake\"")
include(source/_.cmake)


if(NOT DEFINED DESKTOP_AMBIENT)

   set(DESKTOP_AMBIENT TRUE)

endif()


set(BUILD_OUTPUT_PLATFORM "$ENV{__SYSTEM_AMBIENT_RELEASE_ARCHITECTURE}")
if (BUILD_OUTPUT_PLATFORM STREQUAL "")
    # Match the system_software layout when _environment was not sourced.
    string(REGEX MATCH "^[0-9]+" BUILD_OUTPUT_RELEASE "${OPERATING_SYSTEM_RELEASE}")
    set(BUILD_OUTPUT_AMBIENT "${DESKTOP_ENVIRONMENT_NAME}")
    if (NOT BUILD_OUTPUT_AMBIENT)
        set(BUILD_OUTPUT_AMBIENT "none")
    endif ()
    set(BUILD_OUTPUT_PLATFORM
            "${OPERATING_SYSTEM_NAME}/${BUILD_OUTPUT_AMBIENT}/${BUILD_OUTPUT_RELEASE}/${__TARGET_SYSTEM_ARCHITECTURE}")
endif ()
if (NOT DEFINED CA2_GENERATED_SOURCE_DIR OR CA2_GENERATED_SOURCE_DIR STREQUAL "")
    set(CA2_GENERATED_SOURCE_DIR "${CMAKE_SOURCE_DIR}/build/${BUILD_OUTPUT_PLATFORM}/source")
endif ()

string(TOLOWER "${CMAKE_BUILD_TYPE}" BUILD_OUTPUT_CONFIGURATION)
if (BUILD_OUTPUT_CONFIGURATION STREQUAL "debug" OR BUILD_OUTPUT_CONFIGURATION STREQUAL "release")
    set(BUILD_BINARY_OUTPUT
            "${CMAKE_SOURCE_DIR}/build/${BUILD_OUTPUT_PLATFORM}/${BUILD_OUTPUT_CONFIGURATION}")
else ()
    set(BUILD_BINARY_OUTPUT "${CMAKE_BINARY_DIR}/output")
endif ()


message(STATUS "BUILD_BINARY_OUTPUT is ${BUILD_BINARY_OUTPUT}")


set(LIBRARY_OUTPUT_PATH "${BUILD_BINARY_OUTPUT}")
set(EXECUTABLE_OUTPUT_PATH "${BUILD_BINARY_OUTPUT}")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${BUILD_BINARY_OUTPUT}")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${BUILD_BINARY_OUTPUT}")
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${BUILD_BINARY_OUTPUT}")


message(STATUS "going to include \"operating_system/_.cmake\"")
include(operating_system/_.cmake)

resolve_generated_source_dir(_ca2_generated_source_dir OPTIONAL)
if(NOT "${_ca2_generated_source_dir}" STREQUAL "")
   set(CA2_GENERATED_SOURCE_DIR "${_ca2_generated_source_dir}")
   message(STATUS "CA2_GENERATED_SOURCE_DIR is ${CA2_GENERATED_SOURCE_DIR}")
endif()


#if(LINUX)
#   set(TOOL_OS_BIN "${WORKSPACE_FOLDER}/operating_system/operating_system-linux/tool/bin")
#elseif(${FREEBSD})
#   set(TOOL_OS_BIN "${WORKSPACE_FOLDER}/operating_system/operating_system-freebsd/tool/bin")
#else()
set(TOOL_OS_BIN "${HOME_DIR}/code/operating_system/tool/bin")
#endif()
set(APPLICATION_BUILD_HELPER_BINARY "${TOOL_OS_BIN}/${__TARGET_SYSTEM_ARCHITECTURE}/application_build_helper")



if(HAS_SYSTEM_UNAC)
   set(INCLUDE_UNAC FALSE)
else()
   set(INCLUDE_UNAC TRUE)
   include_directories(${WORKSPACE_FOLDER}/port/base/unac/include)
endif()


add_subdirectory(operating_system)
add_subdirectory(port)
add_subdirectory(source/app)
add_subdirectory(source)

if(WIN32 AND CMAKE_HOST_WIN32)
   include("${CMAKE_CURRENT_LIST_DIR}/prepare-ca2-libraries.cmake")
   ca2_add_library_preparation("${CMAKE_CURRENT_SOURCE_DIR}")
endif()


#add_subdirectory(source/app/launch)
#add_subdirectory(source/app/store)




# CUBE applications must not require separate GCC/libstdc++/pthread runtime DLLs.
# Compiler/runtime selection is independent of the Windows/ReactOS OS target.
function(ca2_link_cube_mingw_runtimes directory)
   get_property(cube_targets DIRECTORY "${directory}" PROPERTY BUILDSYSTEM_TARGETS)
   foreach(cube_target IN LISTS cube_targets)
      get_target_property(cube_type "${cube_target}" TYPE)
      get_target_property(cube_definitions "${cube_target}" COMPILE_DEFINITIONS)
      if(cube_type STREQUAL "EXECUTABLE" AND "CUBE" IN_LIST cube_definitions)
         # -static also selects the static pthread dependency of libstdc++.
         # Explicit Windows import libraries continue to link OS DLLs normally.
         target_link_options("${cube_target}" PRIVATE -static -static-libgcc -static-libstdc++)
      endif()
   endforeach()
   get_property(cube_subdirectories DIRECTORY "${directory}" PROPERTY SUBDIRECTORIES)
   foreach(cube_subdirectory IN LISTS cube_subdirectories)
      ca2_link_cube_mingw_runtimes("${cube_subdirectory}")
   endforeach()
endfunction()
if(MINGW AND CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
   ca2_link_cube_mingw_runtimes("${CMAKE_SOURCE_DIR}")
endif()
