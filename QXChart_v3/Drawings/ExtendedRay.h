#pragma once

#include "Drawing.h"
#include "TrendLine.h"

class BaseChart;

class ExtendedRay : public TrendLine
{
public:
	ExtendedRay(double startTimestamp, double startPrice, double endTimestamp, double endPrice,
		glm::vec4 color = { 1, 1, 1, 1 }, unsigned int thickness = 3)
		: TrendLine(startTimestamp, startPrice, endTimestamp, endPrice, color, thickness) {}

	void render(BaseChart* chart) override;
	bool hitTest(float x, float y, BaseChart* chart, int& pointIndex) override;
};