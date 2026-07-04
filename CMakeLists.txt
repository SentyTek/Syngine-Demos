# ╒═════════════════════ CMakeLists.txt ═╕
# │ Syngine                              │
# │ Created 2025-08-05                   │
# ├──────────────────────────────────────┤
# │ Copyright (c) SentyTek 2025-2026     │
# │ Licensed under the MIT License       │
# ╰──────────────────────────────────────╯
# root/CMakeLists.txt

cmake_minimum_required(VERSION 3.10)
project(SyngineDemo)
set(EXECUTABLE_NAME ${PROJECT_NAME})
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_CXX_STANDARD 20)
set_property(GLOBAL PROPERTY USE_FOLDERS ON "Enable folder grouping in IDEs")

# Enable top-level CTest integration so subdirectory tests are discoverable by IDE tooling.
include(CTest)

# Set the current year for copyright notices
set(CURRENT_YEAR 2026)

# Set the install prefix based on platform
if(UNIX AND NOT APPLE)
    set(CMAKE_INSTALL_PREFIX "$ENV{HOME}/.local" CACHE INTERNAL "")
else()
    set(CMAKE_INSTALL_PREFIX "${CMAKE_BINARY_DIR}" CACHE INTERNAL "")
endif()

if(APPLE)
# set the minimum deployment version for the asset compiler
# there's nothing stopping us from going earlier than 26.0 Tahoe as far as I know
    set(MINIMUM_MACOS_VERSION 26.0)
    # set the bundle identifier for xcode
    set(BUNDLE_IDENTIFIER "com.sentytek.synginedemo")
endif()

# Enable making a Windows executable if on Windows
if(WIN32)
    set(CMAKE_WIN32_EXECUTABLE ON)
endif()

# set the output directory for built objects.
# This makes sure that the dynamic library goes into the build directory automatically.
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/$<CONFIGURATION>")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/$<CONFIGURATION>")

# Add engine first
add_subdirectory(engine)

# Add the game
add_subdirectory(game)

# And finally the editor
# add_subdirectory(editor)

set_target_properties(${EXECUTABLE_NAME} PROPERTIES RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/$<CONFIGURATION>/bin")
