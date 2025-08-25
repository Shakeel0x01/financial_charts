#pragma once

#include "Drawing.h"

class Rectangle : public Drawing
{
public:
    Rectangle(
        const double& startTimestamp, const double& startPrice, const double& endTimestamp, const double& endPrice,
        glm::vec4 color = { 1,1,1,1 }, unsigned int lineWidth = 1, glm::vec4 fillColor = { 1,1,1,0.3 }
    )
        : startX(startTimestamp), startY(startPrice), endX(endTimestamp), endY(endPrice), fillColor(fillColor)
    {
        this->color = color;
        this->thickness = lineWidth;
    }

    void render(BaseChart* chart) override;
    bool hitTest(float x, float y, BaseChart* chart, int& pointIndex) override;
    void startDrag(int pointIndex, double cursorChartX, double cursorChartY) override;
    void dragTo(double cursorChartX, double cursorChartY) override;
    void endDrag() override;
    void addVertex(int pointIndex, double timestamp, double price)override;

private:
	glm::vec4 fillColor;
    double startX, startY, endX, endY;
    double initialStartX, initialStartY, initialEndX, initialEndY;
    double initialCursorX, initialCursorY;
    int dragPointIndex = -1; // -1 for whole line, 0 for start, 1 for end
    double *dragX, *dragY;
};
