// Project Bakerman - Technology Demo for Syngine
// Engine initialization and main loop
// (C) SentyTek 2026

#include "Syngine/Syngine.h"

#include <string>

#include "Game.h"

using namespace Syngine;

int AppMain(int argc, char* argv[]) {
    std::string gameName = "Syngine Demo";
    Syngine::EngineConfig config   = { .gameName     = gameName,
                                       .windowWidth  = 1280,
                                       .windowHeight = 720 };

    Syngine::RendererConfig rConfig = { .useShadows      = true,
                                        .shadowDist      = 500,
                                        .vsync           = true,
                                        .usePseudoCamera = false };

    Syngine::DebugModes debugConfig = { .Enabled = false, };

    // Create game
    Syngine::Core engine(config);
    engine.Initialize(rConfig);
    engine.SetDebugMode(debugConfig);
    engine.SetSimulationState(true);
    Window::SetTitle("Syngine Demo v26w27a");

    LuaManager::AddFunction(
        "setDefaultObjectsDisabled",
        std::function<void(bool)>(Game::setDefaultSpawnObjects),
        "game");

    // run after setting up my own bindings
    engine.RunLua();

    // Make the player object and editor camera
    Game::MakeDefaults();

    // Register inputs
    InputAction::RegisterAction("game.createBox",
                                "Create Box",
                                "game",
                                KeyBinding(Syngine::Keycode::NUM_1),
                                { .onPressed = Game::CreateBox });
    InputAction::RegisterAction("game.createSphere",
                                "Create Sphere",
                                "game",
                                KeyBinding(Syngine::Keycode::NUM_2),
                                { .onPressed = Game::CreateSphere });
    InputAction::RegisterAction("game.togglePlayer",
                                "Toggle Player",
                                "game",
                                KeyBinding(Syngine::Keycode::ESCAPE),
                                { .onPressed = Game::ToggleSim });

    InputAction::RegisterAction("game.toggleDaylightCycle",
                                "Toggle Daylight Cycle",
                                "game",
                                KeyBinding(Keycode::P),
                                { .onPressed = Game::ToggleDLC });

    /*InputAction::RegisterAction("game.sunDirLeft",
                                "Sun Direction Left",
                                "game",
                                KeyBinding(Syngine::Keycode::LEFT),
                                { .onPressed = Game::SunDirLeft });
    InputAction::RegisterAction("game.sunDirRight",
                                "Sun Direction Right",
                                "game",
                                KeyBinding(Syngine::Keycode::RIGHT),
                                { .onPressed = Game::SunDirRight });*/

    InputAction::RegisterAction("game.turnObj",
                                "Turn Object",
                                "game",
                                KeyBinding(Syngine::Keycode::UP),
                                { .onPressed = Game::TurnObj });
    InputAction::RegisterAction("game.moveObj",
                                "Move Object",
                                "game",
                                KeyBinding(Syngine::Keycode::DOWN),
                                { .onPressed = Game::MoveObj });

    InputAction::RegisterAction("game.mugsomeone",
                                "Mug Someone",
                                "game",
                                KeyBinding(Syngine::Scancode::NUM_3),
                                { .onPressed = Game::AddMug });

    InputAction::RegisterAction(
        "game.reset",
        "Reset Scene",
        "game",
        KeyBinding(KeyShortcut(Syngine::Keycode::R, Keymod::LEFT_CONTROL)), // Ctrl+R
        { .onPressed = Game::Reset });

    InputAction::RegisterAction(
        "debug.crash",
        "Crash",
        "debug",
        KeyBinding(KeyShortcut(Syngine::Keycode::F12,
                               Keymod::LEFT_SHIFT | Keymod::LEFT_CONTROL |
                                   Keymod::LEFT_ALT)), // Ctrl+Shift+Alt+F12
        { .onPressed = []() {
            int* p = nullptr;
            *p     = 42;
        } });

    Window::SetMouseCursorVisible(false);


    // The extra accumulator here is because currently the engine cannot call
    // onto game code per update, so we need to accumulate time and call the
    // game update function at a fixed timestep here instead.
    Logger::Info("Starting event loop", false);
    if (!Game::player) Logger::Fatal("Player object failed to initialize!");
    CameraComponent* activeCamera =
        Game::player->GetComponent<CameraComponent>();
    float accumulator = 0.0f;
    float tickLength = 1.0f / 60.0f; // 60 updates per second
    while (engine.IsRunning()) {
        Profiler::Reset();
        {
            SYN_PROFILE_SCOPE("MainLoop")
            engine.HandleEvents();
            engine.Update();
            
            accumulator += Core::deltaTime;
            if (accumulator > tickLength) {
                Game::Update();
                accumulator = 0.0f;
            }

            engine.Render(activeCamera);
        }
    }

    // Cleanup
    Syngine::Registry::Clear();
    Renderer::RemoveAllPrograms();
    return 0;
}
