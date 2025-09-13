#include <iostream>
#include <SDL3/SDL.h>
#include <glad/gl.h>
#include <glm/glm.hpp>
#include "renderer.h"

int main(int argc, char* argv[]) {
    const int WINDOW_WIDTH = 800;
    const int WINDOW_HEIGHT = 600;
    
    Renderer renderer(WINDOW_WIDTH, WINDOW_HEIGHT);
    
    if (!renderer.initialize()) {
        std::cerr << "Failed to initialize renderer!" << std::endl;
        return -1;
    }
    
    // 添加按钮
    renderer.addButton(300, 200, 200, 50, "Button 1", []() {
        std::cout << "Button 1 clicked!" << std::endl;
    });
    
    renderer.addButton(300, 300, 200, 50, "Button 2", []() {
        std::cout << "Button 2 clicked!" << std::endl;
    });
    
    renderer.addButton(300, 400, 200, 50, "Exit", []() {
        std::cout << "Exit button clicked!" << std::endl;
        exit(0);
    });

    // 添加信息标签
    renderer.addLabel(300, 100, "welcome SDL OpenGL dialog!", glm::vec4(1.0f, 1.0f, 0.0f, 1.0f)); // 黄色文本
    renderer.addLabel(300, 150, "click button to exit.", glm::vec4(0.0f, 1.0f, 1.0f, 1.0f)); // 青色文本

    
    SDL_Event event;
    while (!renderer.shouldQuit()) {
        while (SDL_PollEvent(&event)) {
            renderer.handleEvent(event);
        }
        
        renderer.render();
        
        SDL_Delay(16); // 约60fps
    }
    
    return 0;
}
