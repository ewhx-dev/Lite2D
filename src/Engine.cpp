#include "Engine.h"
#include <iostream>
#include <chrono>
#include <algorithm>

using namespace std::chrono;

Engine::Engine(const char* title, int width, int height) 
    : isRunning(false), window(nullptr), renderer(nullptr),
      screenWidth(width), screenHeight(height), targetFPS(60),
      bgR(0), bgG(0), bgB(0) {

    if (SDL_Init(SDL_INIT_EVERYTHING) != 0) {
        std::cerr << "❌ SDL initialization error: " << SDL_GetError() << std::endl;
        return;
    }

    window = SDL_CreateWindow(
        title, 
        SDL_WINDOWPOS_CENTERED, 
        SDL_WINDOWPOS_CENTERED, 
        width, 
        height, 
        SDL_WINDOW_SHOWN
    );
    
    if (!window) {
        std::cerr << "❌ Window creation error: " << SDL_GetError() << std::endl;
        SDL_Quit();
        return;
    }

    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    
    if (!renderer) {
        std::cerr << "❌ Renderer creation error: " << SDL_GetError() << std::endl;
        SDL_DestroyWindow(window);
        SDL_Quit();
        return;
    }

    isRunning = true;
    std::cout << "✅ Engine initialized successfully!" << std::endl;
    CreateEntities();
}

Engine::~Engine() {
    Clean();
}

void Engine::SetBackgroundColor(Uint8 r, Uint8 g, Uint8 b) {
    bgR = r;
    bgG = g;
    bgB = b;
}

void Engine::SetFPS(int fps) {
    targetFPS = (fps > 0) ? fps : 60;
}

void Engine::CreateEntities() {

    auto player = std::make_unique<Entity>();
    player->transform = std::make_unique<TransformComponent>(50.0f, 150.0f, 50, 50);
    player->render = std::make_unique<RenderComponent>(0, 100, 255); // Blue
    player->velocity = std::make_unique<VelocityComponent>(200.0f, 0.0f); // Moves right
    player->collider = std::make_unique<ColliderComponent>(true, false);
    player->tag = std::make_unique<TagComponent>("Player");
    entities.push_back(std::move(player));

    auto enemy = std::make_unique<Entity>();
    enemy->transform = std::make_unique<TransformComponent>(300.0f, 250.0f, 30, 30);
    enemy->render = std::make_unique<RenderComponent>(255, 0, 0); // Red
    enemy->velocity = std::make_unique<VelocityComponent>(-150.0f, 100.0f); // Moves with velocity
    enemy->collider = std::make_unique<ColliderComponent>(true, false);
    enemy->tag = std::make_unique<TagComponent>("Enemy");
    entities.push_back(std::move(enemy));

    auto obstacle = std::make_unique<Entity>();
    obstacle->transform = std::make_unique<TransformComponent>(400.0f, 300.0f, 60, 60);
    obstacle->render = std::make_unique<RenderComponent>(0, 255, 0); // Green
    obstacle->collider = std::make_unique<ColliderComponent>(true, false);
    obstacle->tag = std::make_unique<TagComponent>("Obstacle");
    entities.push_back(std::move(obstacle));

    std::cout << "🎮 Created " << entities.size() << " entities" << std::endl;
}

void Engine::HandleEvents() {
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        switch (event.type) {
            case SDL_QUIT:
                isRunning = false;
                std::cout << "👋 Window closed by user" << std::endl;
                break;
            case SDL_KEYDOWN:
                if (event.key.keysym.sym == SDLK_ESCAPE) {
                    isRunning = false;
                    std::cout << "👋 ESC pressed - closing application" << std::endl;
                }
                break;
        }
    }
}

void Engine::CheckCollisions() {
    if (entities.size() < 2) return;

    for (size_t i = 0; i < entities.size(); i++) {
        for (size_t j = i + 1; j < entities.size(); j++) {
            const auto& e1 = entities[i];
            const auto& e2 = entities[j];

            if (!e1->collider || !e2->collider) continue;
            if (!e1->transform || !e2->transform) continue;

            if (e1->collider->CollidesWith(*e1->transform, *e2->transform)) {

                if (e1->velocity && e2->velocity) {
                    e1->velocity->Reverse();
                    e2->velocity->Reverse();
                }
            }
        }
    }
}

void Engine::RemoveDeadEntities() {
    entities.erase(
        std::remove_if(entities.begin(), entities.end(),
            [](const std::unique_ptr<Entity>& e) { return !e->IsAlive(); }),
        entities.end()
    );
}

void Engine::Update() {
    static auto lastTime = high_resolution_clock::now();
    auto currentTime = high_resolution_clock::now();
    float deltaTime = duration<float>(currentTime - lastTime).count();
    lastTime = currentTime;

    if (deltaTime > 0.05f) deltaTime = 0.05f;

    for (auto& entity : entities) {
        entity->Update(deltaTime);
        entity->WrapAround(screenWidth, screenHeight);
    }

    CheckCollisions();
    RemoveDeadEntities();
}

void Engine::Render() {

    SDL_SetRenderDrawColor(renderer, bgR, bgG, bgB, 255);
    SDL_RenderClear(renderer);

    for (const auto& entity : entities) {
        if (!entity->transform || !entity->render) continue;
        if (!entity->render->visible) continue;

        SDL_SetRenderDrawColor(
            renderer,
            entity->render->r,
            entity->render->g,
            entity->render->b,
            entity->render->a
        );

        SDL_Rect rect = {
            static_cast<int>(entity->transform->x),
            static_cast<int>(entity->transform->y),
            entity->transform->width,
            entity->transform->height
        };

        SDL_RenderFillRect(renderer, &rect);

        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
        SDL_RenderDrawRect(renderer, &rect);
    }

    SDL_RenderPresent(renderer);
}

void Engine::Run() {
    std::cout << "🚀 Starting game loop at " << targetFPS << " FPS..." << std::endl;
    
    while (isRunning) {
        HandleEvents();
        Update();
        Render();

        SDL_Delay(1000 / targetFPS);
    }
}

void Engine::Clean() {
    entities.clear();
    
    if (renderer) {
        SDL_DestroyRenderer(renderer);
    }
    if (window) {
        SDL_DestroyWindow(window);
    }
    SDL_Quit();
    
    std::cout << "🧹 Engine cleaned up. Goodbye!" << std::endl;
}