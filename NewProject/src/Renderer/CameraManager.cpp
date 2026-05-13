#include "CameraManager.h"


CameraManager::Camera CameraManager::camera_Main;


void CameraManager::init(float width, float height)
{
    camera_Main = {
glm::vec3(0.0f, 5.0f, 15.0f), // position - further away and higher
glm::vec3(0.0f, 0.0f, 0.0f),  // target (look at origin)
glm::vec3(0.0f, 1.0f, 0.0f),  // up direction
45.0f,                        // field of view
width / height,               // aspect ratio
0.1f,                         // near plane
100.0f                        // far plane
    };
}
