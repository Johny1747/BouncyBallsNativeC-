#include "Draw.h"
#include "vector"
#include <cmath>


namespace Draw {


    void DrawGrid(float spacing, float count)
    {
        Color::MColor gridColor{ 0.3f, 0.3f, 0.3f, 1.0f };
        Color::MColor axisColor{ 0.8f, 0.8f, 0.2f, 1.0f }; // Brighter yellow for center axes

        // Calculate total grid length and half-length for centering
        float totalLength = count * spacing;
        float halfLength = totalLength / 2.0f;

        // Use integer loop counter for precise iteration
        int lineCount = static_cast<int>(count);
        
        for (int i = 0; i <= lineCount; ++i)
        {
            // Calculate offset centered at origin (0, 0, 0)
            float offset = (static_cast<float>(i) * spacing) - halfLength;

            // Determine if this is a center axis line (within 10% of spacing from center)
            bool isCenter = std::abs(offset) < (spacing * 0.1f);

            // X-axis parallel lines (running along X, positioned at Z offset)
            Math::Vector3 startPointX{ -halfLength, 0.0f, offset };
            Math::Vector3 endPointX{ halfLength, 0.0f, offset };
            Renderer::DrawLine(startPointX, endPointX, isCenter ? axisColor : gridColor);

            // Z-axis parallel lines (running along Z, positioned at X offset)
            Math::Vector3 startPointZ{ offset, 0.0f, -halfLength };
            Math::Vector3 endPointZ{ offset, 0.0f, halfLength };
            Renderer::DrawLine(startPointZ, endPointZ, isCenter ? axisColor : gridColor);
        }
    }
    void DrawLineCube(Math::Vector3 center, float width, float depth)
    {
		float halfWidth = width / 2.0f;
		float halfDepth = depth / 2.0f;
		Math::Vector3 corners[8] = {
			{ center.x - halfWidth, center.y - halfWidth, center.z - halfDepth },
			{ center.x + halfWidth, center.y - halfWidth, center.z - halfDepth },
			{ center.x + halfWidth, center.y + halfWidth, center.z - halfDepth },
			{ center.x - halfWidth, center.y + halfWidth, center.z - halfDepth },
			{ center.x - halfWidth, center.y - halfWidth, center.z + halfDepth },
			{ center.x + halfWidth, center.y - halfWidth, center.z + halfDepth },
			{ center.x + halfWidth, center.y + halfWidth, center.z + halfDepth },
			{ center.x - halfWidth, center.y + halfWidth, center.z + halfDepth }
		};
		Color::MColor color{ 1.0f, 1.0f, 1.0f, 1.0f }; // White
		// Draw edges between corners
		for (int i = 0; i < 4; ++i) {
			Renderer::DrawLine(corners[i], corners[(i + 1) % 4], color); // Bottom face
			Renderer::DrawLine(corners[i + 4], corners[(i + 1) % 4 + 4], color); // Top face
			Renderer::DrawLine(corners[i], corners[i + 4], color); // Vertical edges
		}
    }
    void DrawSolidCube(Math::Vector3 center, float width, float depth, float height, Color::MColor color) {
        float halfWidth = width / 2.0f;
        float halfDepth = depth / 2.0f;
        float halfHeight = height / 2.0f;

        Math::Vector3 corners[8] = {
            { center.x - halfWidth, center.y - halfHeight, center.z - halfDepth }, // 0
            { center.x + halfWidth, center.y - halfHeight, center.z - halfDepth }, // 1
            { center.x + halfWidth, center.y + halfHeight, center.z - halfDepth }, // 2
            { center.x - halfWidth, center.y + halfHeight, center.z - halfDepth }, // 3
            { center.x - halfWidth, center.y - halfHeight, center.z + halfDepth }, // 4
            { center.x + halfWidth, center.y - halfHeight, center.z + halfDepth }, // 5
            { center.x + halfWidth, center.y + halfHeight, center.z + halfDepth }, // 6
            { center.x - halfWidth, center.y + halfHeight, center.z + halfDepth }  // 7
        };

        auto tri = Renderer::DrawTriangle; 

        // Front face (z-)
        tri(corners[0], corners[1], corners[2], color);
        tri(corners[0], corners[2], corners[3], color);

        // Back face (z+)
        tri(corners[5], corners[4], corners[7], color);
        tri(corners[5], corners[7], corners[6], color);

        // Left face (x-)
        tri(corners[4], corners[0], corners[3], color);
        tri(corners[4], corners[3], corners[7], color);

        // Right face (x+)
        tri(corners[1], corners[5], corners[6], color);
        tri(corners[1], corners[6], corners[2], color);

        // Top face (y+)
        tri(corners[3], corners[2], corners[6], color);
        tri(corners[3], corners[6], corners[7], color);

        // Bottom face (y-)
        tri(corners[4], corners[5], corners[1], color);
        tri(corners[4], corners[1], corners[0], color);

        


    }

    void DrawPlane(Math::Vector3 center, float sizeX, float sizeY, Color::MColor color)
    {
        float halfX = sizeX / 2.0f;
        float halfY = sizeY / 2.0f;

        // Define 4 corners of the plane on XZ plane (horizontal)
        Math::Vector3 corners[4] = {
            { center.x - halfX, center.y, center.z - halfY },
            { center.x + halfX, center.y, center.z - halfY },
            { center.x + halfX, center.y, center.z + halfY },
            { center.x - halfX, center.y, center.z + halfY }
        };

        // Draw two triangles to form the plane
        Renderer::DrawTriangle(corners[0], corners[1], corners[2], color);
        Renderer::DrawTriangle(corners[0], corners[2], corners[3], color);
    }

    void DrawCylinder(Math::Vector3 center, float radius, float height, int sideCount, Color::MColor color)
    {
        if (sideCount < 3) sideCount = 3; // Minimum 3 sides for a cylinder

        float halfHeight = height / 2.0f;
        float angleStep = 2.0f * 3.14159265359f / static_cast<float>(sideCount);

        // Generate vertices for top and bottom circles
        std::vector<Math::Vector3> topCircle;
        std::vector<Math::Vector3> bottomCircle;

        for (int i = 0; i < sideCount; ++i)
        {
            float angle = static_cast<float>(i) * angleStep;
            float x = center.x + radius * std::cos(angle);
            float z = center.z + radius * std::sin(angle);

            topCircle.push_back({ x, center.y + halfHeight, z });
            bottomCircle.push_back({ x, center.y - halfHeight, z });
        }

        // Draw side faces
        for (int i = 0; i < sideCount; ++i)
        {
            int nextI = (i + 1) % sideCount;

            // Two triangles per side face
            Renderer::DrawTriangle(bottomCircle[i], topCircle[i], topCircle[nextI], color);
            Renderer::DrawTriangle(bottomCircle[i], topCircle[nextI], bottomCircle[nextI], color);
        }

        // Draw top cap
        Math::Vector3 topCenter = { center.x, center.y + halfHeight, center.z };
        for (int i = 0; i < sideCount; ++i)
        {
            int nextI = (i + 1) % sideCount;
            Renderer::DrawTriangle(topCenter, topCircle[i], topCircle[nextI], color);
        }

        // Draw bottom cap
        Math::Vector3 bottomCenter = { center.x, center.y - halfHeight, center.z };
        for (int i = 0; i < sideCount; ++i)
        {
            int nextI = (i + 1) % sideCount;
            Renderer::DrawTriangle(bottomCenter, bottomCircle[nextI], bottomCircle[i], color);
        }
    }

    void DrawSphere(Math::Vector3 center, float radius, Color::MColor color)
    {
        const int latitudeSegments = 16;  // Horizontal segments
        const int longitudeSegments = 16; // Vertical segments
        const float pi = 3.14159265359f;

        std::vector<Math::Vector3> vertices;

        // Generate vertices
        for (int lat = 0; lat <= latitudeSegments; ++lat)
        {
            float theta = static_cast<float>(lat) * pi / static_cast<float>(latitudeSegments);
            float sinTheta = std::sin(theta);
            float cosTheta = std::cos(theta);

            for (int lon = 0; lon <= longitudeSegments; ++lon)
            {
                float phi = static_cast<float>(lon) * 2.0f * pi / static_cast<float>(longitudeSegments);
                float sinPhi = std::sin(phi);
                float cosPhi = std::cos(phi);

                float x = center.x + radius * sinTheta * cosPhi;
                float y = center.y + radius * cosTheta;
                float z = center.z + radius * sinTheta * sinPhi;

                vertices.push_back({ x, y, z });
            }
        }

        // Generate triangles
        for (int lat = 0; lat < latitudeSegments; ++lat)
        {
            for (int lon = 0; lon < longitudeSegments; ++lon)
            {
                int first = lat * (longitudeSegments + 1) + lon;
                int second = first + longitudeSegments + 1;

                // First triangle
                Renderer::DrawTriangle(vertices[first], vertices[second], vertices[first + 1], color);

                // Second triangle
                Renderer::DrawTriangle(vertices[second], vertices[second + 1], vertices[first + 1], color);
            }
        }
    }

}