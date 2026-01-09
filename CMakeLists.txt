cmake_minimum_required(VERSION 3.10)
project(DragonZone)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find SDL2
find_package(SDL2 REQUIRED)
find_package(SDL2_ttf REQUIRED)

# Include directories
include_directories(${SDL2_INCLUDE_DIRS})

# Source files
set(SOURCES dragon_zone.cpp)

# Executable
add_executable(dragon_zone ${SOURCES})

# Link libraries
target_link_libraries(dragon_zone ${SDL2_LIBRARIES} SDL2_ttf)

# Compiler flags
if(CMAKE_COMPILER_IS_GNUCXX)
    target_compile_options(dragon_zone PRIVATE -Wall -Wextra)
endif()
