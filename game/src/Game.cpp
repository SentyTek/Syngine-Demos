#include "Game.h"
#include "Syngine/Syngine.h"
#include "bx/math.h"

#include <string>
#include <vector>

using namespace Syngine;

#define MESH_BUNDLE std::string("meshes/meshes.spk")
#define BILL_BUNDLE std::string("imgs/imgs.spk")

Syngine::GameObject* Game::player = nullptr;
std::vector<Syngine::GameObject*> Game::cubes;
std::vector<Syngine::GameObject*> Game::allObjs;
bool                              Game::spawnObjectsOnStart = true;
bool                              Game::daylightCycleEnabled = false;

// Component creation functions
// Linked as callbacks to input manager
void Game::CreateFloor() { // Press F
    if (!Game::spawnObjectsOnStart) return;
    GameObject* house         = new GameObject("House", "texture");
    auto*       t = house->AddComponent<Syngine::TransformComponent>();
    t->SetPosition(0.007f, 2.35f, -11.09f);
    t->SetRotationEuler(0.f, -90.f, 0.f);
    Syngine::RigidbodyParameters params = {
        .shape           = PhysicsShapes::MESH,
        .mass            = 0.0f,
        .friction        = 0.8f,
        .restitution     = 0.1f,
        .shapeParameters = {},
        .motionType      = JPH::EMotionType::Static,
        .layer           = Layers::NON_MOVING
    };

    house->AddComponent<Syngine::MeshComponent>(MESH_BUNDLE, std::string("housetest.glb"));
    house->AddComponent<Syngine::RigidbodyComponent>(params);

    GameObject* floor = new GameObject("Floor", "texture");
    floor->AddComponent<Syngine::TransformComponent>();
    floor->AddComponent<Syngine::MeshComponent>(MESH_BUNDLE, std::string("ground_w_road.glb"));
    floor->AddComponent<Syngine::RigidbodyComponent>(params);

    float pos[3] = { 0.007f, 3.5f, -11.09f };
    float size[3] = { 3.0f, 3.0f, 3.0f };
    GameObject* zone = new GameObject("HouseZone");
    zone->AddComponent<Syngine::TransformComponent>();
    zone->AddComponent<ZoneComponent>(ZoneShape::BOX, pos, size);
    zone->GetComponent<ZoneComponent>()->OnEnter = ZoneEnter;
    zone->GetComponent<ZoneComponent>()->OnExit = ZoneExit;
}

void Game::ZoneEnter(Syngine::GameObject* obj) {
    if (*obj == *player) {
        Syngine::Logger::Info("Player entered house");
    }
}

void Game::ZoneExit(Syngine::GameObject* obj) {
    if (*obj == *player) {
        Syngine::Logger::Info("Player exited house");
    }
}

void Game::CreateBox() { // Press 1
    std::string modelPath = "cube.glb";
    GameObject* cube = new GameObject("cube", "default");

    // Full extents (L, W, H)
    std::vector<float> boxExtents = { 1.0f, 1.0f, 1.0f };
    Syngine::RigidbodyParameters params     = {
            .shape           = PhysicsShapes::BOX,
            .mass            = 0.0f,
            .friction        = 0.7f,
            .restitution     = 0.02f,
            .shapeParameters = boxExtents,
            .motionType      = JPH::EMotionType::Dynamic,
            .layer           = Layers::MOVING
    };

    auto* tComp = cube->AddComponent<Syngine::TransformComponent>();
    if (tComp) {
        tComp->SetPosition(0.0f, 10.0f, 0.0f);
        tComp->SetScale(1.0f, 1.0f, 1.0f); // originally 2x, but turns out the cube was already 2x in the model, so set to 1.0 to avoid giant 4x cube
    }

    cube->AddComponent<Syngine::MeshComponent>(MESH_BUNDLE, modelPath, false);
    cube->AddComponent<Syngine::RigidbodyComponent>(params);

    Game::cubes.push_back(cube); // Store reference to cube for testing purposes
    Game::allObjs.push_back(cube);
}

Syngine::GameObject* Game::AddSphereButBetter(float off) { // Press 2
    std::string modelPath = "sphere.glb";
    GameObject* sphere    = new GameObject("sphere", "default");
    auto* tComp = sphere->AddComponent<Syngine::TransformComponent>();

    std::vector<float> sphereExtents = { // Full extents for sphere shape (diameter)
        1.0f
    };
    Syngine::RigidbodyParameters sphereParams = {
        .shape       = PhysicsShapes::SPHERE,
        .mass        = 0.0f, // Static body
        .friction    = 0.7f,
        .restitution = 0.02f,
        .shapeParameters = sphereExtents,
        .motionType = JPH::EMotionType::Dynamic,
        .layer = Layers::MOVING
    };

    // Pos and scale are relative to parent
    if (tComp) tComp->SetPosition(0.0f, sphere->GetParent() ? off : 10.f, 0.0f);
    sphere->AddComponent<Syngine::MeshComponent>(MESH_BUNDLE, modelPath, false);
    sphere->AddComponent<Syngine::RigidbodyComponent>(sphereParams);

    Game::allObjs.push_back(sphere);

    return sphere;
}

void Game::ToggleSim() {
    bool NewSimState = !Core::Get()->GetSimulationState();
    Core::Get()->SetSimulationState(NewSimState);
    Window::SetMouseCursorVisible(!NewSimState);
}

void Game::MakeDefaults() {
    player = new GameObject("player");
    player->AddComponent<Syngine::TransformComponent>()->SetPosition(
        0.0f, 20.0f, 0.0f);
    auto* cam = player->AddComponent<Syngine::CameraComponent>();
    player->AddComponent<Syngine::PlayerComponent>(cam);
    CreateFloor();
}

void Game::SunDirLeft() {
    float currentDir[3];
    // Get the current direction VECTOR, not degrees.
    Renderer::GetSunDirection(currentDir);

    float rotationSpeed = -60.0f; // degrees per second
    float angleRad      = bx::toRad(rotationSpeed * Core::deltaTime);

    // Rotate around the world's X axis. This simulates the sun rising/setting.
    float    mtx[16];
    bx::mtxRotateX(mtx, angleRad);

    bx::Vec3 dirVec = bx::load<bx::Vec3>(currentDir);
    dirVec          = bx::mul(dirVec, mtx);
    dirVec          = bx::normalize(dirVec);

    float finalDir[3] = { dirVec.x, dirVec.y, dirVec.z };
    Renderer::SetSunDirection(finalDir);
}

void Game::SunDirRight() {
    float currentDir[3];
    // Get the current direction VECTOR, not degrees.
    Renderer::GetSunDirection(currentDir);

    float rotationSpeed = 3.0f; // degrees per second
    float angleRad      = bx::toRad(rotationSpeed * Core::deltaTime);

    // Rotate around the world's X axis. This simulates the sun rising/setting.
    float    mtx[16];
    bx::mtxRotateX(mtx, angleRad);

    bx::Vec3 dirVec = bx::load<bx::Vec3>(currentDir);
    dirVec          = bx::mul(dirVec, mtx);
    dirVec          = bx::normalize(dirVec);

    float finalDir[3] = { dirVec.x, dirVec.y, dirVec.z };
    Renderer::SetSunDirection(finalDir);
}

void Game::TurnObj() {
    for (auto* cube : cubes) {
        if (cube) {
            auto* rbc = cube->GetComponent<Syngine::RigidbodyComponent>();
            if (rbc) {
                const float torque[3] = { 0.0f, 30000000.0f, 0.0f }; // Rotate around Y axis
                rbc->AddTorque(torque);
                Syngine::Logger::Log("DID THE THING");
            }
        }
    }
}

void Game::MoveObj() {
    for (auto* cube : cubes) {
        if (cube) {
            auto* rbc = cube->GetComponent<Syngine::RigidbodyComponent>();
            if (rbc) {
                const float force[3] = { 0.0f, 10000000.0f, 0.0f }; // Up direction
                rbc->AddForce(force);
            }
        }
    }
}

void Game::AddMug() {
    GameObject* mug = new GameObject("mug", "default");
    mug->AddComponent<MeshComponent>(MESH_BUNDLE, "mug.glb", false);
    auto* t = mug->AddComponent<TransformComponent>();
    t->SetPosition(0.f, 10.f, 0.f);
    constexpr float SCALE = 0.5f; // The mug model is pretty big, so scale it down to avoid giant mug
    t->SetScale(SCALE, SCALE, SCALE); // The mug model is pretty big, so scale it
                                   // down to avoid giant mug

    std::vector<CompoundShapePart> parts;
    CompoundShapePart              body = {
                     .shape           = PhysicsShapes::CYLINDER,
                     .shapeParameters = { 1.0f * SCALE, 1.0f * SCALE }, // radius, halfHeight
                     .position        = { 0.f, 0.0f, 0.f },
                     .rotation        = { 0.f, 0.f, 0.f, 1.f } // identity
    };
    parts.push_back(body);

    CompoundShapePart handle = {
                     .shape           = PhysicsShapes::CYLINDER,
                     .shapeParameters = { 0.7f * SCALE, 0.1f * SCALE}, // radius, halfHeight
                     .position        = { 1.0f * SCALE, 0.f, 0.f },
                     .rotation        = { 0.7071067811865476f, 0.f, 0.f, 0.7071067811865476f } // 90 degrees on X axis (normalized)
    };
    parts.push_back(handle);

    Syngine::RigidbodyParameters mugParams = {
        .shape           = Syngine::PhysicsShapes::COMPOUND,
        .mass            = 1.f,
        .friction        = 0.7f,
        .restitution     = 0.02f,
        .shapeParameters = {}, // Not used for compound
        .motionType      = JPH::EMotionType::Dynamic,
        .layer           = Syngine::Layers::MOVING,
        .compoundParts   = parts
    };

    mug->AddComponent<RigidbodyComponent>(mugParams);
    Game::allObjs.push_back(mug);
}

void Game::CreateSphere() {
    Game::AddSphereButBetter(0.f);
}

void Game::Reset() {
    // Delete all objects except the player and floor
    for (auto* obj : allObjs) {
        if (obj && *obj != *player) {
            delete obj;
        }
    }
    cubes.clear();
    allObjs.clear();
}

void Game::setDefaultSpawnObjects(bool disabled) {
    spawnObjectsOnStart = !disabled;
}

void Game::ToggleDLC() {
    daylightCycleEnabled = !daylightCycleEnabled;
}

void Game::Update() {
    if (daylightCycleEnabled) {
        SunDirRight();
    }
}
