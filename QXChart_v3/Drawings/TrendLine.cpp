#include "TrendLine.h"
#include "../BaseChart.h"

void TrendLine::render(BaseChart* chart) 
{
    int chartWidth = chart->width();
    int chartHeight = chart->height();
    float bottomRectHeight = chart->bottomRectHeight;

    float x1 = chart->timestampToX(startX);
    float y1 = chart->priceToY(startY, chartHeight, chart->currentPriceMin, chart->currentPriceMax);
    float x2 = chart->timestampToX(endX);
    float y2 = chart->priceToY(endY, chartHeight, chart->currentPriceMin, chart->currentPriceMax);

    bool xVisible = (x1 >= 0 && x1 <= chartWidth) || (x2 >= 0 && x2 <= chartWidth) ||
        (x1 < 0 && x2 > chartWidth) || (x1 > chartWidth && x2 < 0);
    bool yVisible = (y1 >= bottomRectHeight && y1 <= chartHeight) || (y2 >= bottomRectHeight && y2 <= chartHeight) ||
        (y1 < bottomRectHeight && y2 > chartHeight) || (y1 > chartHeight && y2 < bottomRectHeight);

    if (xVisible && yVisible) {
        std::vector<Vertex> vertices = { {x1, y1}, {x2, y2} };
        chart->renderer->renderLineStrip(vertices, color, thickness); // Red line
        if (isHighlighted) 
        {
            chart->renderer->renderCircle(x1, y1, CIRCLE_RADIUS, color); // Green circle
            chart->renderer->renderCircle(x2, y2, CIRCLE_RADIUS, color);
        }
    }
}

bool TrendLine::hitTest(float x, float y, BaseChart* chart, int& pointIndex) 
{
    int chartHeight = chart->height();
    float x1 = chart->timestampToX(startX);
    float y1 = chart->priceToY(startY, chartHeight, chart->currentPriceMin, chart->currentPriceMax);
    float x2 = chart->timestampToX(endX);
    float y2 = chart->priceToY(endY, chartHeight, chart->currentPriceMin, chart->currentPriceMax);

    float distStart = std::sqrt(std::pow(x - x1, 2) + std::pow(y - y1, 2));
    float distEnd = std::sqrt(std::pow(x - x2, 2) + std::pow(y - y2, 2));
    float distToLine = std::numeric_limits<float>::max();

    if (x1 != x2 || y1 != y2) 
    {
        float t = ((x - x1) * (x2 - x1) + (y - y1) * (y2 - y1)) / (std::pow(x2 - x1, 2) + std::pow(y2 - y1, 2));
        t = std::max(0.0f, std::min(1.0f, t));
        float projX = x1 + t * (x2 - x1);
        float projY = y1 + t * (y2 - y1);
        distToLine = std::sqrt(std::pow(x - projX, 2) + std::pow(y - projY, 2));
    }

    float minDist = std::min({ distStart, distEnd, distToLine });
    if (minDist <= SELECTION_THRESHOLD)
    {
        if (distStart <= CIRCLE_RADIUS) 
            pointIndex = 0; // Start point
        else if (distEnd <= CIRCLE_RADIUS)
            pointIndex = 1; // End point
        else
            pointIndex = -1; // Whole line

        return true;
    }

    return false;
}

void TrendLine::startDrag(int pointIndex, double cursorChartX, double cursorChartY) 
{
    dragPointIndex = pointIndex;
    if (pointIndex == -1) 
    {
        initialStartX = startX;
        initialStartY = startY;
        initialEndX = endX;
        initialEndY = endY;
        initialCursorX = cursorChartX;
        initialCursorY = cursorChartY;
    }
}

void TrendLine::dragTo(double cursorChartX, double cursorChartY) 
{
    if (dragPointIndex == -1) 
    { // Whole line
        double deltaX = cursorChartX - initialCursorX;
        double deltaY = cursorChartY - initialCursorY;
        startX = initialStartX + deltaX;
        startY = initialStartY + deltaY;
        endX = initialEndX + deltaX;
        endY = initialEndY + deltaY;
    }
    else if (dragPointIndex == 0) 
    { // Start point
        startX = cursorChartX;
        startY = cursorChartY;
    }
    else if (dragPointIndex == 1) 
    { // End point
        endX = cursorChartX;
        endY = cursorChartY;
    }
}

void TrendLine::endDrag() 
{
    dragPointIndex = -1;
}

void TrendLine::addVertex(int pointIndex, double timestamp, double price)
{
    if (pointIndex == 0)
    {
        startX = timestamp; 
        startY = price;
    }
    else if (pointIndex == 1)
    {
        endX = timestamp;
        endY = price;
    }
}
