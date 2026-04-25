

cmake_minimum_required(VERSION 3.10)
project(ComplexNumber)

set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Set compiler flags
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wextra -O2")

# Create the executable
add_executable(code main.cpp)

# Include the current directory for header files
target_include_directories(code PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

