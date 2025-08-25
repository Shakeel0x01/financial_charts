#pragma once

#include <unordered_map>
#include <iostream>
#include <string>

#include <QtOpenGL/QOpenGLFunctions_3_3_Core>
#include <glm/mat4x4.hpp>

class Shader : public QOpenGLFunctions_3_3_Core
{
private:
    unsigned int ShaderProgram;
    std::unordered_map<std::string, int> locationCache;

public:
    Shader(const std::string& vertexShader, const std::string& fragmentShader);
    ~Shader();
    unsigned int compileShader(const std::string& src, unsigned int type);
    void Bind();
    void UnBind();

    int getUniformLocation(const std::string& name);
    void setUniform4f(const std::string& name, float v0, float v1, float v2, float v3);
    void setUniform4f(const std::string& name, glm::vec4 color);
    void setUniform2f(const std::string& name, float v0, float v1);
    void setUniform1f(const std::string& name, float v0);
    void setUniformMatrix4fv(const std::string& name, const glm::mat4& matrix);
    void setVertexAttribDivisor(int id, int divisor);
};