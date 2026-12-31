# Flushes any store-change markers written by copy_up_to_date.cmake by updating
# <store>/<os>/latest_change.txt with the current UTC ISO-8601 timestamp.

if(NOT DEFINED MARKER_DIR OR "${MARKER_DIR}" STREQUAL "")
   message(FATAL_ERROR "flush_store_latest_change.cmake requires -DMARKER_DIR=...")
endif()

if(NOT EXISTS "${MARKER_DIR}")
   return()
endif()

file(GLOB _markers "${MARKER_DIR}/*")
if(NOT _markers)
   return()
endif()

set(_store_roots "")
foreach(_marker IN LISTS _markers)
   if(NOT IS_DIRECTORY "${_marker}")
      file(READ "${_marker}" _root)
      string(STRIP "${_root}" _root)
      if(NOT "${_root}" STREQUAL "")
         list(APPEND _store_roots "${_root}")
      endif()
   endif()
endforeach()

list(REMOVE_DUPLICATES _store_roots)

string(TIMESTAMP _ts "%Y-%m-%dT%H:%M:%S.000Z" UTC)

foreach(_root IN LISTS _store_roots)
   set(_latest "${_root}/latest_change.txt")
   set(_tmp "${_latest}.tmp")
   file(MAKE_DIRECTORY "${_root}")
   file(WRITE "${_tmp}" "${_ts}")
   file(RENAME "${_tmp}" "${_latest}")
   message(STATUS "Updated ${_latest} -> ${_ts}")
endforeach()

file(REMOVE_RECURSE "${MARKER_DIR}")
