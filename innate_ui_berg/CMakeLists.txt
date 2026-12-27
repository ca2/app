cmake_minimum_required(VERSION 3.17)
project(innate_ui_berg CXX)


list(APPEND library_source
   _.cpp
   _.h
   _factory.cpp
   button.cpp
   button.h
   dialog.cpp
   dialog.h
   icon.cpp
   icon.h
   innate_ui.cpp
   innate_ui.h
   menu.cpp
   menu.h
   platform.cpp
   platform.h
   still.cpp
   still.h
   window.cpp
   window.h
   )


list(APPEND library_references
   acme
   apex
   aqua
   aura
   axis
   berg
)


add_library(${PROJECT_NAME} SHARED ${library_source})

target_precompile_headers(${PROJECT_NAME} PRIVATE platform.h)

set_target_properties(${PROJECT_NAME} PROPERTIES LINKER_LANGUAGE CXX)

if(${WIN32})
   if(MSVC)
      target_compile_options(${PROJECT_NAME} PRIVATE "/MD$<$<CONFIG:Debug>:d>")
      target_link_options(${PROJECT_NAME} PRIVATE "/DEFAULTLIB:msvcrt$<$<CONFIG:Debug>:d>")
      target_link_options(${PROJECT_NAME} PRIVATE "/bigobj")
   endif()
   target_link_libraries(${PROJECT_NAME} PRIVATE ${library_references})
else()
   target_link_libraries(${PROJECT_NAME} PRIVATE ${library_references} ${global_library_references})
   target_link_options(${PROJECT_NAME} PRIVATE -Wl,-z,defs)
endif()


target_include_directories(${PROJECT_NAME} PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/../..)
target_include_directories(${PROJECT_NAME} PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/..)
target_include_directories(${PROJECT_NAME} PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})


target_compile_definitions(${PROJECT_NAME} PRIVATE _${PROJECT_NAME}_project)
