
#include "Grid.h"
#include <GL/glew.h>
#include <vector>
#include <glm/glm.hpp>


namespace Graphics {
    unsigned int gridVAO = 0;
    unsigned int gridVBO = 0;
    unsigned int gridShader = 0;
    int gridVertexCount = 0;  // Fixed: was lineVertexCount


    const char* vertexSrc = R"(
        #version 330 core
        layout (location = 0) in vec3 aPos;
        uniform mat4 u_View;
        uniform mat4 u_Projection;
        void main() {
            gl_Position = u_Projection * u_View * vec4(aPos, 1.0);
        }
    )";

    const char* fragmentSrc = R"(
        #version 330 core
        out vec4 FragColor;
        uniform vec4 u_GridColor;
        void main() {
            FragColor = u_GridColor;
        }
    )";

    void InitGrid(float size, float step) {
        std::vector<glm::vec3> lines;

        // Generate grid lines centered at origin
        for (float i = -size; i <= size; i += step) {
            // Lines parallel to Z axis (varying X position)
            lines.push_back(glm::vec3(i, 0.0f, -size)); // start point
            lines.push_back(glm::vec3(i, 0.0f, size));  // end point

            // Lines parallel to X axis (varying Z position)
            lines.push_back(glm::vec3(-size, 0.0f, i)); // start point
            lines.push_back(glm::vec3(size, 0.0f, i));  // end point
        }

        gridVertexCount = static_cast<int>(lines.size());

        glGenVertexArrays(1, &gridVAO);
        glGenBuffers(1, &gridVBO);

        glBindVertexArray(gridVAO);
        glBindBuffer(GL_ARRAY_BUFFER, gridVBO);
        glBufferData(GL_ARRAY_BUFFER, lines.size() * sizeof(glm::vec3), lines.data(), GL_STATIC_DRAW);
        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(glm::vec3), (void*)0);
        glEnableVertexAttribArray(0);

        // Compile vertex shader
        GLuint vert = glCreateShader(GL_VERTEX_SHADER);
        glShaderSource(vert, 1, &vertexSrc, nullptr);
        glCompileShader(vert);

        // Check for compilation errors
        int success;
        char infoLog[512];
        glGetShaderiv(vert, GL_COMPILE_STATUS, &success);
        if (!success) {
            glGetShaderInfoLog(vert, 512, nullptr, infoLog);
        }

        // Compile fragment shader
        GLuint frag = glCreateShader(GL_FRAGMENT_SHADER);
        glShaderSource(frag, 1, &fragmentSrc, nullptr);
        glCompileShader(frag);

        // Check for compilation errors
        glGetShaderiv(frag, GL_COMPILE_STATUS, &success);
        if (!success) {
            glGetShaderInfoLog(frag, 512, nullptr, infoLog);
        }

        // Link shader program
        gridShader = glCreateProgram();
        glAttachShader(gridShader, vert);
        glAttachShader(gridShader, frag);
        glLinkProgram(gridShader);

        // Check for linking errors
        glGetProgramiv(gridShader, GL_LINK_STATUS, &success);
        if (!success) {
            glGetProgramInfoLog(gridShader, 512, nullptr, infoLog);
        }

        glDeleteShader(vert);
        glDeleteShader(frag);
    }

    void DrawGrid(const glm::mat4& view, const glm::mat4& projection,
                  float r, float g, float b, float a) {
        glUseProgram(gridShader);
        
        // Apply view and projection matrices separately for better flexibility
        GLuint viewLoc = glGetUniformLocation(gridShader, "u_View");
        GLuint projLoc = glGetUniformLocation(gridShader, "u_Projection");
        GLuint colorLoc = glGetUniformLocation(gridShader, "u_GridColor");
        
        glUniformMatrix4fv(viewLoc, 1, GL_FALSE, &view[0][0]);
        glUniformMatrix4fv(projLoc, 1, GL_FALSE, &projection[0][0]);
        glUniform4f(colorLoc, r, g, b, a);
        
        glBindVertexArray(gridVAO);
        glDrawArrays(GL_LINES, 0, gridVertexCount);
    }

    void ShutdownGrid() {
        glDeleteBuffers(1, &gridVBO);
        glDeleteVertexArrays(1, &gridVAO);
        glDeleteProgram(gridShader);
        
        gridVAO = 0;
        gridVBO = 0;
        gridShader = 0;
        gridVertexCount = 0;
    }
}