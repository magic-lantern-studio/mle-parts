# Unit tests of the Magic Lantern parts (the Inventor media references, roles,
# sets, stage and actors), built against the installed libraries of one
# flavor of the Runtime Engine and of the parts.
#
#   cmake -S . -B build -DPARTS_FLAVOR=rehearsal -DCMAKE_BUILD_TYPE=Debug \
#         -DCMAKE_PREFIX_PATH="$MLE_ROOT;$COIN_ROOT"
#   cmake --build build
#   ctest --test-dir build --output-on-failure
#
# The libraries of the parts are modules: they are linked with no library and
# their undefined symbols are resolved by the program that loads them. The
# test program is linked the way the rehearsal player (mle-players) is: with
# the Runtime Engine, Coin, SoXt, FreeImage and the modules of the roles,
# media references, sets and stage, and also the image media reference and
# the 2D image role, which the tests use as base classes; the other modules
# (the actors) are loaded by mlLoadDSO. (The carriers are only headers.)

cmake_minimum_required(VERSION 3.10 FATAL_ERROR)

project(libParts-test VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(PARTS_FLAVOR "rehearsal" CACHE STRING "Flavor to test: runtime, rehearsal or inventor")
set_property(CACHE PARTS_FLAVOR PROPERTY STRINGS runtime rehearsal inventor)
if (NOT PARTS_FLAVOR MATCHES "^(runtime|rehearsal|inventor)$")
  message(FATAL_ERROR "PARTS_FLAVOR must be runtime, rehearsal or inventor")
endif()
message(STATUS "Testing the ${PARTS_FLAVOR} parts")

if (DEFINED ENV{MLE_ROOT})
  message(STATUS "MLE_ROOT=" $ENV{MLE_ROOT})
else()
  message(STATUS "MLE_ROOT NOT SET")
  set(ENV{MLE_ROOT} "/opt/MagicLantern")
  message(STATUS "Using " $ENV{MLE_ROOT})
endif()
set(PARTS_LIB_DIR $ENV{MLE_ROOT}/lib/${PARTS_FLAVOR})

find_package(GTest REQUIRED)
find_package(Threads REQUIRED)
find_package(X11 REQUIRED)

# A Debug library has the postfix d (libmlertd.so, Mle3dRoled.so).
if (CMAKE_BUILD_TYPE STREQUAL "Debug")
  set(PARTS_POSTFIX d)
else()
  set(PARTS_POSTFIX "")
endif()

# The Runtime Engine and the Core libraries.
set(CORE_LIBS mlert)
if (PARTS_FLAVOR STREQUAL "runtime")
  list(APPEND CORE_LIBS dpp playprint dwp mlmath mlutil)
else()
  list(APPEND CORE_LIBS dwp mlmath mlutil)
endif()
foreach(lib ${CORE_LIBS})
  string(TOUPPER ${lib} upper)
  if (CMAKE_BUILD_TYPE STREQUAL "Debug")
    set(names ${lib}d ${lib})
  else()
    set(names ${lib} ${lib}d)
  endif()
  if (lib STREQUAL "mlert")
    set(hint ${PARTS_LIB_DIR})
  else()
    set(hint $ENV{MLE_ROOT}/lib)
  endif()
  find_library(${upper}_LIBRARY NAMES ${names} HINTS ${hint} NO_DEFAULT_PATH)
  if (NOT ${upper}_LIBRARY)
    message(FATAL_ERROR
      "Could not find lib${lib} in ${hint}. Install mle-core-util, "
      "mle-core-math, mle-core-dwp, mle-core-dpp and mle-core-mlert into MLE_ROOT first.")
  endif()
  message(STATUS "Using ${${upper}_LIBRARY}")
  list(APPEND CORE_LIBRARIES ${${upper}_LIBRARY})
endforeach()

# Coin, SoXt and FreeImage.
find_library(COIN_LIBRARY NAMES Coin)
find_library(SOXT_LIBRARY NAMES SoXt)
find_library(FREEIMAGE_LIBRARY NAMES freeimage)
find_path(COIN_INCLUDE_DIR Inventor/SoDB.h)
find_path(SOXT_INCLUDE_DIR Inventor/Xt/SoXt.h)
find_library(XT_LIBRARY NAMES Xt)
# Motif (which SoXt uses) must be loaded before Xt: it replaces the vendor
# shell of Xt, and with Xt first SoXt fails with an X error (BadWindow).
find_library(XM_LIBRARY NAMES Xm)
foreach(var COIN_LIBRARY SOXT_LIBRARY FREEIMAGE_LIBRARY COIN_INCLUDE_DIR SOXT_INCLUDE_DIR
    XM_LIBRARY XT_LIBRARY)
  if (NOT ${var})
    message(FATAL_ERROR "${var} not found: install Coin, SoXt, FreeImage, Motif and Xt, "
      "and give their prefix in CMAKE_PREFIX_PATH")
  endif()
  message(STATUS "Using ${${var}}")
endforeach()

# The parts that the program is linked with, as the rehearsal player is, and
# MleImageMediaRef and Mle2dImgRole, which the tests derive from.
set(PARTS_LINKED Mle3dRole Mle2dRole Mle2dImgRole Mle3dColorMapMediaRef
  Mle3dModelMediaRef Mle3dTextureMapMediaRef MleImageMediaRef Mle3dSet Mle2dSet
  MleIvStage)
foreach(part ${PARTS_LINKED})
  set(file ${part}${PARTS_POSTFIX}.so)
  if (NOT EXISTS ${PARTS_LIB_DIR}/${file})
    message(FATAL_ERROR "Could not find ${PARTS_LIB_DIR}/${file}. "
      "Install the props, mediaref, roles, sets, stages and actors of mle-parts into MLE_ROOT first.")
  endif()
  # The modules have no soname and no lib prefix: they are linked by file
  # name (-l:file), and found at run time through LD_LIBRARY_PATH.
  list(APPEND PARTS_LIBRARIES -l:${file})
endforeach()

add_compile_definitions(
  MLE_NOT_UTIL_DLL
  MLE_NOT_MATH_DLL
  MLE_NOT_DWP_DLL
  MLE_NOT_RUNTIME_DLL
  MLE_NOT_PROPERTY_DLL
  MLE_NOT_CARRIER_DLL
  MLE_NOT_2DROLE_DLL
  MLE_NOT_3DROLE_DLL
  MLE_NOT_2DIMAGEROLE_DLL
  MLE_NOT_2DSET_DLL
  MLE_NOT_3DCAMERACARRIER_DLL
  MLE_NOT_3DCOLORMAPCARRIER_DLL
  MLE_NOT_3DMODELCARRIER_DLL
  MLE_NOT_3DTEXTUREMAPCARRIER_DLL
  MLE_NOT_3DTRANSFORMCARRIER_DLL
  MLE_NOT_3DSET_DLL
  MLE_NOT_IVSTAGE_DLL
  MLE_NOT_3DMODELMEDIAREF_DLL
  MLE_NOT_3DCOLORMAPMEDIAREF_DLL
  MLE_NOT_3DTEXTUREMAPMEDIAREF_DLL
  MLE_NOT_2DIMAGEMEDIAREF_DLL
  MLE_INTERNAL
  ML_MATH_DEBUG=0
  ML_FIXED_POINT=0
  $<$<CONFIG:Debug>:MLE_DEBUG>
  $<$<CONFIG:Debug>:DEBUG>)
if (PARTS_FLAVOR STREQUAL "runtime")
  add_compile_definitions(MLE_DIGITAL_PLAYPRINT)
elseif (PARTS_FLAVOR STREQUAL "rehearsal")
  add_compile_definitions(MLE_REHEARSAL MLE_DIGITAL_WORKPRINT)
else()
  add_compile_definitions(MLE_DIGITAL_WORKPRINT)
endif()

set(PARTS_TESTS
  libpartstest/libpartstest.cxx
  libpartstest/fixtures.cxx
  libpartstest/testModules.cxx
  libpartstest/testMediaRefs.cxx
  libpartstest/testImageRole.cxx
  libpartstest/testRole3d.cxx
  libpartstest/testCarriers.cxx
  libpartstest/testSet3d.cxx
  libpartstest/testSet2d.cxx
  libpartstest/testActors3d.cxx)
if (PARTS_FLAVOR STREQUAL "runtime")
  list(APPEND PARTS_TESTS title/runtime/mltables.cxx)
endif()

add_library(partstest SHARED ${PARTS_TESTS})
target_include_directories(partstest PRIVATE
  include
  libpartstest
  $ENV{MLE_ROOT}/include
  ${COIN_INCLUDE_DIR}
  ${SOXT_INCLUDE_DIR}
  $<TARGET_PROPERTY:GTest::gtest,INTERFACE_INCLUDE_DIRECTORIES>)
target_compile_definitions(partstest PRIVATE
  PARTS_FLAVOR="${PARTS_FLAVOR}"
  PARTS_LIB_DIR="${PARTS_LIB_DIR}"
  PARTS_POSTFIX="${PARTS_POSTFIX}"
  PARTS_TEST_MEDIA="${CMAKE_CURRENT_SOURCE_DIR}/media")

# Each property header compiles alone, and again with propdef.h after it. These
# are not checked: the animation and character registries need media references
# that are not on Linux, the geometry web property uses a function that MleActor
# no longer has, and the myprop headers are templates to copy and fill in.
file(GLOB PROPERTY_HEADERS RELATIVE ${CMAKE_CURRENT_SOURCE_DIR}/../../../props/common/include
  ${CMAKE_CURRENT_SOURCE_DIR}/../../../props/common/include/mle/*.h)
list(REMOVE_ITEM PROPERTY_HEADERS mle/3danimrp.h mle/3dcharrp.h mle/3dgeorwp.h
  mle/myprop1p.h mle/myprop2p.h mle/myprop3p.h)
foreach(header ${PROPERTY_HEADERS})
  get_filename_component(name ${header} NAME_WE)
  set(source ${CMAKE_CURRENT_BINARY_DIR}/propertyHeaders/${name}.cxx)
  file(WRITE ${source} "#include \"${header}\"\n#include \"mle/propdef.h\"\n")
  list(APPEND PROPERTY_HEADER_SOURCES ${source})
endforeach()
add_library(propertyHeaders OBJECT ${PROPERTY_HEADER_SOURCES})
target_include_directories(propertyHeaders PRIVATE $ENV{MLE_ROOT}/include)

# The unit test runner. --no-as-needed keeps the libraries that only the
# modules use (Coin, SoXt, FreeImage), as a title does.
add_executable(exampleProgram exampleProgram/exampleProgram.cxx)
target_include_directories(exampleProgram PRIVATE include)
target_link_options(exampleProgram PRIVATE -Wl,--no-as-needed -L${PARTS_LIB_DIR})
target_link_libraries(exampleProgram
  partstest
  ${PARTS_LIBRARIES}
  ${CORE_LIBRARIES}
  ${SOXT_LIBRARY}
  ${COIN_LIBRARY}
  ${FREEIMAGE_LIBRARY}
  ${XM_LIBRARY}
  ${XT_LIBRARY}
  X11::X11
  GTest::gtest
  ${CMAKE_DL_LIBS}
  Threads::Threads)

# Register each test with ctest, so a failure is reported for the test that
# failed and tests can be selected with "ctest -R".
include(GoogleTest)
enable_testing()
get_filename_component(COIN_LIB_DIR ${COIN_LIBRARY} DIRECTORY)
get_filename_component(SOXT_LIB_DIR ${SOXT_LIBRARY} DIRECTORY)
gtest_discover_tests(exampleProgram
  DISCOVERY_TIMEOUT 30
  PROPERTIES ENVIRONMENT
    "MLE_ROOT=$ENV{MLE_ROOT};LD_LIBRARY_PATH=${PARTS_LIB_DIR}:$ENV{MLE_ROOT}/lib:${COIN_LIB_DIR}:${SOXT_LIB_DIR}")
