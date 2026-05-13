#include "Renderer.h"
#include <GL/glew.h>
#include <iostream>
#include <vector>
#include "../Graphics/Grid.h"
#include "../Renderer/CameraManager.h"
#include "../Game/GameManager.h"
#include "../Core/Application.h"


#include <../glm/glm.hpp>
#include <../glm/gtc/matrix_transform.hpp>
#include <../glm/gtc/type_ptr.hpp>



namespace Renderer {

    static float currentColor[4] = { 1.0f, 0.0f, 0.0f, 1.0f }; // Default red
    void SetColor(float r, float g, float b, float a) {
        currentColor[0] = r;
        currentColor[1] = g;
        currentColor[2] = b;
        currentColor[3] = a;
    }

    struct TriangleData {
        float x, y, z;
        float r, g, b, a;
    };
    struct LineData {
        float x1, y1, z1;
        float x2, y2, z2;
        float r, g, b, a;
    };



    static std::vector<TriangleData> triangleQueue;
    static std::vector<LineData> lineQueue;


    GLuint VAO = 0;
    GLuint VBO = 0;
    GLuint EBO = 0;
    GLuint shaderProgram = 0;




    static GLint colorLocation = -1;

    const char* vertexShaderSource = R"(
        #version 330 core
        layout (location = 0) in vec3 aPos;
        layout (location = 1) in vec3 aNormal;

        uniform mat4 u_View;
        uniform mat4 u_Projection;
        uniform mat4 u_Model;

        out vec3 FragPos;
        out vec3 Normal;

        void main() {
            FragPos = vec3(u_Model * vec4(aPos, 1.0));
            Normal = mat3(transpose(inverse(u_Model))) * aNormal; // transform normal
            gl_Position = u_Projection * u_View * vec4(FragPos, 1.0);
}
    )";

    const char* fragmentShaderSource = R"(
      #version 330 core
        in vec3 FragPos;
        in vec3 Normal;

        out vec4 FragColor;

        uniform vec4 u_Color;
        uniform vec3 u_LightPos;

        void main() {
            vec3 lightColor = vec3(1.0);
            vec3 norm = normalize(Normal);
            vec3 lightDir = normalize(u_LightPos - FragPos);

            // Ambient lighting
            float ambientStrength = 0.3;
            vec3 ambient = ambientStrength * lightColor;

            // Diffuse lighting
            float diff = max(dot(norm, lightDir), 0.0);
            vec3 diffuse = diff * lightColor;

            vec3 finalColor = (ambient + diffuse) * vec3(u_Color);
            FragColor = vec4(finalColor, u_Color.a);
}
    )";

    void Init() {
        // Vertex Shader
        GLuint vertexShader = glCreateShader(GL_VERTEX_SHADER);
        glShaderSource(vertexShader, 1, &vertexShaderSource, nullptr);
        glCompileShader(vertexShader);

        // Fragment Shader
        GLuint fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
        glShaderSource(fragmentShader, 1, &fragmentShaderSource, nullptr);
        glCompileShader(fragmentShader);

        // Shader Program
        shaderProgram = glCreateProgram();
        glAttachShader(shaderProgram, vertexShader);
        glAttachShader(shaderProgram, fragmentShader);
        glLinkProgram(shaderProgram);

        GLint lightPosLoc = glGetUniformLocation(shaderProgram, "u_LightPos");
        glUseProgram(shaderProgram);
        glUniform3f(lightPosLoc, 3.0f, 5.0f, 3.0f); // or wherever you want your light

        glEnable(GL_DEPTH_TEST);


        glDeleteShader(vertexShader);
        glDeleteShader(fragmentShader);

        
		CameraManager::init(Application::res.X, Application::res.Y); 
        

      
        colorLocation = glGetUniformLocation(shaderProgram, "u_Color");
		if (colorLocation == -1) {
			std::cerr << "Could not find uniform location for u_Color" << std::endl;
		}

        // Triangle data
            std::vector<Math::Vertex> cubeVertices = {
            // Front face (z+)
            { -0.5f, -0.5f,  0.5f,  0.0f,  0.0f,  1.0f },
            {  0.5f, -0.5f,  0.5f,  0.0f,  0.0f,  1.0f },
            {  0.5f,  0.5f,  0.5f,  0.0f,  0.0f,  1.0f },
            { -0.5f,  0.5f,  0.5f,  0.0f,  0.0f,  1.0f },

            // Back face (z-)
            {  0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f },
            { -0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f },
            { -0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f },
            {  0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f },

            // Left face (x-)
            { -0.5f, -0.5f, -0.5f, -1.0f,  0.0f,  0.0f },
            { -0.5f, -0.5f,  0.5f, -1.0f,  0.0f,  0.0f },
            { -0.5f,  0.5f,  0.5f, -1.0f,  0.0f,  0.0f },
            { -0.5f,  0.5f, -0.5f, -1.0f,  0.0f,  0.0f },

            // Right face (x+)
            {  0.5f, -0.5f,  0.5f,  1.0f,  0.0f,  0.0f },
            {  0.5f, -0.5f, -0.5f,  1.0f,  0.0f,  0.0f },
            {  0.5f,  0.5f, -0.5f,  1.0f,  0.0f,  0.0f },
            {  0.5f,  0.5f,  0.5f,  1.0f,  0.0f,  0.0f },

            // Top face (y+)
            { -0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f },
            {  0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f },
            {  0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f },
            { -0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f },

            // Bottom face (y-)
            { -0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f },
            {  0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f },
            {  0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f },
            { -0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f },
        };



        unsigned int indices[] = {
        0, 1, 3,   // First triangle
        1, 2, 3    // Second triangle
        };



        glm::mat4 view = CameraManager::camera_Main.GetViewMatrix();
        glm::mat4 proj = CameraManager::camera_Main.GetProjectionMatrix();

        GLuint viewLoc = glGetUniformLocation(shaderProgram, "u_View");
        GLuint projLoc = glGetUniformLocation(shaderProgram, "u_Projection");

        glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(view));
        glUniformMatrix4fv(projLoc, 1, GL_FALSE, glm::value_ptr(proj));


        glGenVertexArrays(1, &VAO);
        glGenBuffers(1, &VBO);
        glGenBuffers(1, &EBO);



        glBindVertexArray(VAO);

        glBindBuffer(GL_ARRAY_BUFFER, VBO);
        glBufferData(GL_ARRAY_BUFFER, cubeVertices.size() * sizeof(Math::Vertex), cubeVertices.data(), GL_STATIC_DRAW);

        // Position attribute (layout location = 0)
        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Math::Vertex), (void*)0);
        glEnableVertexAttribArray(0);

        // Normal attribute (layout location = 1)
        glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Math::Vertex), (void*)(3 * sizeof(float)));
        glEnableVertexAttribArray(1);

        glBindBuffer(GL_ARRAY_BUFFER, 0);
        glBindVertexArray(0);
    }



    void Render() {
        glUseProgram(shaderProgram);
        
        // Apply camera matrices FIRST - ensures proper transformation of all primitives
        glm::mat4 view = CameraManager::camera_Main.GetViewMatrix();
        glm::mat4 proj = CameraManager::camera_Main.GetProjectionMatrix();

        GLuint viewLoc = glGetUniformLocation(shaderProgram, "u_View");
        GLuint projLoc = glGetUniformLocation(shaderProgram, "u_Projection");

        glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(view));
        glUniformMatrix4fv(projLoc, 1, GL_FALSE, glm::value_ptr(proj));
        
        glUniform4f(colorLocation, currentColor[0], currentColor[1], currentColor[2], currentColor[3]);
        glBindVertexArray(VAO);

        glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);


        for (size_t i = 0; i + 2 < triangleQueue.size(); i += 3) {
            // Calculate face normal from the three vertices
            glm::vec3 v0(triangleQueue[i].x, triangleQueue[i].y, triangleQueue[i].z);
            glm::vec3 v1(triangleQueue[i + 1].x, triangleQueue[i + 1].y, triangleQueue[i + 1].z);
            glm::vec3 v2(triangleQueue[i + 2].x, triangleQueue[i + 2].y, triangleQueue[i + 2].z);

            glm::vec3 edge1 = v1 - v0;
            glm::vec3 edge2 = v2 - v0;
            glm::vec3 normal = glm::normalize(glm::cross(edge1, edge2));

            // Include position + normal for each vertex
            float triangleVertices[] = {
                triangleQueue[i].x, triangleQueue[i].y, triangleQueue[i].z, normal.x, normal.y, normal.z,
                triangleQueue[i + 1].x, triangleQueue[i + 1].y, triangleQueue[i + 1].z, normal.x, normal.y, normal.z,
                triangleQueue[i + 2].x, triangleQueue[i + 2].y, triangleQueue[i + 2].z, normal.x, normal.y, normal.z
            };

            glUniform4f(colorLocation,
                triangleQueue[i].r,
                triangleQueue[i].g,
                triangleQueue[i].b,
                triangleQueue[i].a
            );

            glBindBuffer(GL_ARRAY_BUFFER, VBO);
            glBufferData(GL_ARRAY_BUFFER, sizeof(triangleVertices), triangleVertices, GL_DYNAMIC_DRAW);

            glm::mat4 model = glm::mat4(1.0f);
            GLuint modelLoc = glGetUniformLocation(shaderProgram, "u_Model");
            glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));

            glDrawArrays(GL_TRIANGLES, 0, 3);
        }

  triangleQueue.clear();

        // Disable depth writing for lines to prevent z-fighting with solid objects
        glDepthMask(GL_FALSE);
        
        for (const auto& line : lineQueue) {
            glUniform4f(colorLocation, line.r, line.g, line.b, line.a);

            // Include normals (zero vectors) to match vertex shader expectations
            float lineVertices[] = {
                line.x1, line.y1, line.z1, 0.0f, 1.0f, 0.0f,  // position + normal
                line.x2, line.y2, line.z2, 0.0f, 1.0f, 0.0f   // position + normal
            };

            glBindBuffer(GL_ARRAY_BUFFER, VBO);
            glBufferData(GL_ARRAY_BUFFER, sizeof(lineVertices), lineVertices, GL_DYNAMIC_DRAW);

            glm::mat4 model = glm::mat4(1.0f); // identity matrix for grid lines
            GLuint modelLoc = glGetUniformLocation(shaderProgram, "u_Model");
            glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));

            glDrawArrays(GL_LINES, 0, 2);
        }
        
        // Re-enable depth writing for subsequent rendering
        glDepthMask(GL_TRUE);

        lineQueue.clear();
        glBindVertexArray(0);
    }

    void Shutdown() {
        glDeleteVertexArrays(1, &VAO);
        glDeleteBuffers(1, &VBO);
        glDeleteBuffers(1, &EBO);
        glDeleteProgram(shaderProgram);
		Graphics::ShutdownGrid();
    }

    void DrawTriangle(Math::Vector3 v1, Math::Vector3 v2, Math::Vector3 v3, Color::MColor color) 
    {
        triangleQueue.push_back({ v1.x, v1.y, v1.z, color.r, color.g, color.b, color.a });
        triangleQueue.push_back({ v2.x, v2.y, v2.z, color.r, color.g, color.b, color.a });
        triangleQueue.push_back({ v3.x, v3.y, v3.z, color.r, color.g, color.b, color.a });
    }

    void Renderer::DrawLine(Math::Vector3 start,Math::Vector3 end, Color::MColor color)
    {
        lineQueue.push_back({ start.x,start.y,start.z, end.x,end.y,end.z, color.r, color.g, color.b, color.a });
    }


}
