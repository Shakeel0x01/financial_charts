#include "ExtendedRay.h"
#include "../BaseChart.h"

void ExtendedRay::render(BaseChart* chart)
{
    // Used Liang-Barsky algorithm to clip the ray
    // ref:https://www.youtube.com/watch?v=fneoVtZx9iA

    size_t chartWidth = chart->width();
    size_t chartHeight = chart->height();
    float bottomRectHeight = chart->bottomRectHeight;

    float x1 = chart->timestampToX(startX);
    float y1 = chart->priceToY(startY, chartHeight, chart->currentPriceMin, chart->currentPriceMax);
    float x2 = chart->timestampToX(endX);
    float y2 = chart->priceToY(endY, chartHeight, chart->currentPriceMin, chart->currentPriceMax);

    float dx = x2 - x1;
    float dy = y2 - y1;

    // Liang-Barsky clipping
    float p[4] = { -dx, dx, -dy, dy };
    float q[4] = { x1, chartWidth - x1, y1 - bottomRectHeight, chartHeight - y1 };
    float t_enter = 0.0f;
    float t_leave = std::numeric_limits<float>::infinity();

    for (int i = 0; i < 4; i++) {
        if (p[i] == 0) {
            if (q[i] < 0) return; // Ray is outside and parallel to boundary
        }
        else {
            float t = q[i] / p[i];
            if (p[i] < 0) {
                t_enter = std::max(t_enter, t); // t1 from video
            }
            else {
				t_leave = std::min(t_leave, t); // t2 from video
            }
        }
    }
    //printf("t1: %f, t2: %f\n", t_enter, t_leave);
    if (t_enter >= t_leave || t_leave < 0) return; // No intersection with chart

    // Compute visible segment
    float t_start = std::max(t_enter, 0.0f);
    float t_end = t_leave;
    float startX = x1 + t_start * dx;
    float startY = y1 + t_start * dy;
    float endX = x1 + t_end * dx;
    float endY = y1 + t_end * dy;

    // Clamp for stability
    startX = std::max(0.0f, std::min((float)chartWidth, startX));
    startY = std::max(bottomRectHeight, std::min((float)chartHeight, startY));
    endX = std::max(0.0f, std::min((float)chartWidth, endX));
    endY = std::max(bottomRectHeight, std::min((float)chartHeight, endY));

    std::vector<Vertex> vertices = { {startX, startY}, {endX, endY} };
    chart->renderer->renderLineStrip(vertices, color, thickness);
    if (isHighlighted) {
        if (x1 >= 0 && x1 <= chartWidth && y1 >= bottomRectHeight && y1 <= chartHeight) {
            chart->renderer->renderCircle(x1, y1, CIRCLE_RADIUS, color);
        }
        if (x2 >= 0 && x2 <= chartWidth && y2 >= bottomRectHeight && y2 <= chartHeight) {
            chart->renderer->renderCircle(x2, y2, CIRCLE_RADIUS, color);
        }
    }
}

bool ExtendedRay::hitTest(float x, float y, BaseChart* chart, int& pointIndex)
{
    int chartHeight = chart->height();
    float x1 = chart->timestampToX(startX);
    float y1 = chart->priceToY(startY, chartHeight, chart->currentPriceMin, chart->currentPriceMax);
    float x2 = chart->timestampToX(endX);
    float y2 = chart->priceToY(endY, chartHeight, chart->currentPriceMin, chart->currentPriceMax);

    float distStart = std::sqrt(std::pow(x - x1, 2) + std::pow(y - y1, 2));
    float distEnd = std::sqrt(std::pow(x - x2, 2) + std::pow(y - y2, 2));
    float distToRay = std::numeric_limits<float>::max();

    float dx = x2 - x1;
    float dy = y2 - y1;
    float denominator = std::pow(dx, 2) + std::pow(dy, 2);

    if (denominator > 0) 
    {
        float t = ((x - x1) * dx + (y - y1) * dy) / denominator;
		t = std::max(0.0f, t); // Ray extends only for t >= 0. This is the only difference from TrendLine::hitTest
        float projX = x1 + t * dx;
        float projY = y1 + t * dy;
        distToRay = std::sqrt(std::pow(x - projX, 2) + std::pow(y - projY, 2));
    }
    else
    {
        distToRay = distStart;
    }

    float minDist = std::min({ distStart, distEnd, distToRay });
    if (minDist <= std::max(CIRCLE_RADIUS, SELECTION_THRESHOLD)) {
        if (distStart <= CIRCLE_RADIUS) {
            pointIndex = 0; // Start point
            return true;
        }
        if (distEnd <= CIRCLE_RADIUS) {
            pointIndex = 1; // End point
            return true;
        }
        if (distToRay <= SELECTION_THRESHOLD) {
            pointIndex = -1; // Ray itself
            return true;
        }
    }

    return false;
}