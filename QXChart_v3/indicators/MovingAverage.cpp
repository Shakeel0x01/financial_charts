#include "MovingAverage.h"
#include "../BaseChart.h"

#include <iostream>

MovingAverage::MovingAverage(
	BaseChart* chart, int period, uint8_t lookBackMultiplier, 
	uint8_t type, glm::vec4 color, float thickness, uint8_t calcType
) : period(period), lookBackMultiplier(lookBackMultiplier), drawStartIdx(-1),
	type(type), color(color), thickness(thickness), minRequiredCandles(-1)
{
	name = "Moving Average";
	this->chart = chart;
	setCalcType(calcType);
	setType(type);
}

void MovingAverage::currentFrameCalculate()
{
	const double options[] = { period };
	int minRequiredCandles = maStartFunc(options);
	int minRequiredCandlesWithLookBack = minRequiredCandles + (lookBackMultiplier * period);
	drawStartIdx = std::max(minRequiredCandlesWithLookBack, chart->currentState.startIdx);
	if (drawStartIdx > chart->currentState.endIdx) return;

	maValues.clear();

	std::vector<double> closePrices;
	closePrices.reserve(chart->currentState.endIdx - (drawStartIdx - minRequiredCandlesWithLookBack) + 1);
	for (auto it = chart->data.begin() + (drawStartIdx - minRequiredCandlesWithLookBack); 
		 it < chart->data.begin() + chart->currentState.endIdx; ++it)
		closePrices.push_back(it->close);

	maValues.resize(closePrices.size() - minRequiredCandles);
	const double* inputs[1] = { closePrices.data() };
	double* outputs[1] = { maValues.data() };
	maFunc(closePrices.size(), inputs, options, outputs);
}

void MovingAverage::calculateAll()
{
	const double options[] = { period };
	minRequiredCandles = maStartFunc(options);
	if (chart->data.size() <= minRequiredCandles) return;

	maValues.clear();

	std::vector<double> closePrices(chart->data.size());
	for (size_t i = 0; i < chart->data.size(); i++)
		closePrices[i] = chart->data[i].close;

	maValues.resize(closePrices.size() - minRequiredCandles);
	const double* inputs[1] = { closePrices.data() };
	double* outputs[1] = { maValues.data() };
	maFunc(closePrices.size(), inputs, options, outputs);
}

void MovingAverage::currentFrameCalcRender()
{
	currentFrameCalculate();
	if (maValues.empty()) return;

	std::vector<Vertex> vertices;
	vertices.reserve(maValues.size());

	int bandValStartIdx = lookBackMultiplier * period;
	for (int i = bandValStartIdx; i < maValues.size(); ++i)
	{
		float x = chart->calcLocalCandleLeftFromIdx(drawStartIdx) + chart->currentState.candleWidth / 2;
		float y = chart->priceToY(maValues[i], chart->height(), chart->currentPriceMin, chart->currentPriceMax);
		vertices.push_back({ x,y });
		drawStartIdx++;
	}

	chart->renderer->renderLineStrip(vertices, color, thickness);
}

void MovingAverage::calcAllRender()
{
	drawStartIdx = std::max(minRequiredCandles, chart->currentState.startIdx);
	if (drawStartIdx > chart->currentState.endIdx) return;

	std::vector<Vertex> vertices;
	vertices.resize(chart->currentState.endIdx - drawStartIdx);
	for (size_t i = drawStartIdx; i < chart->currentState.endIdx; ++i)
	{
		float x = chart->calcLocalCandleLeftFromIdx(i) + chart->currentState.candleWidth / 2;
		float y = chart->priceToY(maValues[i - minRequiredCandles], chart->height(), chart->currentPriceMin, chart->currentPriceMax);
		vertices[i - drawStartIdx] = { x, y };
	}
	chart->renderer->renderLineStrip(vertices, color, thickness);
}

void MovingAverage::setPeriod(int newPeriod)
{
	period = newPeriod;
	if (calcType == Indicator::calcAll)
		calculateAll();
}

int MovingAverage::getPeriod()
{
	return period;
}

void MovingAverage::setType(uint8_t type) {
	static const std::unordered_map<uint8_t, std::pair<ti_indicator_start_function, ti_indicator_function>> maFuncs = {
		{SMA , {ti_sma_start , ti_sma}},
		{EMA , {ti_ema_start , ti_ema}},
		{WMA , {ti_wma_start , ti_wma}},
		{DEMA, {ti_dema_start, ti_dema}},
		{TEMA, {ti_tema_start, ti_tema}}
	};

	this->type = type;
	if (auto it = maFuncs.find(type); it != maFuncs.end()) 
	{
		maStartFunc = it->second.first;
		maFunc = it->second.second;
	}

	if (calcType == Indicator::calcAll)
		calculateAll();
}

uint8_t MovingAverage::getType()
{
	return type;
}

void MovingAverage::setColor(glm::vec4 color)
{
	this->color = color;
}

glm::vec4 MovingAverage::getColor()
{
	return color;
}

void MovingAverage::setThickness(uint16_t thickness)
{
	this->thickness = thickness;
}

uint16_t MovingAverage::getThickness()
{
	return thickness;
}
