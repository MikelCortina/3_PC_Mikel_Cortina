#pragma once
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <string>


class App {
public:
    App();
    ~App();
    void run();

private:
    GLFWwindow* window = nullptr;
    void init();
    void mainLoop();
    void cleanup();
	std::string loadShaderSource(const std::string& filepath);
	void CreateVBO();

    std::string vertexShaderSource;
	std::string fragmentShaderSource;
	unsigned int VBO, VAO, shaderProgram;


};
