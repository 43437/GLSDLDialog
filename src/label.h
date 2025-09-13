#ifndef LABEL_H
#define LABEL_H

#include <glad/gl.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <string>
#include "shader.h"

class Label {
public:
    Label(float x, float y, const std::string& text, TTF_Font* font, const glm::vec4& color = glm::vec4(1.0f));
    ~Label();

    void render(Shader& shader, const glm::mat4& projection);
    void setText(const std::string& text);
    void setColor(const glm::vec4& color);
    void setPosition(float x, float y);

    // 在Label类的public部分添加
    bool saveTextureAsImage(const std::string& filepath);

private:
    float x, y;
    std::string text;
    TTF_Font* font;
    glm::vec4 textColor;
    unsigned int VAO, VBO, EBO;
    unsigned int textTexture;
    int textWidth, textHeight;

    void createTextTexture();
    void setupMesh();
};

#endif // LABEL_H