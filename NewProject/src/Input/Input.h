#pragma once
#include <SDL.h>

namespace Input {
    void Init();
    void HandleEvent(const SDL_Event& event);
    bool IsKeyPressed(SDL_Scancode key);
}
