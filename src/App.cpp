#include "App.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>

static bool checkShaderCompileStatus(unsigned int shader, const std::string& name) {
    GLint success = 0;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
    if (!success) {
        GLint logLen = 0;
        glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &logLen);
        std::vector<char> log(logLen + 1);
        glGetShaderInfoLog(shader, logLen, nullptr, log.data());
        std::cerr << "Error compilando shader (" << name << "):\n" << log.data() << "\n";
        return false;
    }
    return true;
}

static bool checkProgramLinkStatus(unsigned int program) {
    GLint success = 0;
    glGetProgramiv(program, GL_LINK_STATUS, &success);
    if (!success) {
        GLint logLen = 0;
        glGetProgramiv(program, GL_INFO_LOG_LENGTH, &logLen);
        std::vector<char> log(logLen + 1);
        glGetProgramInfoLog(program, logLen, nullptr, log.data());
        std::cerr << "Error enlazando programa:\n" << log.data() << "\n";
        return false;
    }
    return true;
}

App::App() {
    init();
}

App::~App() {
    cleanup();
}

std::string App::loadShaderSource(const std::string& filepath) {
    std::ifstream file(filepath);
    if (!file.is_open()) {
        std::cerr << "Error al abrir el archivo de shader: " << filepath << "\n";
        return "";
    }
    std::stringstream buffer;
    buffer << file.rdbuf();
    return buffer.str();
}

void App::CreateVBO()
{
    // Datos interleaved: posición (x,y,z) + color (r,g,b)
    GLfloat vertices[] = {
        // positions         // colors
        -0.5f, -0.5f, 0.0f,  1.0f, 0.0f, 0.0f,
         0.5f, -0.5f, 0.0f,  0.0f, 1.0f, 0.0f,
         0.0f,  0.5f, 0.0f,  0.0f, 0.0f, 1.0f
    };

    // Usar variables miembro (declaradas en App.h)
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);

    glBindVertexArray(VAO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    // Atributo 0: posición (vec3)
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    // Atributo 1: color (vec3)
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    // Unbind por seguridad
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
}   

void App::init() {

    vertexShaderSource = loadShaderSource("../shaders/basic.vs");
    fragmentShaderSource = loadShaderSource("../shaders/basic.fs");

    if (!glfwInit()) {
        std::cerr << "Error iniciando GLFW\n";
        exit(-1);
    }

    window = glfwCreateWindow(800, 600, "Ejemplo OpenGL", NULL, NULL);
    if (!window) {
        std::cerr << "Error creando ventana\n";
        glfwTerminate();
        exit(-1);
    }

    glfwMakeContextCurrent(window);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cerr << "Error iniciando GLAD\n";
        exit(-1);
    }

    glViewport(0, 0, 800, 600);

    // Compilar shaders correctamente
    const char* vsrc = vertexShaderSource.c_str();
    const char* fsrc = fragmentShaderSource.c_str();

    unsigned int vertexShader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertexShader, 1, &vsrc, nullptr);
    glCompileShader(vertexShader);
    if (!checkShaderCompileStatus(vertexShader, "vertex")) {
        glDeleteShader(vertexShader);
        exit(-1);
    }

    unsigned int fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragmentShader, 1, &fsrc, nullptr);
    glCompileShader(fragmentShader);
    if (!checkShaderCompileStatus(fragmentShader, "fragment")) {
        glDeleteShader(vertexShader);
        glDeleteShader(fragmentShader);
        exit(-1);
    }

    shaderProgram = glCreateProgram();
    glAttachShader(shaderProgram, vertexShader);
    glAttachShader(shaderProgram, fragmentShader);
    glLinkProgram(shaderProgram);
    if (!checkProgramLinkStatus(shaderProgram)) {
        glDeleteShader(vertexShader);
        glDeleteShader(fragmentShader);
        glDeleteProgram(shaderProgram);
        exit(-1);
    }

    // Ya enlazados, podemos borrar los shaders individuales
    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);

    // Validar programa (opcional)
    glValidateProgram(shaderProgram);

    // Crear buffers y VAO
    CreateVBO();

    // Establecer color de limpieza por defecto
    glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
}

void App::run() {
    mainLoop();
}

void App::mainLoop() {
    while (!glfwWindowShouldClose(window)) {
        glClear(GL_COLOR_BUFFER_BIT);

        glUseProgram(shaderProgram);
        glBindVertexArray(VAO);
        // Dibujar con glDrawArrays ya que usamos sólo VBO sin EBO
        glDrawArrays(GL_TRIANGLES, 0, 3);
        glBindVertexArray(0);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }
}

void App::cleanup() {
    if (shaderProgram) {
        glDeleteProgram(shaderProgram);
        shaderProgram = 0;
    }
    if (VBO) {
        glDeleteBuffers(1, &VBO);
        VBO = 0;
    }
    if (VAO) {
        glDeleteVertexArrays(1, &VAO);
        VAO = 0;
    }

    if (window) {
        glfwDestroyWindow(window);
        window = nullptr;
    }
    glfwTerminate();
}
