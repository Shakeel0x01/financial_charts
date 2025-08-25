#pragma once

#include "Drawing.h"

class TrendLine : public Drawing 
{
public:
    TrendLine(double startTimestamp, double startPrice, double endTimestamp, double endPrice, glm::vec4 color = {1, 1, 1, 1}, unsigned int thickness = 3)
        : startX(startTimestamp), startY(startPrice), endX(endTimestamp), endY(endPrice) 
    {
        this->color = color; this->thickness = thickness;
    }
    void render(BaseChart* chart) override;
    bool hitTest(float x, float y, BaseChart* chart, int& pointIndex) override;
    void startDrag(int pointIndex, double cursorChartX, double cursorChartY) override;
    void dragTo(double cursorChartX, double cursorChartY) override;
    void endDrag() override;
    void addVertex(int pointIndex, double timestamp, double price) override;

protected:
    double startX, startY; // Chart coordinates: timestamp, price
    double endX, endY;
    double initialStartX, initialStartY, initialEndX, initialEndY;
    double initialCursorX, initialCursorY;
    int dragPointIndex = -1; // -1 for whole line, 0 for start, 1 for end
};