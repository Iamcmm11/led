cmake_minimum_required(VERSION 3.22)

#
# This file is generated only once,
# and is not re-generated if converter is called multiple times.
#
# User is free to modify the file as much as necessary
#

# Setup compiler settings
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS ON)


# Define the build type
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE "Debug")
endif()

# Set the project name
set(CMAKE_PROJECT_NAME led)

# Enable compile command to ease indexing with e.g. clangd
set(CMAKE_EXPORT_COMPILE_COMMANDS TRUE)

# Core project settings
project(${CMAKE_PROJECT_NAME})
message("Build type: " ${CMAKE_BUILD_TYPE})

# Enable CMake support for ASM and C languages
enable_language(C ASM)

# Create an executable object type
add_executable(${CMAKE_PROJECT_NAME})

# Add STM32CubeMX generated sources
add_subdirectory(cmake/stm32cubemx)

# Link directories setup
target_link_directories(${CMAKE_PROJECT_NAME} PRIVATE
    # Add user defined library search paths
)

# Add sources to executable
target_sources(${CMAKE_PROJECT_NAME} PRIVATE
    # Add user sources here
)

# Add include paths
target_include_directories(${CMAKE_PROJECT_NAME} PRIVATE
    # Add user defined include paths
)

# Add project symbols (macros)
target_compile_definitions(${CMAKE_PROJECT_NAME} PRIVATE
    # Add user defined symbols
)

# Remove wrong libob.a library dependency when using cpp files
list(REMOVE_ITEM CMAKE_C_IMPLICIT_LINK_LIBRARIES ob)

# Add linked libraries
target_link_libraries(${CMAKE_PROJECT_NAME}
    stm32cubemx

    # Add user defined libraries
)
# =======================================================================================
# LibXR Log Configuration (Must be set BEFORE including LibXR.CMake)
# =======================================================================================
set(LIBXR_PRINTF_BUFFER_SIZE 512)  # 增大 printf 缓冲区 (默认128)
set(XR_LOG_MESSAGE_MAX_LEN 256)    # 增大日志消息长度 (默认64)

# Add LibXR
include(${CMAKE_CURRENT_LIST_DIR}/cmake/LibXR.CMake)

# =======================================================================================
# Stage A: Project Architecture Scaffold (directory layout only)
# =======================================================================================

# Ensure architecture directories exist even before any user cpp/hpp is added.
set(ARCHITECTURE_DIRS
    ${CMAKE_CURRENT_SOURCE_DIR}/application
    ${CMAKE_CURRENT_SOURCE_DIR}/managers
    ${CMAKE_CURRENT_SOURCE_DIR}/modules
    ${CMAKE_CURRENT_SOURCE_DIR}/docs
    ${CMAKE_CURRENT_SOURCE_DIR}/docs/architecture
    ${CMAKE_CURRENT_SOURCE_DIR}/utils
    ${CMAKE_CURRENT_SOURCE_DIR}/utils/CMake
)

foreach(ARCH_DIR IN LISTS ARCHITECTURE_DIRS)
    if(NOT IS_DIRECTORY "${ARCH_DIR}")
        file(MAKE_DIRECTORY "${ARCH_DIR}")
    endif()
endforeach()

# =======================================================================================
# Stage B: Layered build graph (module -> managers -> application)
# =======================================================================================

# Align with h743_robot_arm style utility macro location.
include(${CMAKE_CURRENT_SOURCE_DIR}/utils/CMake/tools.cmake OPTIONAL)

# Create layered targets.
add_subdirectory(modules)
add_subdirectory(managers)
add_subdirectory(application)

# =======================================================================================
# Stage C: Link layered architecture into firmware executable
# =======================================================================================

if(TARGET application)
    target_link_libraries(${CMAKE_PROJECT_NAME} application)
endif()

# =======================================================================================
# Stage D: Runtime entry remains in User/app_main.cpp, while task implementation
#          lives in application/managers/modules for clean separation.
# =======================================================================================
