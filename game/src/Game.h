#pragma once
#include "Syngine/ECS/GameObject.h"
#include "Syngine/Syngine.h"
#include <vector>

namespace Game {
    void CreateFloor(); // Press F
    void CreateBox();   // Press 1
    void CreateSphere(); // Press 2
    void ToggleSim();    // Press Esc

    void SunDirLeft();   // Press Left Arrow
    void SunDirRight();  // Press Right Arrow

    void TurnObj(); // Press up
    void MoveObj(); // Press down

    void MakeDefaults();

    void ZoneEnter(Syngine::GameObject* obj);
    void ZoneExit(Syngine::GameObject* obj);

    void Reset();

    void AddMug();
    Syngine::GameObject* AddSphereButBetter(float off);

    void setDefaultSpawnObjects(bool disabled);

    void ToggleDLC();

    void Update();

    extern Syngine::GameObject* player;
    extern std::vector<Syngine::GameObject*> cubes;
    extern std::vector<Syngine::GameObject*> allObjs;
    extern bool                              spawnObjectsOnStart;
    extern bool                              daylightCycleEnabled;
} // namespace Game
