#include "HorizontalLine.h"
#include "../BaseChart.h"

void HorizontalLine::render(BaseChart* chart) 
{
    int chartWidth = chart->width();
    int chartHeight = chart->height();
    float y = chart->priceToY(price, chartHeight, chart->currentPriceMin, chart->currentPriceMax);
    if (y >= chart->bottomRectHeight && y <= chartHeight) 
    {
        std::vector<Vertex> vertices = { {0.0f, y}, {static_cast<float>(chartWidth), y} };
        chart->renderer->renderLineStrip(vertices, color, thickness); // Blue line
        if (isHighlighted)
            chart->renderer->renderCircle(static_cast<float>(chart->width() / 2), y, CIRCLE_RADIUS, color);
    }
}

bool HorizontalLine::hitTest(float x, float y, BaseChart* chart, int& pointIndex) 
{
    int chartHeight = chart->height();
    float yLine = chart->priceToY(price, chartHeight, chart->currentPriceMin, chart->currentPriceMax);
    float dist = std::abs(y - yLine);
    pointIndex = -1; // Only whole line dragging
    if (dist >= SELECTION_THRESHOLD)
        return false;
    return true;
}

void HorizontalLine::startDrag(int /*pointIndex*/, double /*cursorChartX*/, double /*cursorChartY*/) 
{
    // No state to store; price will be set directly in dragTo
}

void HorizontalLine::dragTo(double /*cursorChartX*/, double cursorChartY) 
{
    price = cursorChartY;
}

void HorizontalLine::endDrag() 
{
    // No cleanup needed
}

void HorizontalLine::addVertex(int pointIndex, double timestamp, double price) 
{
	this->price = price; 
}