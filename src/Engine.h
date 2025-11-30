#pragma once

#include <SDL2/SDL.h>
#include <vector>
#include <memory>
#include "Entity.h"

class Engine {
public:
    Engine(const char* title, int width, int height);
    ~Engine();

    void Run();

    void SetBackgroundColor(Uint8 r, Uint8 g, Uint8 b);
    void SetFPS(int targetFPS);
    int GetScreenWidth() const { return screenWidth; }
    int GetScreenHeight() const { return screenHeight; }

private:
    void HandleEvents(); // Handles input and window events
    void Update();       // Updates game logic, physics, and movement
    void Render();       // Clears the screen and draws all entities
    void Clean();        // Cleans up resources

    void CreateEntities(); 
    void CheckCollisions();
    void RemoveDeadEntities();

    bool isRunning;
    SDL_Window* window;
    SDL_Renderer* renderer;

    int screenWidth;
    int screenHeight;
    int targetFPS;
    Uint8 bgR, bgG, bgB;

    std::vector<std::unique_ptr<Entity>> entities;
};