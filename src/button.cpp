#include "button.h"
#include <iostream>
// Remove these lines:
// #include <ft2build.h>
// #include FT_FREETYPE_H

// 修复文本重叠问题

//看起来您的按钮文本渲染时出现了重叠问题。这可能是因为在渲染文本时，我们使用了相同的VAO和EBO，但是顶点数据被更新了。让我们修改渲染方法，为文本创建单独的VAO和VBO，这样就不会与按钮背景的渲染相互干扰。

// Make sure the constructor matches the declaration in button.h
Button::Button(float x, float y, float width, float height, const std::string& text, TTF_Font* font)
    : x(x), y(y), width(width), height(height), text(text), font(font), 
      normalColor(0.5f, 0.5f, 0.5f, 1.0f), hoverColor(0.7f, 0.7f, 0.7f, 1.0f),
      hovered(false), onClick(nullptr) {
    
    setupMesh();

    createTextTexture();
    // 移除 setupTextMesh() 调用
}

void Button::setupMesh() {
    // 修正：调整纹理坐标以确保文本正确显示
    float vertices[] = {
        // 位置              // 纹理坐标
        x,          y,          0.0f, // 左下
        x + width,  y,          0.0f, // 右下
        x + width,  y + height, 0.0f, // 右上
        x,          y + height, 0.0f, // 左上
    };
    
    unsigned int indices[] = {
        0, 1, 2,
        2, 3, 0
    };

    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO);

    glBindVertexArray(VAO);
    
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

    // position attribute
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    glBindVertexArray(0);
}

void Button::createTextTexture() {
    SDL_Color color = {255, 255, 255, 255}; // White text
    
    // Use SDL_ttf to render text
    SDL_Surface* surface = TTF_RenderText_Blended(font, text.c_str(), text.length(), color);
    if (!surface) {
        std::cerr << "Failed to render text: " << SDL_GetError() << std::endl;
        return;
    }

    // Output debug information
    std::cout << "Text surface created: " << surface->w << "x" << surface->h 
              << ", format: " << SDL_GetPixelFormatName(surface->format) << std::endl;

    // Create texture
    glGenTextures(1, &textTexture);
    glBindTexture(GL_TEXTURE_2D, textTexture);
    
    // Set texture parameters
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    // Use BGRA format for SDL surfaces with ARGB8888 format
    GLenum format = GL_BGRA;
    
    // Store text dimensions for centering
    textWidth = surface->w;
    textHeight = surface->h;

    // 设置像素存储模式以匹配SDL Surface的pitch
    glPixelStorei(GL_UNPACK_ALIGNMENT, 4);
    glPixelStorei(GL_UNPACK_ROW_LENGTH, surface->pitch / 4);

    // Upload texture data
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, surface->w, surface->h, 0,
                 format, GL_UNSIGNED_BYTE, surface->pixels);

    // 设置像素存储模式以匹配SDL Surface的pitch
    glPixelStorei(GL_UNPACK_ALIGNMENT, 4);
    glPixelStorei(GL_UNPACK_ROW_LENGTH, 0);

    // Clean up
    SDL_DestroySurface(surface);
    glBindTexture(GL_TEXTURE_2D, 0);
    
    std::cout << "Text texture created: " << textWidth << "x" << textHeight << std::endl;
    
    // 在这里直接设置文本网格
    setupTextMeshInternal();
}

// 将setupTextMesh改为私有方法，并重命名以避免与之前的方法冲突
void Button::setupTextMeshInternal() {
    // 创建文本在按钮中的居中位置
    float textX = x + (width - textWidth) / 2.0f;
    float textY = y + (height - textHeight) / 2.0f;
    
    // 修正纹理坐标，确保正确映射
    float vertices[] = {
        // 位置                     // 纹理坐标
        textX,             textY,             0.0f, 0.0f, 1.0f,
        textX + textWidth, textY,             0.0f, 1.0f, 1.0f,
        textX + textWidth, textY + textHeight,0.0f, 1.0f, 0.0f,
        textX,             textY + textHeight,0.0f, 0.0f, 0.0f,
    };
    
    unsigned int indices[] = {
        0, 1, 2,
        2, 3, 0
    };

    glGenVertexArrays(1, &textVAO);
    glGenBuffers(1, &textVBO);
    glGenBuffers(1, &textEBO);

    glBindVertexArray(textVAO);
    
    glBindBuffer(GL_ARRAY_BUFFER, textVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, textEBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

    // position attribute
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    
    // texture coord attribute
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    glBindVertexArray(0);
}

void Button::render(Shader& shader, const glm::mat4& projection) {
    shader.use();
    
    // 设置逆时针为正面，并启用背面剔除
    glFrontFace(GL_CCW);
    glCullFace(GL_BACK);
    glEnable(GL_CULL_FACE);

    // 绘制按钮背景
    glm::mat4 model = glm::mat4(1.0f);
    shader.setMat4("model", model);
    shader.setMat4("projection", projection);
    
    shader.setBool("useTexture", false);
    shader.setVec4("color", hovered ? hoverColor : normalColor);
    
    glBindVertexArray(VAO);
    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
    
    // 绘制按钮文本
    if (textTexture != 0) {
        shader.setBool("useTexture", true);
        shader.setVec4("color", glm::vec4(1.0f)); // 使用白色，让纹理颜色显示
        shader.setInt("texture1", 1);
        
        // 确保在绑定纹理前激活纹理单元
        glActiveTexture(GL_TEXTURE1);
        glBindTexture(GL_TEXTURE_2D, textTexture);
        
        // 确保启用混合以正确显示文本透明度
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        
        // 使用文本专用的VAO
        glBindVertexArray(textVAO);
        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
        
        // 禁用混合，恢复状态
        glDisable(GL_BLEND);
    }
    
    glBindVertexArray(0);
    glBindTexture(GL_TEXTURE_2D, 0);
}

bool Button::isHovered(float mouseX, float mouseY) {
    return (mouseX >= x && mouseX <= x + width && 
            mouseY >= y && mouseY <= y + height);
}

void Button::setOnClick(std::function<void()> callback) {
    onClick = callback;
}

void Button::handleEvent(SDL_Event& event, float mouseX, float mouseY) {
    hovered = isHovered(mouseX, mouseY);
    
    if (event.type == SDL_EVENT_MOUSE_BUTTON_DOWN && 
        event.button.button == SDL_BUTTON_LEFT && 
        hovered && onClick) {
        onClick();
    }
}

Button::~Button() {
    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
    glDeleteBuffers(1, &EBO);
    
    glDeleteVertexArrays(1, &textVAO);
    glDeleteBuffers(1, &textVBO);
    glDeleteBuffers(1, &textEBO);
    
    glDeleteTextures(1, &textTexture);
}
