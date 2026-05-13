#include "Application.h"
#include "../Game/GameManager.h"
#include "../Input/Input.h"
#include "../Renderer/Renderer.h"
#include <iostream>

Application::Application() {}
Application::Resolution Application::res = { 640, 640 };
Application::~Application() {
    Shutdown();
}

bool Application::Init() {
    
    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        std::cerr << "SDL_Init Error: " << SDL_GetError() << std::endl;
        return false;
    }

    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);

    window = SDL_CreateWindow("Controls: WASD/EQ=Move | Arrows=Rotate | B=Respawn Balls",
        SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
        res.X, res.Y, SDL_WINDOW_OPENGL);
    if (!window) {
        std::cerr << "SDL_CreateWindow Error: " << SDL_GetError() << std::endl;
        return false;
    }

    glContext = SDL_GL_CreateContext(window);
    if (!glContext) {
        std::cerr << "OpenGL context creation failed: " << SDL_GetError() << std::endl;
        return false;
    }

    glewExperimental = GL_TRUE;
    if (glewInit() != GLEW_OK) {
        std::cerr << "GLEW init failed!" << std::endl;
        return false;
    }

    glViewport(0, 0, res.X, res.Y);
    glClearColor(0.2f, 0.5f, 0.7f, 1.0f);


	// Initialize our subsystems
    Input::Init();
    Renderer::Init();
    GameManager::Init();
	
 


    return true;
}

void Application::Run() {
    while (running) {
        ProcessEvents();
        Update();
        Render();
    }
}

void Application::ProcessEvents() {
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        if (event.type == SDL_QUIT)
            running = false;

        Input::HandleEvent(event);
    }
}

void Application::Render() {
    glClear(GL_COLOR_BUFFER_BIT);
    GameManager::Render();
	Renderer::Render();
    SDL_GL_SwapWindow(window);
}

void Application::Update() {
    GameManager::Update();
}

void Application::Shutdown() {
    if (glContext) SDL_GL_DeleteContext(glContext);
	GameManager::Shutdown();
	Renderer::Shutdown();
    if (window) SDL_DestroyWindow(window);
    SDL_Quit();
}
