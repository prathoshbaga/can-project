cmake_minimum_required(VERSION 3.14)
project(can_interface_concrete VERSION 1.0.0 LANGUAGES CXX)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Add compiler warnings
if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# Include directories
include_directories(${PROJECT_SOURCE_DIR}/include)

# Source files
set(SOURCES
    src/CANInterfaceBase.cpp
    src/CANTypeA.cpp
    src/CANTypeB.cpp
    src/CANTypeC.cpp
    src/CANTypeD.cpp
    src/CANTypeE.cpp
)

# Create library
add_library(can_interface STATIC ${SOURCES})
target_include_directories(can_interface PUBLIC 
    $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)

# Complete example executable
add_executable(example example/example.cpp)
target_link_libraries(example PRIVATE can_interface)

# Enable testing
enable_testing()

# Add tests subdirectory
add_subdirectory(tests)

# Installation rules
install(TARGETS can_interface
    ARCHIVE DESTINATION lib
    LIBRARY DESTINATION lib
)

install(DIRECTORY include/
    DESTINATION include
    FILES_MATCHING PATTERN "*.hpp"
)

# Print build information
message(STATUS "===========================================")
message(STATUS "CAN Interface Concrete Implementation")
message(STATUS "===========================================")
message(STATUS "C++ Standard: ${CMAKE_CXX_STANDARD}")
message(STATUS "Build Type: ${CMAKE_BUILD_TYPE}")
message(STATUS "===========================================")