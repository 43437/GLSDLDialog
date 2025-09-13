#ifndef RENDERER_H
#define RENDERER_H

#include <glad/gl.h>
#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>  // 添加SDL_ttf头文件
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <vector>
#include <memory>
#include "button.h"
#include "shader.h"
// 移除 #include "text_renderer.h"
// 在现有的include后添加
#include "label.h"

class Renderer {
public:
    Renderer(int width, int height);
    ~Renderer();
    
    bool initialize();
    void render();
    void handleEvent(SDL_Event& event);
    bool shouldQuit() const;
    
    void addButton(float x, float y, float width, float height, const std::string& text, std::function<void()> callback);
    
    // 添加创建标签的方法
    void addLabel(float x, float y, const std::string& text, const glm::vec4& color = glm::vec4(1.0f));
    
private:
    int width, height;
    SDL_Window* window;
    SDL_GLContext glContext;
    bool quit;
    
    std::unique_ptr<Shader> shader;
    TTF_Font* font;  // 使用TTF_Font*替代TextRenderer
    std::vector<std::unique_ptr<Button>> buttons;
    
    glm::mat4 projection;
    float mouseX, mouseY;
    
    // 添加标签容器
    std::vector<std::unique_ptr<Label>> labels;
};

#endif // RENDERER_H
