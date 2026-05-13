#pragma once
// src/Graphics/Grid.h
#include <glm/glm.hpp>

namespace Graphics {

    // Grid rendering variables (defined in Grid.cpp)
    extern unsigned int gridVAO;
    extern unsigned int gridVBO;
    extern unsigned int gridShader;
    extern int gridVertexCount;

    /**
     * @brief Initialize the grid rendering system
     * @param size Half-extent of the grid in world units (default: 10.0f)
     * @param step Distance between grid lines (default: 1.0f)
     */
    void InitGrid(float size = 10.0f, float step = 1.0f);

    /**
     * @brief Draw the grid with specified view and projection matrices
     * @param view View matrix from camera
     * @param projection Projection matrix from camera
     * @param r Red component of grid color (default: 0.3f)
     * @param g Green component of grid color (default: 0.3f)
     * @param b Blue component of grid color (default: 0.3f)
     * @param a Alpha component of grid color (default: 1.0f)
     */
    void DrawGrid(const glm::mat4& view, const glm::mat4& projection,
                  float r = 0.3f, float g = 0.3f, float b = 0.3f, float a = 1.0f);

    /**
     * @brief Shutdown and cleanup grid resources
     */
    void ShutdownGrid();
}
