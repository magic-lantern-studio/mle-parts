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

# Stop if cmake version is below 3.15 (for "cmake --install")
cmake_minimum_required(VERSION 3.15 FATAL_ERROR)

# Project name
project(ivactor VERSION 1.0.0 LANGUAGES NONE)

include(ExternalProject)

# Each flavor is built as a CMake project of its own, in a subdirectory of the
# build directory. They cannot be added with add_subdirectory() because they
# define targets with the same names.
set(IVACTOR_FLAVORS rehearsal inventor runtime)

add_custom_target("uninstall" COMMENT "Uninstall installed files")

foreach(flavor IN LISTS IVACTOR_FLAVORS)
  set(name ivactor_${flavor})
  set(flavor_build ${CMAKE_CURRENT_BINARY_DIR}/${name})

  ExternalProject_Add(
    ${name}
    SOURCE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/${name}
    BINARY_DIR ${flavor_build}
    CMAKE_ARGS
      -DCMAKE_BUILD_TYPE=${CMAKE_BUILD_TYPE}
      -DCMAKE_INSTALL_PREFIX=${CMAKE_INSTALL_PREFIX}
      -DCMAKE_PREFIX_PATH=${CMAKE_PREFIX_PATH}
      -DCMAKE_EXPORT_COMPILE_COMMANDS=${CMAKE_EXPORT_COMPILE_COMMANDS}
    BUILD_ALWAYS ON
    INSTALL_COMMAND "")

  # Install the flavor with the "install" target, not as part of the build.
  install(CODE
    "execute_process(
       COMMAND \"${CMAKE_COMMAND}\" --install \"${flavor_build}\" --prefix \"\${CMAKE_INSTALL_PREFIX}\"
       RESULT_VARIABLE result)
     if(NOT result EQUAL 0)
       message(FATAL_ERROR \"Installing ${name} failed\")
     endif()")

  add_custom_command(
    TARGET "uninstall"
    POST_BUILD
    COMMENT "Uninstall ${name}"
    COMMAND ${CMAKE_COMMAND} --build ${flavor_build} --target uninstall)
endforeach()
