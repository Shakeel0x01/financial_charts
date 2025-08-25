#include "Rectangle.h"

#include "../BaseChart.h"

void Rectangle::render(BaseChart* chart)
{
    int chartWidth = chart->width();
    int chartHeight = chart->height();
    float bottomRectHeight = chart->bottomRectHeight;

    float x1 = chart->timestampToX(startX);
    float y1 = chart->priceToY(startY, chartHeight, chart->currentPriceMin, chart->currentPriceMax);
    float x2 = chart->timestampToX(endX);
    float y2 = chart->priceToY(endY, chartHeight, chart->currentPriceMin, chart->currentPriceMax);

    bool xVisible = (0 <= x1 && x1 <= chartWidth) || (0 <= x2 && x2 <= chartWidth);
    bool yVisible = (bottomRectHeight <= y1 && y1 <= chartHeight) || (bottomRectHeight <= y2 && y2 <= chartHeight);

    if (xVisible && yVisible) {
        std::vector<Vertex> vertices = {
            {x1, y2}, // Bottom-left
            {x1, y1}, // Top-left
            {x2, y1}, // Top-right
            {x2, y2} // Bottom-right
        };
        chart->renderer->renderPolygon(vertices, fillColor, thickness, color);
        if (isHighlighted) {
            chart->renderer->renderCircle(x1, y1, CIRCLE_RADIUS, color);
            chart->renderer->renderCircle(x2, y1, CIRCLE_RADIUS, color);
            chart->renderer->renderCircle(x2, y2, CIRCLE_RADIUS, color);
            chart->renderer->renderCircle(x1, y2, CIRCLE_RADIUS, color);
        }
    }
}

bool Rectangle::hitTest(float x, float y, BaseChart* chart, int& pointIndex)
{
    int chartHeight = chart->height();

    float x1 = chart->timestampToX(startX);
    float y1 = chart->priceToY(startY, chartHeight, chart->currentPriceMin, chart->currentPriceMax);
    float x2 = chart->timestampToX(endX);
    float y2 = chart->priceToY(endY, chartHeight, chart->currentPriceMin, chart->currentPriceMax);

    float left = std::min(x1, x2);
    float right = std::max(x1, x2);
    float top = std::max(y1, y2);
    float bottom = std::min(y1, y2);

    std::vector<Vertex> corners = 
    {
        {left, top},    
        {right, top},   
        {right, bottom},
        {left, bottom}  
    };

    // Check distance to each corner
    for (int i = 0; i < 4; ++i) {
        float dist = std::sqrt(std::pow(x - corners[i].x, 2) + std::pow(y - corners[i].y, 2));
        if (dist <= CIRCLE_RADIUS) 
        {
            pointIndex = i; // Set to corner index (0, 1, 2, or 3)
			//std::cout << "Rectangle::hitTest pointIndex: " << pointIndex << std::endl;
            return true;
        }
    }

    // Check distance to each edge
    std::vector<std::pair<Vertex, Vertex>> edges = {
        {{left, top}, {right, top}},     // Top edge
        {{right, top}, {right, bottom}}, // Right edge
        {{right, bottom}, {left, bottom}}, // Bottom edge
        {{left, bottom}, {left, top}}    // Left edge
    };

    float minDistToLine = std::numeric_limits<float>::max();
    for (const auto& edge : edges) {
        float x1 = edge.first.x, y1 = edge.first.y;
        float x2 = edge.second.x, y2 = edge.second.y;

        // Skip degenerate edges
        if (x1 == x2 && y1 == y2) continue;

        // Project cursor onto the line segment
        float t = ((x - x1) * (x2 - x1) + (y - y1) * (y2 - y1)) /
            (std::pow(x2 - x1, 2) + std::pow(y2 - y1, 2));

        t = std::max(0.0f, std::min(1.0f, t)); // Clamp to [0, 1] for segment (imp) 

        float projX = x1 + t * (x2 - x1);
        float projY = y1 + t * (y2 - y1);
        float distToLine = std::sqrt(std::pow(x - projX, 2) + std::pow(y - projY, 2));

        minDistToLine = std::min(minDistToLine, distToLine);
    }

    if (minDistToLine <= SELECTION_THRESHOLD) {
        pointIndex = -1;
        //std::cout << "Rectangle::hitTest pointIndex: " << pointIndex << std::endl;
        return true;
    }

    if (isHighlighted == 2)
    {
        if (left < x && x < right && bottom < y && y < top) // cursor present inside rectangle
        {
            pointIndex = -1;
            //std::cout << " in rect" << pointIndex << std::endl;
            return true;
        }
    }

    return false;
}

void Rectangle::startDrag(int pointIndex, double cursorChartX, double cursorChartY)
{
	dragPointIndex = pointIndex;
	//std::cout << "Rectangle::startDrag pointIndex: " << pointIndex << std::endl;
    if (dragPointIndex == -1) 
    {
        initialStartX = startX;
        initialStartY = startY;
        initialEndX = endX;
        initialEndY = endY;
        initialCursorX = cursorChartX;
        initialCursorY = cursorChartY;
	}

    double left = std::min(startX, endX);
    double right = std::max(startX, endX);
    double top = std::max(startY, endY);
    double bottom = std::min(startY, endY);

    if (dragPointIndex == 0) // Top-left
    {
        if (left == startX) dragX = &startX; else dragX = &endX;
        if (top == startY) dragY = &startY; else dragY = &endY;
    }
    else if (dragPointIndex == 1) // Top-right
    {
        if (right == startX) dragX = &startX; else dragX = &endX;
        if (top == startY) dragY = &startY; else dragY = &endY;
    }
    else if (dragPointIndex == 2) // Bottom-right
    {
        if (right == startX) dragX = &startX; else dragX = &endX;
        if (bottom == startY) dragY = &startY; else dragY = &endY;
    }
    else if (dragPointIndex == 3) // Bottom-left
    {
        if (left == startX) dragX = &startX; else dragX = &endX;
        if (bottom == startY) dragY = &startY; else dragY = &endY;
    }
}

void Rectangle::dragTo(double cursorChartX, double cursorChartY)
{
    if (dragPointIndex != -1)
    {
        *dragX = cursorChartX; *dragY = cursorChartY;
    }
    else
    {        
        double dX = cursorChartX - initialCursorX;
        double dY = cursorChartY - initialCursorY;

        startX = initialStartX + dX;
        startY = initialStartY + dY;
        endX = initialEndX + dX;
        endY = initialEndY + dY;
    }
}

void Rectangle::endDrag()
{
	dragPointIndex = -1;
}

void Rectangle::addVertex(int pointIndex, double timestamp, double price)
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