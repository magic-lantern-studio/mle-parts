# COPYRIGHT_BEGIN
#
# The MIT License (MIT)
#
# Copyright (c) 2026 Wizzer Works
#
# Permission is hereby granted, free of charge, to any person obtaining a copy
# of this software and associated documentation files (the "Software"), to deal
# in the Software without restriction, including without limitation the rights
# to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
# copies of the Software, and to permit persons to whom the Software is
# furnished to do so, subject to the following conditions:
#
# The above copyright notice and this permission notice shall be included in all
# copies or substantial portions of the Software.
#
# THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
# IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
# FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
# AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
# LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
# OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
# SOFTWARE.
#
#  For information concerning this header file, contact Mark S. Millard,
#  of Wizzer Works at msm@wizzerworks.com.
#
#  More information concerning Wizzer Works may be found at
#
#      http://www.wizzerworks.com
#
# COPYRIGHT_END

# Stop if cmake version is below 3.10
cmake_minimum_required(VERSION 3.10 FATAL_ERROR)

# Project name and enable C++ support
project(MlePackages VERSION 1.0.0 LANGUAGES CXX)

# Require C++17
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Install to /opt/MagicLantern unless -DCMAKE_INSTALL_PREFIX is given.
if (CMAKE_INSTALL_PREFIX_INITIALIZED_TO_DEFAULT)
  set(CMAKE_INSTALL_PREFIX "/opt/MagicLantern" CACHE PATH
      "Install path prefix" FORCE)
endif()

# Check for Magic Lantern environment variables
if (DEFINED ENV{MLE_ROOT})
  message(STATUS "MLE_ROOT=" $ENV{MLE_ROOT})
else()
  message(STATUS "MLE_ROOT NOT SET")
  set(ENV{MLE_ROOT} "/opt/MagicLantern")
  message(STATUS "Using " $ENV{MLE_ROOT})
endif()

set(MLE_PACKAGES_DIR ${CMAKE_CURRENT_SOURCE_DIR}/../../common)

# The utility, math and runtime headers must be installed in MLE_ROOT.
include_directories(
  ${MLE_PACKAGES_DIR}/include
  $ENV{MLE_ROOT}/include)

# The definitions of the msvc17 project (float configurations), except that
# ML_MATH_DEBUG is 0 in Debug too: it must match the Linux math library.
add_compile_definitions(
  MLE_NOT_MATH_DLL
  MLE_NOT_RUNTIME_DLL
  MLE_NOT_DLL
  ML_FIXED_POINT=0
  ML_MATH_DEBUG=0
  $<$<CONFIG:Debug>:MLE_DEBUG>)

set(MLE_PACKAGES
  align avoidsph banker behavlib cohere gvehicle path pe separate simpmass
  sphobs spiral stabiliz steermas vehicle wander wraptest)

foreach(name ${MLE_PACKAGES})
  list(APPEND MLE_PACKAGES_SOURCES ${MLE_PACKAGES_DIR}/src/${name}.cxx)
  list(APPEND MLE_PACKAGES_HEADERS ${MLE_PACKAGES_DIR}/include/mle/${name}.h)
endforeach()

add_library(pkgsStatic STATIC ${MLE_PACKAGES_SOURCES})

set_target_properties(pkgsStatic PROPERTIES
  OUTPUT_NAME pkgs
  DEBUG_POSTFIX "d")

# Install the library (the runtime libraries live in lib/runtime)
install(TARGETS pkgsStatic DESTINATION lib/runtime)
install(FILES ${MLE_PACKAGES_HEADERS} DESTINATION include/mle)

# Uninstall library and header files
add_custom_target("uninstall" COMMENT "Uninstall installed files")
add_custom_command(
  TARGET "uninstall"
  POST_BUILD
  COMMENT "Uninstall files with install_manifest.txt"
  COMMAND xargs rm -vf < install_manifest.txt || echo Nothing in
          install_manifest.txt to be uninstalled!)
