#pragma once

#include <string>
#include <vector>
#include <array>
#include <map>

#include <QtOpenGL/QOpenGLFunctions_3_3_Core>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/matrix.hpp>

#include <ft2build.h>
#include FT_FREETYPE_H  

#include "VertexBufferLayout.h"
#include "VertexBuffer.h"
#include "VertexArray.h"
#include "Shader.h"

class CharacterInfo
{
public:
	float texCoords[4];
	int size[2];
	int bearing[2];
	unsigned int advance;

	CharacterInfo();
	CharacterInfo(const float* texCoords, const int* size, const int* bearing, unsigned int advance);
};

class TextRenderer : public QOpenGLFunctions_3_3_Core
{
private:
	static const std::string VERTEX_SHADER, FRAGMENT_SHADER;
	static std::unique_ptr<Shader> shaderProgram;
	std::string fontPath;
	int fontSize;
	std::map<char, CharacterInfo> characters;
	unsigned int textureAtlas, atlasWidth, atlasHeight;
	VertexArray vao;
	VertexBuffer vbo;
	unsigned int nChars;

public:
	TextRenderer(std::string& fontPath, int fontSize);
	~TextRenderer();
	
	void loadFont();
	void updateBuffer(const std::string& text, int x, int y);
	void renderText(const unsigned int wWidth, const unsigned int wHeight, const std::array<float, 4> color);
	int textSize(const std::string& str);

private:
	std::vector<float> getRenderingBuffer(float xpos, float ypos, const CharacterInfo& ch);
};