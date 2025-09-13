#ifndef BUTTON_H
#define BUTTON_H

#include <glad/gl.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>  // 改回使用SDL_ttf
#include <functional>
#include <string>
#include "shader.h"
// 移除 #include "text_renderer.h"

class Button {
public:
    Button(float x, float y, float width, float height, const std::string& text, TTF_Font* font);  // 改为使用TTF_Font*
    ~Button();

    void render(Shader& shader, const glm::mat4& projection);
    bool isHovered(float mouseX, float mouseY);
    void setOnClick(std::function<void()> callback);
    void handleEvent(SDL_Event& event, float mouseX, float mouseY);

private:
    float x, y, width, height;
    std::string text;
    TTF_Font* font;  // 改为TTF_Font*
    unsigned int VAO, VBO, EBO;
    unsigned int textVAO, textVBO, textEBO;
    unsigned int textTexture;
    int textWidth, textHeight;
    glm::vec4 normalColor;
    glm::vec4 hoverColor;
    bool hovered;
    std::function<void()> onClick;

    void setupMesh();
    void createTextTexture();
    // 移除 void setupTextMesh();
    void setupTextMeshInternal(); // 新增私有方法
};

#endif // BUTTON_H
