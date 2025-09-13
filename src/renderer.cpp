#include "renderer.h"
#include <iostream>

Renderer::Renderer(int width, int height)
    : width(width), height(height), window(nullptr), glContext(nullptr), quit(false), font(nullptr), mouseX(0), mouseY(0) {
    
    projection = glm::ortho(0.0f, static_cast<float>(width), 0.0f, static_cast<float>(height));
}

Renderer::~Renderer() {
    buttons.clear();
    
    if (font) {
        TTF_CloseFont(font);
    }
    
    TTF_Quit();
    
    if (glContext) {
        SDL_GL_DestroyContext(glContext);
    }
    
    if (window) {
        SDL_DestroyWindow(window);
    }
    
    SDL_Quit();
}

bool Renderer::initialize() {
    // Initialize SDL
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        std::cerr << "SDL could not initialize! SDL_Error: " << SDL_GetError() << std::endl;
        return false;
    }
    
    // Set OpenGL attributes
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
    
    // Create window
    window = SDL_CreateWindow("SDL OpenGL Dialog", width, height, SDL_WINDOW_OPENGL);
    if (!window) {
        std::cerr << "Window could not be created! SDL_Error: " << SDL_GetError() << std::endl;
        return false;
    }
    
    // Create OpenGL context
    glContext = SDL_GL_CreateContext(window);
    if (!glContext) {
        std::cerr << "OpenGL context could not be created! SDL_Error: " << SDL_GetError() << std::endl;
        return false;
    }
    
    // Initialize GLAD
    if (!gladLoadGL((GLADloadfunc)SDL_GL_GetProcAddress)) {
        std::cerr << "Failed to initialize GLAD" << std::endl;
        return false;
    }
    
    // 初始化SDL_TTF
    if (!TTF_Init()) {
        std::cerr << "SDL_ttf could not initialize! SDL_ttf Error: " << SDL_GetError() << std::endl;
        return false;
    }
    
    // 加载字体
    font = TTF_OpenFont("fonts/Arial.ttf", 16);
    if (!font) {
        std::cerr << "Failed to load font! SDL_ttf Error: " << SDL_GetError() << std::endl;
        return false;
    }
    
    // Create shader
    shader = std::make_unique<Shader>("shaders/vertex.glsl", "shaders/fragment.glsl");
    
    // Configure OpenGL
    glViewport(0, 0, width, height);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    
    return true;
}

// 在render方法中添加标签渲染
void Renderer::render() {
    glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);
    
    for (auto& button : buttons) {
        button->render(*shader, projection);
    }
    
    // 渲染所有标签
    for (auto& label : labels) {
        label->render(*shader, projection);
    }
    
    SDL_GL_SwapWindow(window);
}

// 添加创建标签的方法实现
void Renderer::addLabel(float x, float y, const std::string& text, const glm::vec4& color) {
    auto label = std::make_unique<Label>(x, y, text, font, color);
    labels.push_back(std::move(label));
}

void Renderer::handleEvent(SDL_Event& event) {
    if (event.type == SDL_EVENT_QUIT) {
        quit = true;
    }
    else if (event.type == SDL_EVENT_MOUSE_MOTION) {
        // Convert SDL coordinates (top-left origin) to OpenGL coordinates (bottom-left origin)
        mouseX = static_cast<float>(event.motion.x);
        mouseY = static_cast<float>(height - event.motion.y);
    }
    
    for (auto& button : buttons) {
        button->handleEvent(event, mouseX, mouseY);
    }
}

bool Renderer::shouldQuit() const {
    return quit;
}

void Renderer::addButton(float x, float y, float width, float height, const std::string& text, std::function<void()> callback) {
    auto button = std::make_unique<Button>(x, y, width, height, text, font);
    button->setOnClick(callback);
    buttons.push_back(std::move(button));
}
