#pragma once
#include <SDL.h>
#include <GL/glew.h>


class Application {

  



public:

    struct Resolution
    {
        int X=640;
        int Y=640;
    };
    static Resolution res;

    Application();
    ~Application();
    bool Init();
    void Run();
    
    void Shutdown();



private:
    SDL_Window* window = nullptr;
    SDL_GLContext glContext = nullptr;
    bool running = true;

    void ProcessEvents();
    void Update();
    void Render();
};
