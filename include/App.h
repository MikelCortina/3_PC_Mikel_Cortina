#ifndef APP_H
#define APP_H

#include <glad/glad.h>
#include <GLFW/glfw3.h>

class App {
public:
    App();
    ~App();

    void run();

private:
    void init();
    void loop();
    void cleanup();


    GLFWwindow* window = nullptr;
};

#endif
