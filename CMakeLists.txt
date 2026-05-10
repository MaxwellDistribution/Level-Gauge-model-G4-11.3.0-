#----------------------------------------------------------------------------
# Setup the project
cmake_minimum_required(VERSION 3.6 FATAL_ERROR)
project(main)

#----------------------------------------------------------------------------
# Find Geant4 package, activating all available UI and Vis drivers by default
# You can set WITH_GEANT4_UIVIS to OFF via the command line or ccmake/cmake-gui
# to build a batch mode only executable
#
option(WITH_GEANT4_UIVIS "Build example with Geant4 UI and Vis drivers" ON)
if(WITH_GEANT4_UIVIS)
  find_package(Geant4 REQUIRED ui_all vis_all)
else()
  find_package(Geant4 REQUIRED)
endif()

#----------------------------------------------------------------------------
# Setup Geant4 include directories and compile definitions
# Setup include directory for this project
#
include(${Geant4_USE_FILE})
include_directories(${PROJECT_SOURCE_DIR}/include)


#----------------------------------------------------------------------------
# Locate sources and headers for this project
# NB: headers are included so they will show up in IDEs
#
file(GLOB sources ${PROJECT_SOURCE_DIR}/src/*.cc)
file(GLOB headers ${PROJECT_SOURCE_DIR}/include/*.hh)
file(COPY ${PROJECT_SOURCE_DIR}/geometry/Detector_stand_ascii.stl DESTINATION ${CMAKE_BINARY_DIR}/)
file(COPY ${PROJECT_SOURCE_DIR}/geometry/Side_imitation_ascii.stl DESTINATION ${CMAKE_BINARY_DIR}/)
file(COPY ${PROJECT_SOURCE_DIR}/geometry/Detector_holder_ascii.stl DESTINATION ${CMAKE_BINARY_DIR}/)
file(COPY ${PROJECT_SOURCE_DIR}/geometry/Source_ascii.stl DESTINATION ${CMAKE_BINARY_DIR}/)


#----------------------------------------------------------------------------
# Find ROOT package and its components
find_package(ROOT REQUIRED COMPONENTS Core RIO Hist Gui)
if(ROOT_FOUND)
  message(STATUS "ROOT found: ${ROOT_VERSION}")
  include_directories(${ROOT_INCLUDE_DIRS})
  link_directories(${ROOT_LIBRARY_DIR})
else()
  message(FATAL_ERROR "ROOT not found. Please install CERN ROOT and set up environment.")
endif()

#----------------------------------------------------------------------------
# Add the executable, and link it to the Geant4 libraries
#
add_executable(main main.cc ${sources} ${headers})
target_link_libraries(main ${Geant4_LIBRARIES} ${ROOT_LIBRARIES})

#----------------------------------------------------------------------------
#
# Checks whether a "data" directory exists at the place GEANT4 wants to save
# the root files. 
# If it does not exist, this will lead to errors when you run the simulation
#
SET(directory "../data")
IF(EXISTS ${directory})
       message("-- Data directory exists (needed for the root outputs)")
else() 
       file(MAKE_DIRECTORY ${directory})
       message("-- Create Data directory (needed for the root outputs)")
endif()

#----------------------------------------------------------------------------
# Copy all scripts to the build directory
#
set(SCRIPTS
 # oneSingleEnergy.mac
  vis.mac
  init.mac
  init_vis.mac
  run1.mac
  run0.mac
  runtest0.mac
  runtest.mac
  runtest1.mac
  runtest2.mac
  runtest3.mac
  runtest4.mac
  lineartest.mac
  lineartest1.mac
  lineartest2.mac
  lineartestsimplified.mac
  lineartestsimplified1.mac
  lineartestsimplified2.mac
  lineartestsimplified01.mac
  lineartestsimplified02.mac
  lineartestsimplified03.mac
  linearflux35.mac
  linearflux34.mac
  )

foreach(_script ${SCRIPTS})
  configure_file(
    ${PROJECT_SOURCE_DIR}/${_script}
    ${PROJECT_BINARY_DIR}/${_script}
    COPYONLY
    )
endforeach()

#----------------------------------------------------------------------------
# Install the executable to 'bin' directory under CMAKE_INSTALL_PREFIX
#
install(TARGETS main DESTINATION bin)


