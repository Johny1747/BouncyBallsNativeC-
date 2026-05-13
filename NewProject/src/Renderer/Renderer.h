#pragma once
#include "../Math/Math.h"
#include "../Renderer/Color.h"

namespace Renderer {



    void Init();     // Set up shaders, buffers, etc.
    void Render();   // Draw queued primitives
    void Shutdown(); // Cleanup

    void SetColor(float r, float g, float b, float a);
    void DrawTriangle(Math::Vector3 v1, Math::Vector3 v2, Math::Vector3 v3, Color::MColor color);
    void DrawLine(Math::Vector3 start,Math::Vector3 end,Color::MColor color);
}
