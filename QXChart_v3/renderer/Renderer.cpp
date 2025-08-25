#include "Renderer.h"

const std::vector<Vertex> Renderer::unitBodyVertices = {
	{ 0.0f, 0.0f }, { 1.0f, 0.0f }, { 1.0f, 1.0f },
	{ 1.0f, 1.0f }, { 0.0f, 1.0f }, { 0.0f, 0.0f }
};

const std::vector<Vertex> Renderer::unitWickVertices = {
	{ 0.0f, 0.0f }, { 0.0f, 1.0f }
};

Renderer::Renderer()
{
	initializeOpenGLFunctions();

	// Setup layouts
	baseLayout.push<float>(2);
}

Renderer::~Renderer()
{
}

void Renderer::initialize()
{
	glEnable(GL_MULTISAMPLE);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	glEnable(GL_BLEND);

	if (shaderPrograms.notCompiled())
		shaderPrograms.compileAll();

	// Initialize Vertex arrays and Vertex buffers for candle rendering
	vaoUnitCandle = std::make_unique<VertexArray>();
	vaoUnitWick = std::make_unique<VertexArray>();
	vaoCandleInstance = std::make_unique<VertexArray>();
	vboUnitCandle = std::make_unique<VertexBuffer>();
	vboUnitWick = std::make_unique<VertexBuffer>();
	vboCandleInstance = std::make_unique<VertexBuffer>();

	vaoUnitCandle->Bind();
	vboUnitCandle->Bind();
	vboUnitCandle->updateBuffer(unitBodyVertices.data(), unitBodyVertices.size() * sizeof(Vertex));
	vaoUnitCandle->addBuffer(*vboUnitCandle, baseLayout);
	vboCandleInstance->Bind();
	glEnableVertexAttribArray(2); // xOffset
	glVertexAttribPointer(2, 1, GL_FLOAT, GL_FALSE, sizeof(CandleInstance), (void*)0);
	shaderPrograms.candleBodyShaderProgram->setVertexAttribDivisor(2, 1);

	glEnableVertexAttribArray(3); // openY
	glVertexAttribPointer(3, 1, GL_FLOAT, GL_FALSE, sizeof(CandleInstance), (void*)4);
	shaderPrograms.candleBodyShaderProgram->setVertexAttribDivisor(3, 1);

	glEnableVertexAttribArray(4); // closeY
	glVertexAttribPointer(4, 1, GL_FLOAT, GL_FALSE, sizeof(CandleInstance), (void*)8);
	shaderPrograms.candleBodyShaderProgram->setVertexAttribDivisor(4, 1);

	glEnableVertexAttribArray(5); // candleWidth
	glVertexAttribPointer(5, 1, GL_FLOAT, GL_FALSE, sizeof(CandleInstance), (void*)20);
	shaderPrograms.candleBodyShaderProgram->setVertexAttribDivisor(5, 1);

	glEnableVertexAttribArray(6); // color
	glVertexAttribPointer(6, 3, GL_FLOAT, GL_FALSE, sizeof(CandleInstance), (void*)24);
	shaderPrograms.candleBodyShaderProgram->setVertexAttribDivisor(6, 1);

	vaoUnitWick->Bind();
	vboUnitWick->Bind();
	vboUnitWick->updateBuffer(unitWickVertices.data(), unitWickVertices.size() * sizeof(Vertex));
	vaoUnitWick->addBuffer(*vboUnitWick, baseLayout);
	vboCandleInstance->Bind();
	glEnableVertexAttribArray(2); // xOffset
	glVertexAttribPointer(2, 1, GL_FLOAT, GL_FALSE, sizeof(CandleInstance), (void*)0);
	shaderPrograms.candleWickShaderProgram->setVertexAttribDivisor(2, 1);

	glEnableVertexAttribArray(3); // lowY
	glVertexAttribPointer(3, 1, GL_FLOAT, GL_FALSE, sizeof(CandleInstance), (void*)16);
	shaderPrograms.candleWickShaderProgram->setVertexAttribDivisor(3, 1);

	glEnableVertexAttribArray(4); // highY
	glVertexAttribPointer(4, 1, GL_FLOAT, GL_FALSE, sizeof(CandleInstance), (void*)12);
	shaderPrograms.candleWickShaderProgram->setVertexAttribDivisor(4, 1);

	glEnableVertexAttribArray(5); // candleWidth
	glVertexAttribPointer(5, 1, GL_FLOAT, GL_FALSE, sizeof(CandleInstance), (void*)20);
	shaderPrograms.candleWickShaderProgram->setVertexAttribDivisor(5, 1);

	glEnableVertexAttribArray(6); // color
	glVertexAttribPointer(6, 3, GL_FLOAT, GL_FALSE, sizeof(CandleInstance), (void*)24);
	shaderPrograms.candleWickShaderProgram->setVertexAttribDivisor(6, 1);

	// Initialize Vertex arrays and Vertex buffers for grid rendering
	vao = std::make_unique<VertexArray>();
	vbo = std::make_unique<VertexBuffer>();

	vao->Bind();
	vao->addBuffer(*vbo, baseLayout);

	// Initialize the TextRenderer
	std::string fontPath = (std::filesystem::current_path() / "fonts/Cabin-Regular.ttf").string();
	txtRenderer12 = std::make_unique<TextRenderer>(fontPath, 12);
	txtRenderer12->loadFont();

	// Add error checking
	GLenum err;
	while ((err = glGetError()) != GL_NO_ERROR) {
		qDebug() << "OpenGL error in Renderer::initialize :" << err;
	}
}

void Renderer::resize(int w, int h)
{
	this->w = w; this->h = h;
	// Update the projection matrix
	glm::mat4 orthoMat = glm::ortho(0.0f, static_cast<float>(w), 0.0f, static_cast<float>(h));

	// Update shader uniforms
	shaderPrograms.baseShaderProgram->Bind();
	shaderPrograms.baseShaderProgram->setUniformMatrix4fv("projection", orthoMat);
	shaderPrograms.candleBodyShaderProgram->Bind();
	shaderPrograms.candleBodyShaderProgram->setUniformMatrix4fv("projection", orthoMat);
	shaderPrograms.candleWickShaderProgram->Bind();
	shaderPrograms.candleWickShaderProgram->setUniformMatrix4fv("projection", orthoMat);
	shaderPrograms.circleShaderProgram->Bind();
	shaderPrograms.circleShaderProgram->setUniformMatrix4fv("projection", orthoMat);

	GLenum err;
	while ((err = glGetError()) != GL_NO_ERROR) {
		qDebug() << "OpenGL error in Renderer::resize :" << err;
	}
}

void Renderer::renderBasic(const std::vector<Vertex>& data, glm::vec4 color, GLenum mode)
{
	shaderPrograms.baseShaderProgram->Bind();
	shaderPrograms.baseShaderProgram->setUniform4f("clr", color);
	vbo->updateBuffer(data.data(), data.size() * sizeof(Vertex));
	vao->Bind();
	glDrawArrays(mode, 0, data.size());

	//GLenum err;
	//while ((err = glGetError()) != GL_NO_ERROR) {
	//	qDebug() << "OpenGL error in Renderer::renderBasic:" << err;
	//}
}

void Renderer::renderPoints(const std::vector<Vertex>& data, glm::vec4 color, float pointSize)
{
	glPointSize(pointSize);
	renderBasic(data, color, GL_POINTS);
}

void Renderer::renderInterConnectedRects(const std::vector<Vertex>& data, glm::vec4 color)
{
	renderBasic(data, color, GL_TRIANGLE_STRIP);
}

void Renderer::renderCandlesticks(const std::vector<CandleInstance>& instances) {
    if (instances.empty()) return;

    // Update instance buffer
    vboCandleInstance->Bind();
    vboCandleInstance->updateBuffer(instances.data(), instances.size() * sizeof(CandleInstance));

    // Candle body rendering
    shaderPrograms.candleBodyShaderProgram->Bind();
    vaoUnitCandle->Bind();
    glDrawArraysInstanced(GL_TRIANGLES, 0, 6, instances.size());

    //// Wick rendering
    shaderPrograms.candleWickShaderProgram->Bind();
    vaoUnitWick->Bind();
    glDrawArraysInstanced(GL_LINES, 0, 2, instances.size());

    // Check for OpenGL errors
    GLenum err;
    while ((err = glGetError()) != GL_NO_ERROR) {
        qDebug() << "OpenGL error in Renderer::renderCandlesticks:" << err;
    }
}

void Renderer::renderLines(const std::vector<Vertex>& LinePositions, glm::vec4 color)
{
	renderBasic(LinePositions, color, GL_LINES);
}

void Renderer::renderLineStrip(const std::vector<Vertex>& vertices, glm::vec4 color, float thickness)
{
	if (vertices.size() < 2) return;

	std::vector<Vertex> stripVertices;
	for (size_t i = 0; i < vertices.size() - 1; i++) {
		auto segment = lineToRectToTriangle(vertices[i], vertices[i + 1], thickness);
		if (segment.empty()) continue;

		// Add degenerate triangles between segments (except for first segment)
		if (i > 0) {
			stripVertices.push_back(stripVertices.back()); // Repeat last vertex
			stripVertices.push_back(segment[0]); // First vertex of new segment
		}

		stripVertices.insert(stripVertices.end(), segment.begin(), segment.end());
	}

	if (stripVertices.empty()) return;

	renderBasic(stripVertices, color, GL_TRIANGLE_STRIP);
}

void Renderer::renderCursor(const std::vector<Vertex>& cursorLines)
{
	if (cursorLines.empty()) return;

	shaderPrograms.baseShaderProgram->Bind();
	shaderPrograms.baseShaderProgram->setUniform4f("clr", 1.0f, 1.0f, 1.0f, 0.3f);
	vbo->updateBuffer(cursorLines.data(), cursorLines.size() * sizeof(Vertex));
	vao->Bind();

	// Draw lines
	glDrawArrays(GL_LINES, 0, 4);

	// Draw Boxes
	shaderPrograms.baseShaderProgram->setUniform4f("clr", 1, 1, 1, 1);
	glDrawArrays(GL_TRIANGLES, 4, 12);

	GLenum err;
	while ((err = glGetError()) != GL_NO_ERROR) {
		qDebug() << "OpenGL error in Renderer::renderCursor:" << err;
	}
}

void Renderer::renderText(const std::string& text, float x, float y, const std::array<float, 4> color, int viewportWidth, int viewportHeight)
{
	txtRenderer12->updateBuffer(text, x, y);
	txtRenderer12->renderText(viewportWidth, viewportHeight, color);
}

void Renderer::renderCircle(float centerX, float centerY, float radius, glm::vec4 color) {
	// Define a quad that encloses the circle
	std::vector<Vertex> vertices = {
		{centerX - radius, centerY - radius}, // Bottom-left
		{centerX + radius, centerY - radius}, // Bottom-right
		{centerX - radius, centerY + radius}, // Top-left
		{centerX + radius, centerY + radius},  // Top-right
	};

	// Use circle shader
	shaderPrograms.circleShaderProgram->Bind();
	shaderPrograms.circleShaderProgram->setUniform2f("center", centerX, centerY);
	shaderPrograms.circleShaderProgram->setUniform1f("radius", radius);
	shaderPrograms.circleShaderProgram->setUniform4f("color", color);

	// Update VBO and render
	vbo->updateBuffer(vertices.data(), vertices.size() * sizeof(Vertex));
	vao->Bind();
	glDrawArrays(GL_TRIANGLE_STRIP, 0, vertices.size());

	// Check for OpenGL errors
	GLenum err;
	while ((err = glGetError()) != GL_NO_ERROR) {
		qDebug() << "OpenGL error in Renderer::renderCircle:" << err;
	}
}

void Renderer::renderPolygon(const std::vector<Vertex>& vertices, glm::vec4 fillColor, float borderThickness, glm::vec4 borderColor)
{
	if (vertices.size() < 3) return;

	shaderPrograms.baseShaderProgram->Bind();
	vao->Bind();

	vbo->updateBuffer(vertices.data(), vertices.size() * sizeof(Vertex));
	shaderPrograms.baseShaderProgram->setUniform4f("clr", fillColor);
	glDrawArrays(GL_TRIANGLE_FAN, 0, vertices.size());

	if (borderThickness > 0.0f) 
	{
		std::vector<Vertex> borderVertices = vertices;
		borderVertices.push_back(vertices[0]);

		vbo->updateBuffer(borderVertices.data(), borderVertices.size() * sizeof(Vertex));
		shaderPrograms.baseShaderProgram->setUniform4f("clr", borderColor);
		glLineWidth(borderThickness);
		glDrawArrays(GL_LINE_LOOP, 0, borderVertices.size());
	}

	// Check for OpenGL errors
	//GLenum err;
	//while ((err = glGetError()) != GL_NO_ERROR) {
	//	qDebug() << "OpenGL error in Renderer::renderPolygon:" << err;
	//}
}

void Renderer::clearColor(const glm::vec4& color) {
	glClearColor(color.r, color.g, color.b, color.a);
}

void Renderer::clear() 
{
	glClear(GL_COLOR_BUFFER_BIT);
}

// Static utility function
std::vector<Vertex> Renderer::lineToRectToTriangle(const Vertex coord1, const Vertex coord2, float thickness)
{
	// Convert coordinates to vectors
	float p1_x = coord1.x;
	float p1_y = coord1.y;
	float p2_x = coord2.x;
	float p2_y = coord2.y;

	// Calculate the direction vector of the line
	float direction_x = p2_x - p1_x;
	float direction_y = p2_y - p1_y;

	// Calculate the length of the direction vector
	float length = std::sqrt(direction_x * direction_x + direction_y * direction_y);

	if (length == 0) {
		throw std::invalid_argument("The two coordinates must be different.");
	}

	// Normalize the direction vector to get a unit vector
	float unit_direction_x = direction_x / length;
	float unit_direction_y = direction_y / length;

	// Calculate the perpendicular vector (-y, x)
	float perp_x = -unit_direction_y * (thickness / 2);
	float perp_y = unit_direction_x * (thickness / 2);

	// Calculate the rectangle's corners
	std::vector<Vertex> rect_corners = {
		{p1_x + perp_x, p1_y + perp_y}, // Corner 1
		{p2_x + perp_x, p2_y + perp_y}, // Corner 2
		{p2_x - perp_x, p2_y - perp_y}, // Corner 3

		{p2_x - perp_x, p2_y - perp_y}, // Corner 3
		{p1_x - perp_x, p1_y - perp_y}, // Corner 4
		{p1_x + perp_x, p1_y + perp_y}  // Corner 1
	};

	return rect_corners; // Return the corners as a flat vector
}

std::vector<Vertex> Renderer::lineToRect(const Vertex coord1, const Vertex coord2, float thickness)
{
	float p1_x = coord1.x, p1_y = coord1.y, p2_x = coord2.x, p2_y = coord2.y;
	float direction_x = p2_x - p1_x, direction_y = p2_y - p1_y;
	float length = std::sqrt(direction_x * direction_x + direction_y * direction_y);
	if (length == 0) return {};
	float unit_direction_x = direction_x / length, unit_direction_y = direction_y / length;
	float perp_x = -unit_direction_y * (thickness / 2.0f), perp_y = unit_direction_x * (thickness / 2.0f); // (-y, x) . (x, y) = 0
	return {
		{p1_x + perp_x, p1_y + perp_y}, // p1+perp
		{p1_x - perp_x, p1_y - perp_y}, // p1-perp
		{p2_x + perp_x, p2_y + perp_y}, // p2+perp
		{p2_x - perp_x, p2_y - perp_y}  // p2-perp
	};
}