cmake_minimum_required(VERSION 4.1)
project(Minigin)
include(FetchContent)

if(CMAKE_CXX_COMPILER_CLANG_SCAN_DEPS MATCHES "NOTFOUND")
  message(WARNING "clang-scan-deps not found, C++ module dependency scanning will be disabled")
  set(CMAKE_CXX_SCAN_FOR_MODULES OFF CACHE BOOL "Disable C++ module scanning" FORCE)
endif()

list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake")

# Add the common dependencies interface library
add_library(common_dependencies INTERFACE)

# add glm
find_package(glm CONFIG QUIET)
if(NOT glm_FOUND)
  FetchContent_Declare(
    glm
    URL https://github.com/g-truc/glm/releases/download/1.0.3/glm-1.0.3.zip
    DOWNLOAD_NO_PROGRESS ON
    DOWNLOAD_DIR ${CMAKE_BINARY_DIR}/downloads
    SYSTEM
  )
  set(GLM_BUILD_LIBRARY OFF) # We only need the headers
  FetchContent_MakeAvailable(glm)
endif()

# Add SDL3
find_package(SDL3 3.4 CONFIG QUIET)
if(NOT SDL3_FOUND)
  if (WIN32)
    FetchContent_Declare(
      SDL3
      URL https://www.libsdl.org/release/SDL3-devel-3.4.22-VC.zip
      DOWNLOAD_NO_PROGRESS ON
      DOWNLOAD_DIR ${CMAKE_BINARY_DIR}/downloads
    )
    FetchContent_MakeAvailable(SDL3)
    list(PREPEND CMAKE_PREFIX_PATH "${sdl3_SOURCE_DIR}")
    find_package(SDL3 CONFIG REQUIRED)
  else()
    FetchContent_Declare(
      SDL3
      GIT_REPOSITORY https://github.com/libsdl-org/SDL.git
      GIT_TAG release-3.4.22
      GIT_SHALLOW TRUE
    )
    set(SDL_TEST_LIBRARY OFF)
    FetchContent_MakeAvailable(SDL3)
  endif()
endif()

# We only need ttf and otf support
set(SDLTTF_HARFBUZZ OFF)
set(SDLTTF_PLUTOSVG OFF)
# Add SDL3_ttf
find_package(SDL3_ttf 3.2.2 CONFIG QUIET)
if(NOT SDL3_ttf_FOUND)
  if (WIN32)
    FetchContent_Declare(
      SDL3_ttf
      URL https://www.libsdl.org/projects/SDL_ttf/release/SDL3_ttf-devel-3.2.2-VC.zip
      DOWNLOAD_NO_PROGRESS ON
      DOWNLOAD_DIR ${CMAKE_BINARY_DIR}/downloads
    )
    FetchContent_MakeAvailable(SDL3_ttf)
    list(PREPEND CMAKE_PREFIX_PATH "${sdl3_ttf_SOURCE_DIR}")
    find_package(SDL3_ttf CONFIG REQUIRED)
  else()
    FetchContent_Declare(
      SDL3_ttf
      GIT_REPOSITORY https://github.com/libsdl-org/SDL_ttf.git
      GIT_TAG release-3.2.2
      GIT_SHALLOW TRUE
      GIT_SUBMODULES ""
    )
    set(SDL3TTF_INSTALL OFF)
    if(EMSCRIPTEN)
      set(SDL3TTF_USE_SYSTEM_FREETYPE ON)
      set(SDL3TTF_VENDORED OFF)
      add_compile_options(-sUSE_FREETYPE=1)
      add_link_options(-sUSE_FREETYPE=1)
    endif()
    FetchContent_MakeAvailable(SDL3_ttf)
  endif()
endif()

# Add Visual Leak Detector if available
if (MSVC)
  find_package(VLD)
  if(TARGET VLD::VLD)
    target_link_libraries(common_dependencies INTERFACE "$<$<CONFIG:Debug>:VLD::VLD>")
  endif()
endif()

# Add steam if available
find_package(Steamworks QUIET)

target_link_libraries(common_dependencies INTERFACE
  SDL3::SDL3
  SDL3_ttf::SDL3_ttf
  glm::glm-header-only
)

add_subdirectory(Minigin)
