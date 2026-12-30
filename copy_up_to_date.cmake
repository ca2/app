# Copies SRC to DST only when DST is missing or differs byte-for-byte.
# When DST is under .../store/<os>/... and actually changes, records the
# store OS root in MARKER_DIR/MARKER_NAME so release_all can update
# latest_change.txt once at the end without parallel write races.

if(NOT DEFINED SRC OR NOT DEFINED DST)
   message(FATAL_ERROR "copy_up_to_date.cmake requires -DSRC=... and -DDST=...")
endif()

set(_needs_copy TRUE)
if(EXISTS "${DST}")
   execute_process(
      COMMAND "${CMAKE_COMMAND}" -E compare_files "${SRC}" "${DST}"
      RESULT_VARIABLE _cmp_result
      OUTPUT_QUIET
      ERROR_QUIET
   )
   if(_cmp_result EQUAL 0)
      set(_needs_copy FALSE)
   endif()
endif()

if(_needs_copy)
   get_filename_component(_dst_dir "${DST}" DIRECTORY)
   if(NOT "${_dst_dir}" STREQUAL "")
      file(MAKE_DIRECTORY "${_dst_dir}")
   endif()
   execute_process(
      COMMAND "${CMAKE_COMMAND}" -E copy "${SRC}" "${DST}"
      RESULT_VARIABLE _copy_result
   )
   if(NOT _copy_result EQUAL 0)
      message(FATAL_ERROR "Failed to copy '${SRC}' -> '${DST}' (exit ${_copy_result})")
   endif()
   message(STATUS "Updated ${DST}")

   if(DEFINED MARKER_DIR AND NOT "${MARKER_DIR}" STREQUAL "" AND DEFINED MARKER_NAME AND NOT "${MARKER_NAME}" STREQUAL "")
      file(TO_CMAKE_PATH "${DST}" _dst_norm)
      if(_dst_norm MATCHES "^(.*/store/[^/]+)/.+$")
         set(_store_os_root "${CMAKE_MATCH_1}")
         file(MAKE_DIRECTORY "${MARKER_DIR}")
         file(WRITE "${MARKER_DIR}/${MARKER_NAME}" "${_store_os_root}")
      endif()
   endif()
endif()
