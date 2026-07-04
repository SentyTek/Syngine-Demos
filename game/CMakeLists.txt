# ╒═════════════════════ CMakeLists.txt ═╕
# │ Syngine                              │
# │ Created 2025-08-05                   │
# ├──────────────────────────────────────┤
# │ Copyright (c) SentyTek 2025-2026     │
# │ Licensed under the MIT License       │
# ╰──────────────────────────────────────╯
# CMakeLists.txt for the game (root/game/CMakeLists.txt)

set(GAME_DIR "${CMAKE_CURRENT_SOURCE_DIR}")
set(GAME_ASSET_DIR "${CMAKE_SOURCE_DIR}/assets")

include(${SYNGINE_SOURCE_DIR}/cmake/GameConfig.cmake)

# Invoke the engine to build the game
SyngineGame(${EXECUTABLE_NAME}
    SOURCES
        src/main.cpp
        src/Game.cpp
)
