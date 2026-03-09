cmake_minimum_required(VERSION 3.14)

include(cmake/prelude.cmake)

project(
    cmake-conan-template
    VERSION 0.1.0
    DESCRIPTION "A template for modern C++ projects created using cmake-init, with Conan as a package manager"
    HOMEPAGE_URL "https://cory.tech"
    LANGUAGES CXX
)

include(cmake/project-is-top-level.cmake)
include(cmake/variables.cmake)

# ---- Declare library ----

add_library(
    cmake-conan-template_lib OBJECT
    source/lib.cpp
)

target_include_directories(
    cmake-conan-template_lib ${warning_guard}
    PUBLIC
    "\$<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/source>"
)

target_compile_features(cmake-conan-template_lib PUBLIC cxx_std_20)

find_package(fmt REQUIRED)
target_link_libraries(cmake-conan-template_lib PRIVATE fmt::fmt)

# ---- Declare executable ----

add_executable(cmake-conan-template_exe source/main.cpp)
add_executable(cmake-conan-template::exe ALIAS cmake-conan-template_exe)

set_property(TARGET cmake-conan-template_exe PROPERTY OUTPUT_NAME cmake-conan-template)

target_compile_features(cmake-conan-template_exe PRIVATE cxx_std_20)

target_link_libraries(cmake-conan-template_exe PRIVATE cmake-conan-template_lib)

# ---- Install rules ----

if(NOT CMAKE_SKIP_INSTALL_RULES)
  include(cmake/install-rules.cmake)
endif()

# ---- Developer mode ----

if(NOT cmake-conan-template_DEVELOPER_MODE)
  return()
elseif(NOT PROJECT_IS_TOP_LEVEL)
  message(
      AUTHOR_WARNING
      "Developer mode is intended for developers of cmake-conan-template"
  )
endif()

include(cmake/dev-mode.cmake)
