#pragma once

#include <QtOpenGL/QOpenGLFunctions_3_3_Core>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/matrix.hpp>

#include <filesystem>
#include <memory>
#include <array>

#include "VertexBufferLayout.h"
#include "VertexBuffer.h"
#include "VertexArray.h"

#include "ShaderPrograms.h"
#include "TextRenderer.h"
#include "../structs.h"

class Renderer : public QOpenGLFunctions_3_3_Core
{
public:
	Renderer();
	~Renderer();

	void initialize();
	void resize(int w, int h);

	void renderBasic(const std::vector<Vertex>& data, glm::vec4 color, GLenum mode);
	void renderPoints(const std::vector<Vertex>& data, glm::vec4 color, float pointSize);
	void renderInterConnectedRects(const std::vector<Vertex>& data, glm::vec4 color);
	void renderCandlesticks(const std::vector<CandleInstance>& instances);
	void renderLines(const std::vector<Vertex>& gridPositions, glm::vec4 color);
	void renderLineStrip(const std::vector<Vertex>& Vertices, glm::vec4 color, float thickness);
	void renderCursor(const std::vector<Vertex>& cursorLines);
	void renderText(const std::string& text, float x, float y, const std::array<float, 4> color, int viewportWidth, int viewportHeight);
	void renderCircle(float centerX, float centerY, float radius, glm::vec4 color);
	void renderPolygon(const std::vector<Vertex>& vertices, glm::vec4 fillColor, float borderThickness, glm::vec4 borderColor);
	void clearColor(const glm::vec4& color);
	void clear();

	// For text rendering
	std::unique_ptr<TextRenderer> txtRenderer12;

	// static utility functions
	static std::vector<Vertex> lineToRectToTriangle(const Vertex coord1, const Vertex coord2, float thickness);
	std::vector<Vertex> lineToRect(const Vertex coord1, const Vertex coord2, float thickness);

private:
	ShaderPrograms shaderPrograms;

	// For Candlestick rendering
	static const std::vector<Vertex> unitBodyVertices, unitWickVertices;
	std::unique_ptr<VertexArray>  vaoUnitCandle, vaoUnitWick, vaoCandleInstance;
	std::unique_ptr<VertexBuffer> vboUnitCandle, vboUnitWick, vboCandleInstance;
	VertexBufferLayout candleLayout;

	// For grid and cursor lines rendering
	std::unique_ptr<VertexArray> vao;
	std::unique_ptr<VertexBuffer> vbo;
	VertexBufferLayout baseLayout;

	float w, h;
};

