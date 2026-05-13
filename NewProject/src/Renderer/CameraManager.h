#pragma once
#include <../glm/glm.hpp>
#define GLM_ENABLE_EXPERIMENTAL 
#include <../glm/gtc/matrix_transform.hpp>


// No point, but will be handy later




class CameraManager 
{
public:

    struct Camera {
        glm::vec3 position;
        glm::vec3 target;
        glm::vec3 up;

        float fov;
        float aspect;
        float nearPlane;
        float farPlane;

        glm::mat4 GetViewMatrix() const {
            return glm::lookAt(position, target, up);
        }

        glm::mat4 GetProjectionMatrix() const {
            return glm::perspective(glm::radians(fov), aspect, nearPlane, farPlane);
        }
    };




    static void init(float width, float height);
    static Camera camera_Main;



};




