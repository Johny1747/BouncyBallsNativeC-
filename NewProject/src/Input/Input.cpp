#include "Input.h"
#include <unordered_map>

namespace Input {
    std::unordered_map<SDL_Scancode, bool> keyState;

    void Init() {
        keyState.clear();
    }

    void HandleEvent(const SDL_Event& event) {
        if (event.type == SDL_KEYDOWN) {
            keyState[event.key.keysym.scancode] = true;
        }
        else if (event.type == SDL_KEYUP) {
            keyState[event.key.keysym.scancode] = false;
        }
    }

    bool IsKeyPressed(SDL_Scancode key) {
        return keyState[key];
    }
}
