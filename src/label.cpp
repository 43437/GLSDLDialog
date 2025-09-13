#include "label.h"
#include <iostream>
#include <SDL3_image/SDL_image.h>  // 添加SDL_image头文件

Label::Label(float x, float y, const std::string& text, TTF_Font* font, const glm::vec4& color)
    : x(x), y(y), text(text), font(font), textColor(color), 
      textTexture(0), textWidth(0), textHeight(0) {
    
    createTextTexture();
    setupMesh();
}

Label::~Label() {
    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
    glDeleteBuffers(1, &EBO);
    
    if (textTexture != 0) {
        glDeleteTextures(1, &textTexture);
    }
}

void Label::createTextTexture() {
    // 如果已有纹理，先删除
    if (textTexture != 0) {
        glDeleteTextures(1, &textTexture);
        textTexture = 0;
    }

    // 如果文本为空，直接返回
    if (text.empty()) {
        textWidth = 0;
        textHeight = 0;
        return;
    }

    // 将glm::vec4颜色转换为SDL_Color
    SDL_Color color = {
        static_cast<Uint8>(textColor.r * 255),
        static_cast<Uint8>(textColor.g * 255),
        static_cast<Uint8>(textColor.b * 255),
        static_cast<Uint8>(textColor.a * 255)
    };
    
    // 使用SDL_ttf渲染文本
    SDL_Surface* surface = TTF_RenderText_Blended(font, text.c_str(), text.length(), color);
    if (!surface) {
        std::cerr << "Failed to render text: " << SDL_GetError() << std::endl;
        return;
    }

#if 0

    // 保存渲染的文本表面为PNG图片
    std::string filename = "text_" + text + ".png";
    if (IMG_SavePNG(surface, filename.c_str()) != 0) {
        std::cerr << "Failed to save surface as PNG: " << SDL_GetError() << std::endl;
    } else {
        std::cout << "Text surface saved as: " << filename << std::endl;
    }

    // 输出Surface信息以便调试
    std::cout << "Text surface created: " << surface->w << "x" << surface->h 
              << ", format: " << SDL_GetPixelFormatName(surface->format)
              << ", pitch: " << surface->pitch << std::endl;

#endif

    // 创建纹理
    glGenTextures(1, &textTexture);
    glBindTexture(GL_TEXTURE_2D, textTexture);
    
    // 设置纹理参数
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    // 使用BGRA格式，因为SDL表面使用的是ARGB8888格式
    GLenum format = GL_BGRA;
    
    // 存储文本尺寸
    textWidth = surface->w;
    textHeight = surface->h;

    // 设置像素存储模式以匹配SDL Surface的pitch
    glPixelStorei(GL_UNPACK_ALIGNMENT, 4);
    glPixelStorei(GL_UNPACK_ROW_LENGTH, surface->pitch / 4);
    
    // 上传纹理数据
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, surface->w, surface->h, 0,
                 format, GL_UNSIGNED_BYTE, surface->pixels);
    
    // 恢复默认像素存储模式
    glPixelStorei(GL_UNPACK_ALIGNMENT, 4);
    glPixelStorei(GL_UNPACK_ROW_LENGTH, 0);
    
    // 清理
    SDL_DestroySurface(surface);
    glBindTexture(GL_TEXTURE_2D, 0);
}

void Label::setupMesh() {
    // 修正纹理坐标 - 确保正确的UV映射
    float vertices[] = {
        // 位置                     // 纹理坐标 (U, V)
        x,              y,               0.0f, 0.0f, 1.0f, // 左下
        x + textWidth,  y,               0.0f, 1.0f, 1.0f, // 右下
        x + textWidth,  y + textHeight,  0.0f, 1.0f, 0.0f, // 右上
        x,              y + textHeight,  0.0f, 0.0f, 0.0f  // 左上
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
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    
    // texture coord attribute
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    glBindVertexArray(0);
}

void Label::render(Shader& shader, const glm::mat4& projection) {
    if (textTexture == 0) return;
    
    shader.use();
    
    glm::mat4 model = glm::mat4(1.0f);
    shader.setMat4("model", model);
    shader.setMat4("projection", projection);
    
    shader.setBool("useTexture", true);
    shader.setVec4("color", glm::vec4(1.0f)); // 使用白色，让纹理颜色显示
    shader.setInt("texture1", 0);
    
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, textTexture);
    
    // 启用混合以正确显示文本透明度
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    
    glBindVertexArray(VAO);
    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
    
    glBindVertexArray(0);
    glBindTexture(GL_TEXTURE_2D, 0);
}

void Label::setText(const std::string& newText) {
    if (text != newText) {
        text = newText;
        createTextTexture();
        setupMesh();
    }
}

void Label::setColor(const glm::vec4& color) {
    if (textColor != color) {
        textColor = color;
        createTextTexture();
    }
}

void Label::setPosition(float newX, float newY) {
    if (x != newX || y != newY) {
        x = newX;
        y = newY;
        setupMesh();
    }
}

// 添加一个新方法用于保存文本表面为图片
bool Label::saveTextureAsImage(const std::string& filepath) {
    // 如果没有纹理，直接返回失败
    if (textTexture == 0) return false;
    
    // 重新渲染文本到表面
    SDL_Color color = {
        static_cast<Uint8>(textColor.r * 255),
        static_cast<Uint8>(textColor.g * 255),
        static_cast<Uint8>(textColor.b * 255),
        static_cast<Uint8>(textColor.a * 255)
    };
    
    SDL_Surface* surface = TTF_RenderText_Blended(font, text.c_str(), text.length(), color);
    if (!surface) {
        std::cerr << "Failed to render text: " << SDL_GetError() << std::endl;
        return false;
    }
    
    // 保存为PNG
    bool success = (IMG_SavePNG(surface, filepath.c_str()) == 0);
    if (!success) {
        std::cerr << "Failed to save surface as PNG: " << SDL_GetError() << std::endl;
    }
    
    SDL_DestroySurface(surface);
    return success;
}
