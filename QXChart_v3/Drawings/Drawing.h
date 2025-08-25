#pragma once

#include <glm/glm.hpp>

class BaseChart;

class Drawing 
{
public:
    virtual ~Drawing() = default;
    virtual void render(BaseChart* chart) = 0;
    virtual bool hitTest(float x, float y, BaseChart* chart, int& pointIndex) = 0;
    virtual void startDrag(int pointIndex, double cursorChartX, double cursorChartY) = 0;
    virtual void dragTo(double cursorChartX, double cursorChartY) = 0;
    virtual void endDrag() = 0;
    virtual void setHighlighted(int highlighted) { isHighlighted = highlighted; }

	virtual void setColor(glm::vec4 color) { this->color = color; }
	virtual glm::vec4 getColor() const { return color; }
	virtual void setThickness(unsigned int thickness) { this->thickness = thickness; }
	virtual unsigned int getThickness() const { return thickness; }

    virtual void addVertex(int pointIndex, double timestamp, double price) = 0;

    static constexpr float SELECTION_THRESHOLD = 10.0f;
    static constexpr float CIRCLE_RADIUS = 7.0f;
    int isHighlighted = 0;

protected:
	glm::vec4 color; // Default color is white
	unsigned int thickness; // Default thickness
};