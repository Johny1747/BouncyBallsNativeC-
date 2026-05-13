// GameManager.cpp - updated version with grid
//#pragma once
#include "GameManager.h"
#include "../Input/Input.h"
#include "../Renderer/Renderer.h"
#include "../Renderer/CameraManager.h"
#include "../Graphics/Grid.h"
#include "../Renderer/Renderer.h"
#include "../Renderer/CameraController.h"
#include "../Renderer/Draw.h"
#include "../Physics/Physics.h"

#include <iostream>

namespace GameManager {

    bool keyDetected = false;

    void SpawnRandomBalls(int count) {
        for (int i = 0; i < count; i++) {
            float x = ((rand() % 100) / 100.0f - 0.5f) * 4.0f;  // -2 to 2
            float y = 2.0f + (rand() % 100) / 10.0f;             // 2 to 12
            float z = ((rand() % 100) / 100.0f - 0.5f) * 4.0f;  // -2 to 2

            float radius = 0.1f + (rand() % 50) / 500.0f;        // 0.1 to 0.2

            float r = (rand() % 100) / 100.0f;
            float g = (rand() % 100) / 100.0f;
            float b = (rand() % 100) / 100.0f;

            Physics::SpawnBall({x, y, z}, {0, 0, 0}, radius, {r, g, b, 1.0f});
        }
    }

    void Init() {
        Graphics::InitGrid(10.0f, 1.0f);

        // Initialize physics system
        Physics::InitPhysics();

        // Spawn initial balls
        SpawnRandomBalls(20);
    }

    void Update() {
        // Game logic
        keyDetected = Input::IsKeyPressed(SDL_SCANCODE_SPACE);

        // B key to respawn balls
        static bool bKeyWasPressed = false;
        bool bKeyPressed = Input::IsKeyPressed(SDL_SCANCODE_B);
        if (bKeyPressed && !bKeyWasPressed) {
            Physics::ClearBalls();
            SpawnRandomBalls(20);
        }
        bKeyWasPressed = bKeyPressed;

        float deltaTime = 1.0f / 60.0f;
        CameraController::UpdateCamera(deltaTime);

        // Update physics simulation
        Physics::UpdatePhysics(deltaTime);

        if (keyDetected) {
            Renderer::SetColor(1.0f, 1.0f, 0.0f, 1.0f); // Yellow
        }
        else {
            Renderer::SetColor(0.2f, 0.8f, 0.3f, 1.0f); // Green
        }
    }

    void Render()
    {

        // Draw scene elements
        glm::mat4 view = CameraManager::camera_Main.GetViewMatrix();
        glm::mat4 proj = CameraManager::camera_Main.GetProjectionMatrix();
        glm::mat4 viewProj = proj * view;

        // Create a grid with simple draw line commands
        Draw::DrawGrid(0.5f, 100.0f);

        // Render physics balls
        Physics::RenderBalls();
        
    }

    void Shutdown() {
        std::cout << "GameManager Shutdown\n";
    }

} // namespace GameManager
