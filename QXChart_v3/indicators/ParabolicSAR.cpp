#include "ParabolicSAR.h"
#include "../BaseChart.h"

#include <iostream>

ParabolicSAR::ParabolicSAR(
    BaseChart* chart,
    float accelerationStep, float accelerationMax, float lookBackMultiplier,
    float thickness, uint8_t calcType, glm::vec4 color, uint8_t enabledComponents
) : accelerationStep(accelerationStep), accelerationMax(accelerationMax), lookBackMultiplier(lookBackMultiplier),
    thickness(thickness), color(color), enabledComponents(enabledComponents),
    drawStartIdx(-1), minRequiredCandles(-1)
{
    name = "ParabolicSAR";
    this->chart = chart;
    setCalcType(calcType);
}

void ParabolicSAR::currentFrameCalculate()
{
    const double options[] = { accelerationStep, accelerationMax };
    int minRequiredCandles = ti_psar_start(options);
	int minRequiredCandlesWithLookback = minRequiredCandles + (lookBackMultiplier * 20);
    drawStartIdx = std::max(minRequiredCandlesWithLookback, chart->currentState.startIdx);
    if (drawStartIdx > chart->currentState.endIdx) return;

    sar.clear();

    std::vector<double> highPrices, lowPrices;
    highPrices.reserve(chart->currentState.endIdx - (drawStartIdx - minRequiredCandlesWithLookback) + 1);
    lowPrices.reserve(chart->currentState.endIdx - (drawStartIdx - minRequiredCandlesWithLookback) + 1);
    for (auto it = chart->data.begin() + (drawStartIdx - minRequiredCandlesWithLookback); 
        it <= chart->data.begin() + chart->currentState.endIdx; ++it)
    {
        highPrices.push_back(it->high);
        lowPrices.push_back(it->low);
    }

    sar.resize(highPrices.size() - minRequiredCandles);
    const double* inputs[] = { highPrices.data(), lowPrices.data() };
    double* outputs[] = { sar.data() };
    ti_psar(highPrices.size(), inputs, options, outputs);
}

void ParabolicSAR::calculateAll()
{
    const double options[] = { accelerationStep, accelerationMax };
    minRequiredCandles = ti_psar_start(options);
    if (chart->data.size() <= minRequiredCandles) return;

    sar.clear();

    std::vector<double> highPrices, lowPrices;
    highPrices.reserve(chart->data.size());
    lowPrices.reserve(chart->data.size());
    for (size_t i = 0; i < chart->data.size(); ++i)
    {
        highPrices.push_back(chart->data[i].high);
        lowPrices.push_back(chart->data[i].low);
    }

    sar.resize(highPrices.size() - minRequiredCandles);
    const double* inputs[] = { highPrices.data(), lowPrices.data() };
    double* outputs[] = { sar.data() };
    ti_psar(highPrices.size(), inputs, options, outputs);
}

void ParabolicSAR::currentFrameCalcRender()
{
    currentFrameCalculate();
    if (sar.empty()) return;

    std::vector<Vertex> vertices;
    vertices.reserve(sar.size());

    int bandValStartIdx = lookBackMultiplier * 20;
    for (int i = bandValStartIdx; i < sar.size(); ++i)
    {
        float x = chart->calcLocalCandleLeftFromIdx(drawStartIdx) + chart->currentState.candleWidth / 2;
        float y = chart->priceToY(sar[i], chart->height(), chart->currentPriceMin, chart->currentPriceMax);
        vertices.push_back({ x,y });
        drawStartIdx++;
    }

    if (enabled(DOTS))
        chart->renderer->renderPoints(vertices, color, thickness);
}

void ParabolicSAR::calcAllRender()
{
    drawStartIdx = std::max(minRequiredCandles, chart->currentState.startIdx);
    if (drawStartIdx > chart->currentState.endIdx) return;

    std::vector<Vertex> vertices;
    vertices.resize(chart->currentState.endIdx - drawStartIdx);
    float xStart = chart->calcLocalCandleLeftFromIdx(drawStartIdx) + chart->currentState.candleWidth / 2;

    for (size_t j = drawStartIdx; j < chart->currentState.endIdx; ++j)
    {
        float y = chart->priceToY(sar[j - minRequiredCandles], chart->height(), chart->currentPriceMin, chart->currentPriceMax);
        vertices[j - drawStartIdx] = { xStart, y };
        xStart += chart->currentState.totWidth;
    }

    if (enabled(DOTS))
        chart->renderer->renderPoints(vertices, color, thickness);
}

void ParabolicSAR::setAccelerationStep(float step)
{
    this->accelerationStep = step;
    if (calcType == calcAll)
        calculateAll();
}

float ParabolicSAR::getAccelerationStep()
{
    return accelerationStep;
}

void ParabolicSAR::setAccelerationMax(float max)
{
    this->accelerationMax = max;
    if (calcType == calcAll)
        calculateAll();
}

float ParabolicSAR::getAccelerationMax()
{
    return accelerationMax;
}

void ParabolicSAR::setThickness(float thickness)
{
    this->thickness = thickness;
}

float ParabolicSAR::getThickness()
{
    return thickness;
}

void ParabolicSAR::setColor(glm::vec4 color)
{
    this->color = color;
}

glm::vec4 ParabolicSAR::getColor()
{
    return color;
}

void ParabolicSAR::enable(bool enable, uint8_t component)
{
    if (enable)
    {
        if (component & DOTS)
            enabledComponents |= DOTS;
    }
    else
    {
        if (component & DOTS)
            enabledComponents &= ~DOTS;
    }
}

bool ParabolicSAR::enabled(uint8_t component)
{
    return (enabledComponents & component) != 0;
}