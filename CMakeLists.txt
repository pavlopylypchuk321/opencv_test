cmake_minimum_required(VERSION 3.10) # OpenCV typically requires a recent CMake
project(ShapeDetector CXX)

set(CMAKE_CXX_STANDARD 17) # Required for <filesystem>
set(CMAKE_CXX_STANDARD_REQUIRED True)

# Find OpenCV package
# If OpenCV is installed in a non-standard location, you might need to set OpenCV_DIR
find_package(OpenCV REQUIRED)

# Include OpenCV directories
include_directories(${OpenCV_INCLUDE_DIRS})

# Add the executable target
add_executable(shape_detector main.cpp)

# Link the executable against OpenCV libraries
target_link_libraries(shape_detector ${OpenCV_LIBS})

# Optional: Add compiler warnings (good practice)
if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU" OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  target_compile_options(shape_detector PRIVATE -Wall -Wextra -pedantic)
endif()