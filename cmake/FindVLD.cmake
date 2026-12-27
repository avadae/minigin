#[=======================================================================[.rst:
FindVLD
-------

Finds Visual Leak Detector (VLD) on Windows/MSVC and defines the
``VLD::VLD`` imported target.

Cache variables:
  ``VLD_ROOT``      - Root installation directory (defaults to Program Files)
  ``VLD_INCLUDE_DIR`` - Directory containing ``vld.h``
  ``VLD_LIBRARY``     - Path to ``vld.lib``
#]=======================================================================]

include_guard(GLOBAL)

if(NOT WIN32 OR NOT MSVC)
  include(FindPackageHandleStandardArgs)
  find_package_handle_standard_args(VLD
    REASON_FAILURE_MESSAGE "Visual Leak Detector is only supported on WIN32 with MSVC."
  )
  return()
endif()

set(_vld_pf32_var "ProgramFiles(x86)")
set(_vld_pf32 "$ENV{${_vld_pf32_var}}")
if(NOT _vld_pf32)
  set(_vld_pf32 "$ENV{ProgramFiles}")
endif()

if(CMAKE_SIZEOF_VOID_P EQUAL 8)
  set(_vld_arch_dir "Win64")
else()
  set(_vld_arch_dir "Win32")
endif()

set(VLD_ROOT "${_vld_pf32}/Visual Leak Detector" CACHE PATH "Visual Leak Detector installation root")

find_path(VLD_INCLUDE_DIR
  NAMES vld.h
  HINTS
    "${VLD_ROOT}"
    ENV VLD_ROOT
  PATH_SUFFIXES include
)

find_library(VLD_LIBRARY
  NAMES vld
  HINTS
    "${VLD_ROOT}"
    ENV VLD_ROOT
  PATH_SUFFIXES
    "lib/${_vld_arch_dir}"
    lib
)

include(FindPackageHandleStandardArgs)
find_package_handle_standard_args(VLD
  REQUIRED_VARS VLD_LIBRARY VLD_INCLUDE_DIR
)

mark_as_advanced(VLD_ROOT VLD_INCLUDE_DIR VLD_LIBRARY)

if(VLD_FOUND AND NOT TARGET VLD::VLD)
  add_library(VLD::VLD UNKNOWN IMPORTED)
  set_target_properties(VLD::VLD PROPERTIES
    IMPORTED_LOCATION "${VLD_LIBRARY}"
    INTERFACE_INCLUDE_DIRECTORIES "${VLD_INCLUDE_DIR}"
  )
endif()