#pragma once

#include <memory>
#include "Components.h"

class Entity {
public:
    std::unique_ptr<TransformComponent> transform;
    std::unique_ptr<RenderComponent> render;
    std::unique_ptr<VelocityComponent> velocity;
    std::unique_ptr<ColliderComponent> collider;
    std::unique_ptr<TagComponent> tag;

    Entity() : isAlive(true) {}

    void Update(float deltaTime) {
        if (!isAlive) return;

        if (transform && velocity) {
            transform->x += velocity->vx * deltaTime;
            transform->y += velocity->vy * deltaTime;
        }
    }

    void WrapAround(int screenWidth, int screenHeight) {
        if (!transform) return;

        if (transform->x > screenWidth) {
            transform->x = -transform->width;
        } else if (transform->x + transform->width < 0) {
            transform->x = screenWidth;
        }

        if (transform->y > screenHeight) {
            transform->y = -transform->height;
        } else if (transform->y + transform->height < 0) {
            transform->y = screenHeight;
        }
    }

    void Destroy() { isAlive = false; }
    bool IsAlive() const { return isAlive; }

private:
    bool isAlive;
};