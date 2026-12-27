# From nano_archive_libarchive by camilo on 2024-06-02 17:27 <3ThomasBorregaardSorensen!!
cmake_minimum_required(VERSION 3.16)
project(nano_idn_libidn CXX)


message("PROJECT_NAME = ${PROJECT_NAME}")


list(APPEND library_source
        _.cpp
        _.h
        _factory.cpp
        nano_idn_libidn.cpp
        nano_idn_libidn.h
        platform.cpp
        platform.h
        )


list(APPEND library_references
        acme
        )


add_library(${PROJECT_NAME} SHARED ${library_source})
add_library(static_${PROJECT_NAME} STATIC ${library_source})


if (${USE_PRECOMPILED_HEADER})

    target_precompile_headers(${PROJECT_NAME} PRIVATE platform.h)
    target_precompile_headers(static_${PROJECT_NAME} PRIVATE platform.h)

endif ()



set_target_properties(${PROJECT_NAME} PROPERTIES LINKER_LANGUAGE CXX)


if(${WIN32})


   if(MSVC)


      target_compile_options(${PROJECT_NAME} PRIVATE    "/MD$<$<CONFIG:Debug>:d>")
      target_link_options(${PROJECT_NAME} PRIVATE    "/DEFAULTLIB:msvcrt$<$<CONFIG:Debug>:d>")
      target_link_options(${PROJECT_NAME} PRIVATE    "/SUBSYSTEM:WINDOWS")
      target_link_options(${PROJECT_NAME} PRIVATE    "/bigobj")
      target_link_options(${PROJECT_NAME} PRIVATE    "/IMPLIB:${LIBRARY_OUTPUT_PATH}/${PROJECT_NAME}.lib")
      target_link_options(${PROJECT_NAME} PRIVATE    "/DEF:${CMAKE_CURRENT_SOURCE_DIR}/${PROJECT_NAME}.def")


   else()


      target_link_options(${PROJECT_NAME} PRIVATE "-mwindows")
      if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/${PROJECT_NAME}.def")
         target_sources(${PROJECT_NAME} PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/${PROJECT_NAME}.def")
      endif()


   endif()

    target_link_libraries(${PROJECT_NAME} PRIVATE ${library_references} ${global_library_references})
    if(__REACTOS__)
       target_link_libraries(${PROJECT_NAME} PRIVATE idn)
       target_link_libraries(static_${PROJECT_NAME} PRIVATE idn)
       target_include_directories(${PROJECT_NAME} BEFORE PRIVATE "${WORKSPACE_FOLDER}/port/base/idn/include" "${WORKSPACE_FOLDER}/port/base/idn/lib")
       target_include_directories(static_${PROJECT_NAME} BEFORE PRIVATE "${WORKSPACE_FOLDER}/port/base/idn/include" "${WORKSPACE_FOLDER}/port/base/idn/lib")
    endif()
elseif (${LINUX} OR ${__BSD__} OR ${__ANDROID__} OR ${__SUNOS__} OR ${__HAIKU__})

   if (${USE_PKGCONFIG})
      if (${FREEBSD} AND CMAKE_SYSROOT)
         pkg_check_modules(${PROJECT_NAME}_PKGCONFIG libidn)
      else()
         pkg_check_modules(${PROJECT_NAME}_PKGCONFIG REQUIRED libidn)
      endif()
   else()
      list(APPEND library_references idn)
   endif()

   target_compile_features(${PROJECT_NAME} PRIVATE cxx_std_20)
   #set_target_properties(${PROJECT_NAME} PROPERTIES CMAKE_INSTALL_RPATH_USE_LINK_PATH TRUE)




   target_compile_features(static_${PROJECT_NAME} PRIVATE cxx_std_20)
   #set_target_properties(${PROJECT_NAME} PROPERTIES CMAKE_INSTALL_RPATH_USE_LINK_PATH TRUE)


    target_compile_options(${PROJECT_NAME} PRIVATE $<$<COMPILE_LANGUAGE:CXX>:-fpermissive  ${EXTRA_CXX_TARGET_COMPILER_OPTIONS}>)
    target_compile_options(static_${PROJECT_NAME} PRIVATE $<$<COMPILE_LANGUAGE:CXX>:-fpermissive  ${EXTRA_CXX_TARGET_COMPILER_OPTIONS}>)
    target_compile_definitions(static_${PROJECT_NAME} PRIVATE CUBE)
    target_compile_options(${PROJECT_NAME} PRIVATE ${${PROJECT_NAME}_PKGCONFIG_CFLAGS})
   target_compile_options(static_${PROJECT_NAME} PRIVATE ${${PROJECT_NAME}_PKGCONFIG_CFLAGS})
   target_link_options(${PROJECT_NAME} PRIVATE ${${PROJECT_NAME}_PKGCONFIG_LDFLAGS})
    target_link_libraries(${PROJECT_NAME} PRIVATE ${${PROJECT_NAME}_PKGCONFIG_LIBRARIES} ${library_references} ${global_library_references} ${this_system_libraries})
    target_link_options(${PROJECT_NAME} PRIVATE -Wl,-z,defs)
    # target_link_options(static_${PROJECT_NAME} PRIVATE --whole-idn)

endif ()




list(APPEND library_include_directories ${CMAKE_CURRENT_SOURCE_DIR})
list(APPEND library_include_directories ${CMAKE_CURRENT_SOURCE_DIR}/..)
list(APPEND library_include_directories ${CMAKE_CURRENT_SOURCE_DIR}/../..)


target_include_directories(${PROJECT_NAME} PRIVATE ${library_include_directories})
target_include_directories(static_${PROJECT_NAME} PRIVATE ${library_include_directories})


target_compile_definitions(${PROJECT_NAME} PRIVATE _${PROJECT_NAME}_project)



