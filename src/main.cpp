#include "Engine.h"
#include <iostream>

int main(int argc, char* argv[]) {
    std::cout << "╔════════════════════════════════════════╗" << std::endl;
    std::cout << "║        🎮 Lite2D Game Engine 🎮       ║" << std::endl;
    std::cout << "║     Simple C++ 2D Rendering Engine     ║" << std::endl;
    std::cout << "╚════════════════════════════════════════╝" << std::endl;
    std::cout << std::endl;

    Engine engine("Lite2D - Simple 2D Game Engine", 800, 600);

    engine.SetBackgroundColor(20, 20, 40); 
    engine.SetFPS(60); 

    std::cout << "Controls:" << std::endl;
    std::cout << "  • Close window or press ESC to exit" << std::endl;
    std::cout << std::endl;

    engine.Run();

    return 0;
}