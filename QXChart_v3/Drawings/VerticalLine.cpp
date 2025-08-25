#include "VerticalLine.h"
#include "../BaseChart.h"

void VerticalLine::render(BaseChart* chart) 
{
    int chartWidth = chart->width();
    int chartHeight = chart->height();
    float x = chart->timestampToX(timestamp);
    if (x >= 0 && x <= chartWidth) 
    {
        std::vector<Vertex> vertices = { {x, static_cast<float>(chart->bottomRectHeight)}, {x, static_cast<float>(chartHeight)} };
        chart->renderer->renderLineStrip(vertices, color, thickness); // Green line
        if (isHighlighted)
			chart->renderer->renderCircle(
                x, static_cast<float>(chart->paddingBottom + (chart->height() - chart->paddingBottom) / 2),
                CIRCLE_RADIUS, color
            ); // Highlighted circle
    }
}

bool VerticalLine::hitTest(float x, float y, BaseChart* chart, int& pointIndex) 
{
    float xLine = chart->timestampToX(timestamp);
    float dist = std::abs(x - xLine);
    pointIndex = -1; // Only whole line dragging
    if (dist >= SELECTION_THRESHOLD)
        return false;
    return true;
}

void VerticalLine::startDrag(int /*pointIndex*/, double /*cursorChartX*/, double /*cursorChartY*/) 
{
    // No state to store; timestamp will be set directly in dragTo
}

void VerticalLine::dragTo(double cursorChartX, double /*cursorChartY*/) 
{
    timestamp = cursorChartX;
}

void VerticalLine::endDrag() 
{
    // No cleanup needed
}

void VerticalLine::addVertex(int pointIndex, double timestamp, double price)
{
	this->timestamp = timestamp; // Update the timestamp directly
}