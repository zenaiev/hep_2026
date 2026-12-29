cmake_minimum_required(VERSION 3.25)
project(zpeak
  VERSION 1.0.0
  DESCRIPTION "Toy Z -> mu mu mass peak with ROOT and Fortran"
  LANGUAGES CXX Fortran)

# Optimised build with debug information, unless the user asks for another one.
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
  set(CMAKE_BUILD_TYPE RelWithDebInfo CACHE STRING "Build type" FORCE)
endif()

include(GNUInstallDirs)
include(CTest) # enables testing and "ctest -T memcheck"

find_package(ROOT REQUIRED COMPONENTS Core RIO Hist Gpad Physics MathCore)

# --- Fortran part: no ROOT needed ---------------------------------------
add_library(zpeak_kinematics STATIC src/kinematics.f90)
target_include_directories(zpeak_kinematics PUBLIC include)
set_target_properties(zpeak_kinematics PROPERTIES POSITION_INDEPENDENT_CODE ON)

# --- C++ part: generator and fit ----------------------------------------
add_library(zpeak_core STATIC src/Generator.cpp src/PeakFit.cpp)
target_compile_features(zpeak_core PUBLIC cxx_std_17)
target_link_libraries(zpeak_core
  PUBLIC zpeak_kinematics ROOT::Hist ROOT::Physics ROOT::MathCore)

# --- Program --------------------------------------------------------------
add_executable(zpeak app/main.cpp)
target_link_libraries(zpeak PRIVATE zpeak_core ROOT::RIO ROOT::Gpad)

# --- Tests ----------------------------------------------------------------
if(BUILD_TESTING)
  add_subdirectory(tests)
endif()

# --- Installation ---------------------------------------------------------
install(TARGETS zpeak RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})
install(FILES LICENSE DESTINATION ${CMAKE_INSTALL_DOCDIR})

# --- Documentation: cmake --build <dir> --target docs ---------------------
find_package(Doxygen QUIET)
if(DOXYGEN_FOUND)
  set(DOXYGEN_USE_MDFILE_AS_MAINPAGE README.md)
  doxygen_add_docs(docs README.md include src app)
endif()
