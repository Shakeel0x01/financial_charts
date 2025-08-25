#pragma once

#include "Drawing.h"

class HorizontalLine : public Drawing 
{
public:
    HorizontalLine(double price, glm::vec4 color = { 1, 1, 1, 1 }, unsigned int thickness = 3) : price(price)
    {
		this->color = color;
		this->thickness = thickness;
    }
    void render(BaseChart* chart) override;
    bool hitTest(float x, float y, BaseChart* chart, int& pointIndex) override;
    void startDrag(int pointIndex, double cursorChartX, double cursorChartY) override;
    void dragTo(double cursorChartX, double cursorChartY) override;
    void endDrag() override;
    void addVertex(int pointIndex, double timestamp, double price) override;

private:
    double price;
};