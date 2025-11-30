# --- Master CMakeLists.txt Template ---

# Set the minimum required CMake version
cmake_minimum_required(VERSION 3.16...3.27)

# Set the project name (!!! CHANGE THIS LINE !!!)
project(HelloWorld)

#----------------------------------------------------------------------------
# Find Geant4 package
#
find_package(Geant4 REQUIRED ui_all vis_all)

#----------------------------------------------------------------------------
# Locate sources and headers for this project
#
file(GLOB sources ${PROJECT_SOURCE_DIR}/src/*.cc)
file(GLOB headers ${PROJECT_SOURCE_DIR}/include/*.hh)

#----------------------------------------------------------------------------
# Add the executable, use our local headers, and link it to the Geant4 libraries
#
# ${PROJECT_NAME} automatically uses the name you set on Line 6
# (!!! CHANGE THE .cc FILE NAME IF YOURS IS DIFFERENT !!!)
#
add_executable(${PROJECT_NAME} HelloWorld.cc ${sources} ${headers})

# Tell the project where to find your local include files
target_include_directories(${PROJECT_NAME} PRIVATE 
  ${PROJECT_SOURCE_DIR}/include
  ${Geant4_INCLUDE_DIRS}
)

# Link your project against the Geant4 libraries
target_link_libraries(${PROJECT_NAME} PRIVATE ${Geant4_LIBRARIES})

#----------------------------------------------------------------------------
# Copy macro (.mac) and other scripts to the build directory
#
set(G4_SCRIPTS
  init_vis.mac
  run1.mac
  run2.mac
  vis.mac
)

foreach(_script ${G4_SCRIPTS})
  # Check if the file exists before configuring
  if(EXISTS ${PROJECT_SOURCE_DIR}/${_script})
    configure_file(
      ${PROJECT_SOURCE_DIR}/${_script}
      ${PROJECT_BINARY_DIR}/${_script}
      COPYONLY
    )
  endif()
endforeach()