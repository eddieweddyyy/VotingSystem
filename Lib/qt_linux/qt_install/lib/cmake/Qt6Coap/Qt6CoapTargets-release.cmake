#----------------------------------------------------------------
# Generated CMake target import file for configuration "Release".
#----------------------------------------------------------------

# Commands may need to know the format version.
set(CMAKE_IMPORT_FILE_VERSION 1)

# Import target "Qt6::Coap" for configuration "Release"
set_property(TARGET Qt6::Coap APPEND PROPERTY IMPORTED_CONFIGURATIONS RELEASE)
set_target_properties(Qt6::Coap PROPERTIES
  IMPORTED_LINK_DEPENDENT_LIBRARIES_RELEASE "Qt6::Network"
  IMPORTED_LOCATION_RELEASE "${_IMPORT_PREFIX}/lib/libQt6Coap.so.6.9.2"
  IMPORTED_SONAME_RELEASE "libQt6Coap.so.6"
  )

list(APPEND _cmake_import_check_targets Qt6::Coap )
list(APPEND _cmake_import_check_files_for_Qt6::Coap "${_IMPORT_PREFIX}/lib/libQt6Coap.so.6.9.2" )

# Commands beyond this point should not need to know the version.
set(CMAKE_IMPORT_FILE_VERSION)
