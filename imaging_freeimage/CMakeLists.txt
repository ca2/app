cmake_minimum_required(VERSION 3.16)
project(imaging_freeimage CXX)


message("PROJECT_NAME = ${PROJECT_NAME}")


list(APPEND library_source
        _.cpp
        _.h
        _factory.cpp
        image_context.cpp
        image_context.h
        file_procedure.cpp
        file_procedure_ex1.cpp
        fimemory.h
        platform.cpp
        platform.h
        loading.cpp
        loading_multi_frame.cpp
        loading_svg.cpp
        saving.cpp)


list(APPEND library_references
   acme 
   apex 
   aqua 
   aura )


add_library(${PROJECT_NAME} SHARED ${library_source})
add_library(static_${PROJECT_NAME} STATIC ${library_source})

message("USE_PORT_FREEIMAGE = ${USE_PORT_FREEIMAGE}")

if(${USE_PORT_FREEIMAGE})
    target_compile_definitions(${PROJECT_NAME} PRIVATE USE_PORT_FREEIMAGE)
    target_compile_definitions(static_${PROJECT_NAME} PRIVATE USE_PORT_FREEIMAGE)
    add_dependencies(${PROJECT_NAME} port_freeimage)
    if(OPENBSD)
        target_link_libraries(static_${PROJECT_NAME} PRIVATE port_freeimage)
    endif()
endif()




list(APPEND static_library_references ${library_references})
list(TRANSFORM static_library_references PREPEND static_)




if (${USE_PRECOMPILED_HEADER})

    target_precompile_headers(${PROJECT_NAME} PRIVATE platform.h)
    target_precompile_headers(static_${PROJECT_NAME} PRIVATE platform.h)

endif ()
#if (${USE_PRECOMPILED_HEADER})
#
#    target_precompile_headers(${PROJECT_NAME} PRIVATE platform.h)
#    target_precompile_headers(static_${PROJECT_NAME} PRIVATE platform.h)
#
#endif ()


set_target_properties(${PROJECT_NAME} PROPERTIES LINKER_LANGUAGE CXX)


if(__REACTOS__)
    target_compile_definitions(${PROJECT_NAME} PRIVATE USE_PORT_FREEIMAGE)
    target_include_directories(${PROJECT_NAME} PRIVATE "${CMAKE_SOURCE_DIR}/port/imaging/port_freeimage/include")
    target_link_libraries(${PROJECT_NAME} PRIVATE ${library_references} port_freeimage)
    foreach(codec IN ITEMS port_freeimage port_jpeg port_webp port_jxr port_openexr port_openjpeg port_tiff4 port_rawlite png zlib)
        add_dependencies(${PROJECT_NAME} ${codec})
    endforeach()
elseif (${MSVC})






   if(MSVC)


      target_compile_options(${PROJECT_NAME} PRIVATE    "/MD$<$<CONFIG:Debug>:d>")
      target_link_options(${PROJECT_NAME} PRIVATE    "/DEFAULTLIB:msvcrt$<$<CONFIG:Debug>:d>")
      target_link_options(${PROJECT_NAME} PRIVATE    "/SUBSYSTEM:WINDOWS")
      target_link_options(${PROJECT_NAME} PRIVATE    "/bigobj")
      target_link_options(${PROJECT_NAME} PRIVATE    "/IMPLIB:${LIBRARY_OUTPUT_PATH}/${PROJECT_NAME}.lib")
      target_link_options(${PROJECT_NAME} PRIVATE    "/DEF:${CMAKE_CURRENT_SOURCE_DIR}/${PROJECT_NAME}.def")


   else()


      target_link_options(${PROJECT_NAME} PRIVATE "-mwindows")
      target_sources(${PROJECT_NAME} PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/${PROJECT_NAME}.def")


   endif()



    target_link_libraries(${PROJECT_NAME} PRIVATE acme apex aqua aura freeimage)


elseif (${FREEBSD})


    #pkg_check_modules(${PROJECT_NAME}_PKGCONFIG librsvg-2.0 freeimage)
    pkg_check_modules(${PROJECT_NAME}_PKGCONFIG_${PROJECT_NAME} freeimage)
    target_compile_options(${PROJECT_NAME} PRIVATE -fpermissive ${${PROJECT_NAME}_PKGCONFIG_${PROJECT_NAME}_CFLAGS})
    target_compile_options(static_${PROJECT_NAME} PRIVATE -fpermissive ${${PROJECT_NAME}_PKGCONFIG_${PROJECT_NAME}_CFLAGS})
    target_link_options(${PROJECT_NAME} PRIVATE  ${${PROJECT_NAME}_PKGCONFIG_${PROJECT_NAME}_LDFLAGS})
    target_link_libraries(${PROJECT_NAME} PRIVATE ${library_references} ${global_library_references} ${${PROJECT_NAME}_PKGCONFIG_${PROJECT_NAME}_LIBRARIES})
    target_link_libraries(static_${PROJECT_NAME} PRIVATE ${static_library_references} ${${PROJECT_NAME}_PKGCONFIG_${PROJECT_NAME}_LIBRARIES})


    target_link_options(${PROJECT_NAME} PRIVATE -Wl,-z,defs)
    # target_link_options(static_${PROJECT_NAME} PRIVATE --whole-archive)


    message(STATUS "(E) PKGCONFIG_CFLAGS is ${${PROJECT_NAME}_PKGCONFIG_CFLAGS}")
    message(STATUS "(E) PKGCONFIG_LDFLAGS is ${${PROJECT_NAME}_PKGCONFIG_LDFLAGS}")
    message(STATUS "(E) PKGCONFIG_LIBRARIES is ${${PROJECT_NAME}_PKGCONFIG_LIBRARIES}")


elseif (__SUNOS__ OR __HAIKU__)

    if(USE_PORT_FREEIMAGE)
        if(NOT TARGET port_freeimage)
            message(FATAL_ERROR "USE_PORT_FREEIMAGE requires the port_freeimage target")
        endif()
        set(imaging_freeimage_SUNOS_LIBRARY port_freeimage)
    else()
        find_library(imaging_freeimage_SUNOS_LIBRARY NAMES freeimage FreeImage)
        if(NOT imaging_freeimage_SUNOS_LIBRARY)
            message(FATAL_ERROR "imaging_freeimage: FreeImage library not found for SunOS")
        endif()
    endif()

    target_compile_options(${PROJECT_NAME} PRIVATE -fpermissive ${EXTRA_CXX_TARGET_COMPILER_OPTIONS})
    target_compile_options(static_${PROJECT_NAME} PRIVATE -fpermissive ${EXTRA_CXX_TARGET_COMPILER_OPTIONS})
    target_compile_definitions(static_${PROJECT_NAME} PRIVATE CUBE)
    target_link_libraries(${PROJECT_NAME} PRIVATE ${imaging_freeimage_SUNOS_LIBRARY} ${library_references} ${global_library_references})
    target_link_libraries(static_${PROJECT_NAME} PRIVATE ${imaging_freeimage_SUNOS_LIBRARY} ${static_library_references} ${global_library_references})
    target_link_options(${PROJECT_NAME} PRIVATE -Wl,-z,defs)
    message(STATUS "imaging_freeimage: SunOS FreeImage library: ${imaging_freeimage_SUNOS_LIBRARY}")

elseif (${LINUX} OR ${OPENBSD} OR ${NETBSD} OR ${__ANDROID__})


    #if(${USE_PKGCONFIG})
    #    pkg_check_modules(${PROJECT_NAME}_PKGCONFIG_${PROJECT_NAME} librsvg-2.0)
    #endif()


    target_compile_options(${PROJECT_NAME} PRIVATE $<$<COMPILE_LANGUAGE:CXX>:-fpermissive  ${EXTRA_CXX_TARGET_COMPILER_OPTIONS}>)
    target_compile_options(static_${PROJECT_NAME} PRIVATE $<$<COMPILE_LANGUAGE:CXX>:-fpermissive  ${EXTRA_CXX_TARGET_COMPILER_OPTIONS}>)
    target_compile_definitions(static_${PROJECT_NAME} PRIVATE CUBE)


    if(${USE_PORT_FREEIMAGE})
        set(freeimage_library port_freeimage)
    else()
        set(freeimage_library freeimage)
    endif()


    target_compile_options(${PROJECT_NAME} PRIVATE ${${PROJECT_NAME}_PKGCONFIG_${PROJECT_NAME}_CFLAGS})
    target_link_options(${PROJECT_NAME} PRIVATE ${${PROJECT_NAME}_PKGCONFIG_${PROJECT_NAME}_LDFLAGS})
    target_link_libraries(${PROJECT_NAME} PRIVATE ${${PROJECT_NAME}_PKGCONFIG_${PROJECT_NAME}_LIBRARIES} ${freeimage_library} ${library_references} ${global_library_references})
    target_link_options(${PROJECT_NAME} PRIVATE -Wl,-z,defs)
    # target_link_options(static_${PROJECT_NAME} PRIVATE --whole-archive)


endif ()


list(APPEND library_include_directories ${CMAKE_CURRENT_SOURCE_DIR})
list(APPEND library_include_directories ${CMAKE_CURRENT_SOURCE_DIR}/..)
list(APPEND library_include_directories ${CMAKE_CURRENT_SOURCE_DIR}/../..)


target_include_directories(${PROJECT_NAME} PRIVATE ${library_include_directories})
target_include_directories(static_${PROJECT_NAME} PRIVATE ${library_include_directories})


target_compile_definitions(${PROJECT_NAME} PRIVATE _${PROJECT_NAME}_project)



