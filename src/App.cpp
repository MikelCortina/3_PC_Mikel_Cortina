#include "App.h"
#include <iostream>

App::App() {
    init();
}

App::~App() {
    cleanup();
}

void App::init() {
    // Inicializar GLFW
    if (!glfwInit()) {
        std::cerr << "GLFW init failed\n";
        std::exit(-1);
    }

    // Pedimos OpenGL 3.3 Core
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    // Crear ventana
    window = glfwCreateWindow(800, 600, "OpenGL Base", nullptr, nullptr);
    if (!window) {
        std::cerr << "Window creation failed\n";
        glfwTerminate();
        std::exit(-1);
    }

    glfwMakeContextCurrent(window);

    // Cargar funciones OpenGL con GLAD
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cerr << "GLAD init failed\n";
        std::exit(-1);
    }

    // Viewport inicial
    glViewport(0, 0, 800, 600);
}

void App::loop() {
    while (!glfwWindowShouldClose(window)) {

        // Limpiar pantalla
        glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        // Swap buffers + eventos
        glfwSwapBuffers(window);
        glfwPollEvents();
    }
}

void App::cleanup() {
    glfwDestroyWindow(window);
    glfwTerminate();
}

void App::run() {
    loop();
}
