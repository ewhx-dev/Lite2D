#pragma once

#include <SDL2/SDL.h>

struct TransformComponent {
    float x;
    float y;
    int width;
    int height;
    float rotation; 

    TransformComponent(float px = 0.0f, float py = 0.0f, int w = 0, int h = 0, float rot = 0.0f)
        : x(px), y(py), width(w), height(h), rotation(rot) {}
};

struct RenderComponent {
    Uint8 r; // Red (0-255)
    Uint8 g; // Green (0-255)
    Uint8 b; // Blue (0-255)
    Uint8 a; // Alpha/Transparency (0=invisible, 255=opaque)
    bool visible; // Show or hide the object

    RenderComponent(Uint8 pr = 255, Uint8 pg = 255, Uint8 pb = 255, Uint8 pa = 255, bool vis = true)
        : r(pr), g(pg), b(pb), a(pa), visible(vis) {}
};

struct VelocityComponent {
    float vx; // Speed in X direction (pixels per second)
    float vy; // Speed in Y direction (pixels per second)

    VelocityComponent(float velocityX = 0.0f, float velocityY = 0.0f)
        : vx(velocityX), vy(velocityY) {}

    void Reverse() {
        vx = -vx;
        vy = -vy;
    }
};

struct ColliderComponent {
    bool isActive;
    bool isTrigger; 

    explicit ColliderComponent(bool active = true, bool trigger = false)
        : isActive(active), isTrigger(trigger) {}

    bool CollidesWith(const TransformComponent& a, const TransformComponent& b) const {
        if (!isActive) return false;
        
        return (a.x < b.x + b.width &&
                a.x + a.width > b.x &&
                a.y < b.y + b.height &&
                a.y + a.height > b.y);
    }
};

struct TagComponent {
    const char* name;

    explicit TagComponent(const char* objectName = "Unknown")
        : name(objectName) {}
};