#include "Shader.h"

Shader::Shader(const std::string& vertexShader, const std::string& fragmentShader)
{
    initializeOpenGLFunctions();

    // Compile the shaders
    ShaderProgram = glCreateProgram();
    unsigned int vertexShaderC = compileShader(vertexShader, GL_VERTEX_SHADER);
    unsigned int fragmentShaderC = compileShader(fragmentShader, GL_FRAGMENT_SHADER);

    // Attach the shaders to the program
    glAttachShader(ShaderProgram, vertexShaderC);  
    glAttachShader(ShaderProgram, fragmentShaderC); 
    glLinkProgram(ShaderProgram);

    // Check linking status
    int linkStatus;
    glGetProgramiv(ShaderProgram, GL_LINK_STATUS, &linkStatus);
    if (linkStatus == GL_FALSE) {
        int length;
        glGetProgramiv(ShaderProgram, GL_INFO_LOG_LENGTH, &length);
        char* msg = (char*)alloca(length * sizeof(char));
        glGetProgramInfoLog(ShaderProgram, length, &length, msg);
        std::cerr << "Failed to link shader program: " << msg << std::endl;
        glDeleteShader(vertexShaderC);
        glDeleteShader(fragmentShaderC);
        glDeleteProgram(ShaderProgram);
        throw std::runtime_error("Shader program linking failed");
    }

    // Validate program
    glValidateProgram(ShaderProgram);
    int validateStatus;
    glGetProgramiv(ShaderProgram, GL_VALIDATE_STATUS, &validateStatus);
    if (validateStatus == GL_FALSE) {
        int length;
        glGetProgramiv(ShaderProgram, GL_INFO_LOG_LENGTH, &length);
        char* msg = (char*)alloca(length * sizeof(char));
        glGetProgramInfoLog(ShaderProgram, length, &length, msg);
        std::cerr << "Shader program validation failed: " << msg << std::endl;
    }

    glDeleteShader(vertexShaderC);
    glDeleteShader(fragmentShaderC);
}

Shader::~Shader()
{
    glDeleteProgram(ShaderProgram);
}

unsigned int Shader::compileShader(const std::string& src, unsigned int type)
{
    unsigned int id = glCreateShader(type);
    const char* source = src.c_str();
    glShaderSource(id, 1, &source, nullptr);
    glCompileShader(id);

    int result;
    glGetShaderiv(id, GL_COMPILE_STATUS, &result);
    if (result == GL_FALSE)
    {
        int length;
        glGetShaderiv(id, GL_INFO_LOG_LENGTH, &length);
        char* msg = (char*)alloca(length * sizeof(char));  // Use alloca to allocate on the stack
        glGetShaderInfoLog(id, length, &length, msg);

        std::cerr << "Failed to compile "
            << (type == GL_VERTEX_SHADER ? "Vertex Shader" : "Fragment Shader") << std::endl;
        std::cerr << msg << std::endl;

        glDeleteShader(id);  
        return 0;
    }
    return id;
}

void Shader::Bind()
{
    glUseProgram(ShaderProgram);
}

void Shader::UnBind()
{
    glUseProgram(0);
}

int Shader::getUniformLocation(const std::string& name)
{
    if (locationCache.find(name) != locationCache.end())
    {
        return locationCache[name];
    }

    int location = glGetUniformLocation(ShaderProgram, name.c_str());
    if (location == -1)
    {
        std::cout << "Warning: Uniform '" << name << "' not found." << std::endl;
    }
    else
    {
        locationCache[name] = location;
    }
    return location;
}

void Shader::setUniform4f(const std::string& name, float v0, float v1, float v2, float v3)
{
    glUniform4f(getUniformLocation(name), v0, v1, v2, v3);
}

void Shader::setUniform4f(const std::string& name, glm::vec4 color)
{
    glUniform4f(getUniformLocation(name), color.x, color.y, color.z, color.w);
}

void Shader::setUniform2f(const std::string& name, float v0, float v1)
{
    glUniform2f(getUniformLocation(name), v0, v1);
}

void Shader::setUniform1f(const std::string& name, float v0)
{
    glUniform1f(getUniformLocation(name), v0);
}

void Shader::setUniformMatrix4fv(const std::string& name, const glm::mat4& matrix)
{
    glUniformMatrix4fv(getUniformLocation(name), 1, GL_FALSE, &matrix[0][0]);
}

void Shader::setVertexAttribDivisor(int id, int divisor)
{
    glVertexAttribDivisor(id, divisor);
}
