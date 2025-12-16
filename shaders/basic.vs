#version 330 core

// Posición del vértice (location = 0 en el VAO)
layout (location = 0) in vec3 aPos;

void main()
{
    // OpenGL espera coordenadas en espacio clip
    gl_Position = vec4(aPos.x, aPos.y, aPos.z, 1.0);
}
