cmake_minimum_required(VERSION 3.16)
project(gpu CXX)


message("PROJECT_NAME = ${PROJECT_NAME}")


if(${WIN32})

   # Collect all files in shaders/ directory
   file(GLOB SHADER_FILES
      "${CMAKE_CURRENT_SOURCE_DIR}/ibl/hlsl/*"
   )

   message(STATUS "SHADER_FILES: ${SHADER_FILES}")

   # Keep only .vert and .frag files
   set(FILTERED_SHADERS "")
   foreach(SHADER ${SHADER_FILES})
      get_filename_component(EXT ${SHADER} EXT)
      if(EXT STREQUAL ".vert" OR EXT STREQUAL ".frag")
         list(APPEND FILTERED_SHADERS ${SHADER})
      endif()
   endforeach()


   message(STATUS "FILTERED_SHADERS: ${FILTERED_SHADERS}")

   set(GENERATED_HEADERS "")

   foreach(SHADER ${FILTERED_SHADERS})
      get_filename_component(DIR ${SHADER} DIRECTORY)
      get_filename_component(NAME ${SHADER} NAME)
      set(OUTPUT_FILE ${DIR}/${NAME}.h)

      add_custom_command(
         OUTPUT ${OUTPUT_FILE}
         COMMAND ${APPLICATION_BUILD_HELPER_BINARY} --inline-text ${SHADER}
         DEPENDS ${SHADER}
         COMMENT "Generating header from ${SHADER}"
         VERBATIM
      )

      list(APPEND IBL_SHADERS_HEADERS ${OUTPUT_FILE})
   endforeach()


   message(STATUS "IBL_SHADERS_HEADERS: ${IBL_SHADERS_HEADERS}")

   # A target that generates all headers
   add_custom_target(${PROJECT_NAME}_generate_ibl_shader_headers ALL DEPENDS ${IBL_SHADERS_HEADERS})

endif()

list(APPEND library_source
   ${IBL_SHADERS_HEADERS}
   #gltf/vertex.h
   ##ibl/brdf_convolution_framebuffer.cpp
   ##ibl/brdf_convolution_framebuffer.h
   ##ibl/cubemap_framebuffer.cpp
   ##ibl/cubemap_framebuffer.h
   ibl/diffuse_irradiance_map.cpp
   ibl/diffuse_irradiance_map.h
   ibl/equirectangular_cubemap.cpp
   ibl/equirectangular_cubemap.h
   #ibl/hdri_cube.cpp
   #ibl/hdri_cube.h
   ##ibl/mipmap_cubemap_framebuffer.cpp
   ##ibl/mipmap_cubemap_framebuffer.h
   ibl/specular_map.cpp
   ibl/specular_map.h
   ibl/_.h
   ibl/_hlsl.cpp
   ibl/_hlsl.h
   model/_.h
   model/material.cpp
   model/material.h
   model/mesh.cpp
   model/mesh.h
   model/model_base.cpp
   model/model_base.h
   model/model.cpp
   model/model.h
   _.cpp
   _ktx.cpp
   _ktx.h
   assimp_iosystem.h
   platform.cpp
   platform.h
   context.cpp
   context.h
   #cube.cpp
   #cube.h
   full_screen_quad.cpp
   full_screen_quad.h
   hdr_texture.cpp
   hdr_texture.h
   #timer.cpp
   #timer.h
)

if (MACOS)
#   list(APPEND ${PROJECT_NAME}_source
 #     operating_system/macos/graphics.cpp
  # )
endif ()


if(${WIN32})
   set(LIBCXX_TARGETING_MSVC ON)
else ()
   set(LIBCXX_TARGETING_MSVC OFF)
endif ()


list(APPEND library_references
   acme
   apex
aqua
aura
axis
berg
bred
)

if (${LINUX} OR ${__BSD__} OR ${__ANDROID__} OR ${__SUNOS__} OR ${__HAIKU__})
   list(APPEND library_references
      ktx
   )
endif()

list(APPEND static_library_references ${library_references})
list(TRANSFORM static_library_references PREPEND static_)


add_library(${PROJECT_NAME} SHARED ${library_source})
add_library(static_${PROJECT_NAME} STATIC ${library_source})


if (${USE_PRECOMPILED_HEADER})

   target_precompile_headers(${PROJECT_NAME} PRIVATE platform.h)
   target_precompile_headers(static_${PROJECT_NAME} PRIVATE platform.h)

endif ()

set_target_properties(${PROJECT_NAME} PROPERTIES LINKER_LANGUAGE CXX)
target_compile_definitions(static_${PROJECT_NAME} PRIVATE CUBE)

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
      target_sources(${PROJECT_NAME} PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/${PROJECT_NAME}.def")


   endif()

#   if(CMAKE_BUILD_TYPE STREQUAL "Debug")
#      list(APPEND library_references assimp-vc143-mtd)
#   elseif(CMAKE_BUILD_TYPE STREQUAL "Release")
#      list(APPEND library_references assimp-vc143-mt)
#   endif()

   #target_link_options(${PROJECT_NAME} PRIVATE "/DEF:${CMAKE_CURRENT_SOURCE_DIR}/${PROJECT_NAME}.def")
   target_link_libraries(${PROJECT_NAME} PRIVATE assimp ktx ${library_references} )
elseif (${LINUX} OR ${__BSD__} OR ${__ANDROID__} OR ${__SUNOS__} OR ${__HAIKU__})


   pkg_check_modules(${PROJECT_NAME}_PKGCONFIG assimp)


   target_compile_options(${PROJECT_NAME} PRIVATE ${${PROJECT_NAME}_PKGCONFIG_CFLAGS})
   target_compile_options(static_${PROJECT_NAME} PRIVATE ${${PROJECT_NAME}_PKGCONFIG_CFLAGS})
   target_link_options(${PROJECT_NAME} PRIVATE ${${PROJECT_NAME}_PKGCONFIG_LDFLAGS})
   target_link_libraries(${PROJECT_NAME} PRIVATE ${${PROJECT_NAME}_PKGCONFIG_LIBRARIES})

   target_link_libraries(${PROJECT_NAME} PRIVATE)
   target_link_libraries(${PROJECT_NAME} PRIVATE ${library_references} ${global_library_references} ${${PROJECT_NAME}_PKGCONFIG_LIBRARIES})
   target_link_libraries(static_${PROJECT_NAME} PRIVATE ${static_library_references} ${${PROJECT_NAME}_PKGCONFIG_LIBRARIES} ${global_library_references})
   target_link_options(${PROJECT_NAME} PRIVATE -Wl,-z,defs)
   # target_link_options(static_${PROJECT_NAME} PRIVATE --whole-archive)

   message(STATUS "(6) PKGCONFIG_LIBRARIES is " ${${PROJECT_NAME}_PKGCONFIG_LIBRARIES})
endif ()



list(APPEND library_include_directories ${CMAKE_CURRENT_SOURCE_DIR})
list(APPEND library_include_directories ${CMAKE_CURRENT_SOURCE_DIR}/..)
list(APPEND library_include_directories ${CMAKE_CURRENT_SOURCE_DIR}/../..)
list(APPEND library_include_directories ${CMAKE_SOURCE_DIR}/port/graphics3d/glad/include)

target_include_directories(${PROJECT_NAME} PRIVATE ${library_include_directories})
target_include_directories(static_${PROJECT_NAME} PRIVATE ${library_include_directories})


target_compile_definitions(${PROJECT_NAME} PRIVATE _${PROJECT_NAME}_project)
target_compile_definitions(static_${PROJECT_NAME} PRIVATE _${PROJECT_NAME}_project)
