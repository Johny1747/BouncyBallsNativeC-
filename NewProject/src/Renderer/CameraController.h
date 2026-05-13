#pragma once

#include "CameraManager.h"
#include "../Input/Input.h"
#include <../glm/gtx/transform.hpp>
#include <../glm/gtc/matrix_transform.hpp>
#include <cmath>

namespace CameraController {

    float cameraSpeed = 2.5f;
    float rotationSpeed = 45.0f; // degrees per second

    void UpdateCamera(float deltaTime) {
        glm::vec3 forward = glm::normalize(CameraManager::camera_Main.target - CameraManager::camera_Main.position);
        glm::vec3 right = glm::normalize(glm::cross(forward, CameraManager::camera_Main.up));

        // Movement controls
        if (Input::IsKeyPressed(SDL_SCANCODE_W)) {
            CameraManager::camera_Main.position += forward * cameraSpeed * deltaTime;
            CameraManager::camera_Main.target += forward * cameraSpeed * deltaTime;
        }
        if (Input::IsKeyPressed(SDL_SCANCODE_S)) {
            CameraManager::camera_Main.position -= forward * cameraSpeed * deltaTime;
            CameraManager::camera_Main.target -= forward * cameraSpeed * deltaTime;
        }
        if (Input::IsKeyPressed(SDL_SCANCODE_A)) {
            CameraManager::camera_Main.position -= right * cameraSpeed * deltaTime;
            CameraManager::camera_Main.target -= right * cameraSpeed * deltaTime;
        }
        if (Input::IsKeyPressed(SDL_SCANCODE_D)) {
            CameraManager::camera_Main.position += right * cameraSpeed * deltaTime;
            CameraManager::camera_Main.target += right * cameraSpeed * deltaTime;
        }
        if (Input::IsKeyPressed(SDL_SCANCODE_E)) {
            CameraManager::camera_Main.position.y += cameraSpeed * deltaTime;
            CameraManager::camera_Main.target.y += cameraSpeed * deltaTime;
        }
        if (Input::IsKeyPressed(SDL_SCANCODE_Q)) {
            CameraManager::camera_Main.position.y -= cameraSpeed * deltaTime;
            CameraManager::camera_Main.target.y -= cameraSpeed * deltaTime;
        }

        // Rotation controls (around world Y-axis)
        float yawRadians = glm::radians(rotationSpeed * deltaTime);
        glm::vec3 direction = CameraManager::camera_Main.target - CameraManager::camera_Main.position;

        if (Input::IsKeyPressed(SDL_SCANCODE_LEFT)) {
            glm::mat4 rotation = glm::rotate(yawRadians, CameraManager::camera_Main.up);
            direction = glm::vec3(rotation * glm::vec4(direction, 0.0f));
            CameraManager::camera_Main.target = CameraManager::camera_Main.position + direction;
        }
        if (Input::IsKeyPressed(SDL_SCANCODE_RIGHT)) {
            glm::mat4 rotation = glm::rotate(-yawRadians, CameraManager::camera_Main.up);
            direction = glm::vec3(rotation * glm::vec4(direction, 0.0f));
            CameraManager::camera_Main.target = CameraManager::camera_Main.position + direction;
        }
        
    }
}
