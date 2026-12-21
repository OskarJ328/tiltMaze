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

set(CMAKE_C_LINK_FLAGS "${CMAKE_C_LINK_FLAGS} -u _printf_float")

# Define the build type
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE "Debug")
endif()

# Set the project name
set(CMAKE_PROJECT_NAME tiltMaze)

# Enable compile command to ease indexing with e.g. clangd
set(CMAKE_EXPORT_COMPILE_COMMANDS TRUE)

# Core project settings
project(${CMAKE_PROJECT_NAME})
message("Build type: " ${CMAKE_BUILD_TYPE})

# Enable CMake support for ASM and C languages
enable_language(C ASM)

# Create an executable object type
add_executable(${CMAKE_PROJECT_NAME}
    gameEngine/src/renderer.c
    gameEngine/src/assetManager.c
    gameEngine/src/map.c
    gameEngine/src/sprite.c
    gameEngine/src/tile.c
    gameEngine/src/input.c
    gameEngine/src/imu.c
    gameEngine/src/debug.c
    gameEngine/src/assets.c
    gameEngine/src/physicsManager.c
    gameEngine/src/background.c
    gameEngine/src/ball.c
    libraries/src/button.c
    libraries/src/joystick.c
    libraries/src/ili9341.c
    libraries/src/my_delay.c
    libraries/src/fonts.c
    libraries/src/MPU6050.c
    libraries/src/my_uart.c
    games/tiltMaze/src/game.c
    games/tiltMaze/src/menu.c
    games/tiltMaze/src/gameplay.c
    games/tiltMaze/src/pauseMenu.c
    games/tiltMaze/src/gameOver.c
    games/tiltMaze/src/ui.c
    games/tiltMaze/src/gameplayRenderer.c
    games/tiltMaze/src/menu_settings.c
    games/tiltMaze/src/stylePicker.c
    games/tiltMaze/src/mapPicker.c
    games/tiltMaze/src/statistics.c
    games/tiltMaze/src/menu_statistics.c
)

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
    gameEngine/inc
    libraries/inc
    games/tiltMaze/inc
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
