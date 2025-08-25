#include "KeltnerChannel.h"
#include "../BaseChart.h"

#include <iostream>

KeltnerChannel::KeltnerChannel(
    BaseChart* chart,
    uint16_t period, uint16_t atrPeriod, float multiplier,
    float lookBackMultiplier, float thickness,
    uint8_t calcType,
    glm::vec4 upperBandColor, glm::vec4 middleBandColor, glm::vec4 lowerBandColor, glm::vec4 backgroundColor,
    uint8_t enabledComponents
) : period(period), atrPeriod(atrPeriod), multiplier(multiplier), lookBackMultiplier(lookBackMultiplier),
    upperBandThickness(thickness), middleBandThickness(thickness), lowerBandThickness(thickness),
    upperBandColor(upperBandColor), middleBandColor(middleBandColor), lowerBandColor(lowerBandColor), backgroundColor(backgroundColor),
    enabledComponents(enabledComponents), drawStartIdx(-1), minRequiredCandles(-1)
{
    name = "Keltner Channel";
    this->chart = chart;
    setCalcType(calcType);
}

void KeltnerChannel::currentFrameCalculate()
{
    const double options[] = { period, atrPeriod, multiplier };
    int minRequiredCandles = extras::ti_keltner_channel_start(options) + (lookBackMultiplier * atrPeriod);
    drawStartIdx = std::max((int)minRequiredCandles, chart->currentState.startIdx);
    if (drawStartIdx > chart->currentState.endIdx) return;

    upperBand.clear(); middleBand.clear(); lowerBand.clear();

    std::vector<double> highPrices, lowPrices, closePrices;
    highPrices.reserve(chart->currentState.endIdx - (drawStartIdx - minRequiredCandles) + 1);
    lowPrices.reserve(chart->currentState.endIdx - (drawStartIdx - minRequiredCandles) + 1);
    closePrices.reserve(chart->currentState.endIdx - (drawStartIdx - minRequiredCandles) + 1);
    for (auto it = chart->data.begin() + drawStartIdx - minRequiredCandles; it < chart->data.begin() + chart->currentState.endIdx; ++it)
    {
        highPrices.push_back(it->high);
        lowPrices.push_back(it->low);
        closePrices.push_back(it->close);
    }

    upperBand.resize(highPrices.size() - atrPeriod + 1);
    middleBand.resize(closePrices.size() - atrPeriod + 1);
    lowerBand.resize(lowPrices.size() - atrPeriod + 1);

    const double* inputs[3] = { highPrices.data(), lowPrices.data(), closePrices.data() };
    double* outputs[3] = { upperBand.data(), middleBand.data(), lowerBand.data() };
    extras::ti_keltner_channel(highPrices.size(), inputs, options, outputs);
}

void KeltnerChannel::calculateAll()
{
    const double options[] = { period, atrPeriod, multiplier };
    minRequiredCandles = extras::ti_keltner_channel_start(options);
    if (chart->data.size() <= minRequiredCandles) return;

    upperBand.clear(); middleBand.clear(); lowerBand.clear();

	std::vector<double> highPrices, lowPrices, closePrices;
	highPrices.reserve(chart->data.size());
	lowPrices.reserve(chart->data.size());
	closePrices.reserve(chart->data.size());
    for (size_t i = 0; i < chart->data.size(); ++i)
    {
        highPrices.push_back(chart->data[i].high);
        lowPrices.push_back(chart->data[i].low);
        closePrices.push_back(chart->data[i].close);
    }

    upperBand.resize(highPrices.size() - minRequiredCandles);
    middleBand.resize(closePrices.size() - minRequiredCandles);
    lowerBand.resize(lowPrices.size() - minRequiredCandles);

    const double* inputs[3] = { highPrices.data(), lowPrices.data(), closePrices.data() };
    double* outputs[3] = { upperBand.data(), middleBand.data(), lowerBand.data() };
    extras::ti_keltner_channel(highPrices.size(), inputs, options, outputs);
}

void KeltnerChannel::currentFrameCalcRender()
{
    currentFrameCalculate();
    if (upperBand.empty()) return;

    std::vector<Vertex> upperBandVertices = calculateLineVertices(upperBand);
    std::vector<Vertex> middleBandVertices = calculateLineVertices(middleBand);
    std::vector<Vertex> lowerBandVertices = calculateLineVertices(lowerBand);
    std::vector<Vertex> backgroundVertices = calculateBackgroundVertices(lowerBandVertices, upperBandVertices);

    if (enabled(UPPER_BAND))
        chart->renderer->renderLineStrip(upperBandVertices, upperBandColor, upperBandThickness);
    if (enabled(MIDDLE_BAND))
        chart->renderer->renderLineStrip(middleBandVertices, middleBandColor, middleBandThickness);
    if (enabled(LOWER_BAND))
        chart->renderer->renderLineStrip(lowerBandVertices, lowerBandColor, lowerBandThickness);
    if (enabled(BACKGROUND))
        chart->renderer->renderInterConnectedRects(backgroundVertices, backgroundColor);
}

void KeltnerChannel::calcAllRender()
{
    drawStartIdx = std::max((int)minRequiredCandles, chart->currentState.startIdx);
    if (drawStartIdx > chart->currentState.endIdx) return;

    std::vector<Vertex> lowerBandVertices, middleBandVertices, upperBandVertices;
    lowerBandVertices.resize(chart->currentState.endIdx - drawStartIdx);
    middleBandVertices.resize(chart->currentState.endIdx - drawStartIdx);
    upperBandVertices.resize(chart->currentState.endIdx - drawStartIdx);

    float xStart = chart->calcLocalCandleLeftFromIdx(drawStartIdx) + chart->currentState.candleWidth / 2;

    for (size_t j = drawStartIdx; j < chart->currentState.endIdx; ++j)
    {
        float y1 = chart->priceToY(lowerBand[j - minRequiredCandles], chart->height(), chart->currentPriceMin, chart->currentPriceMax);
        float y2 = chart->priceToY(middleBand[j - minRequiredCandles], chart->height(), chart->currentPriceMin, chart->currentPriceMax);
        float y3 = chart->priceToY(upperBand[j - minRequiredCandles], chart->height(), chart->currentPriceMin, chart->currentPriceMax);

        lowerBandVertices[j - drawStartIdx] = { xStart, y1 };
        middleBandVertices[j - drawStartIdx] = { xStart, y2 };
        upperBandVertices[j - drawStartIdx] = { xStart, y3 };

        xStart += chart->currentState.totWidth;
    }

    if (enabled(UPPER_BAND))
        chart->renderer->renderLineStrip(upperBandVertices, upperBandColor, upperBandThickness);
    if (enabled(MIDDLE_BAND))
        chart->renderer->renderLineStrip(middleBandVertices, middleBandColor, middleBandThickness);
    if (enabled(LOWER_BAND))
        chart->renderer->renderLineStrip(lowerBandVertices, lowerBandColor, lowerBandThickness);
    if (enabled(BACKGROUND))
    {
        std::vector<Vertex> backgroundVertices = calculateBackgroundVertices(lowerBandVertices, upperBandVertices);
        chart->renderer->renderInterConnectedRects(backgroundVertices, backgroundColor);
    }
}

std::vector<Vertex> KeltnerChannel::calculateLineVertices(std::vector<double>& band)
{
    std::vector<Vertex> vertices;
    vertices.reserve(band.size());
    float xStart = chart->calcLocalCandleLeftFromIdx(drawStartIdx) + chart->currentState.candleWidth / 2;
    size_t bandValStartIdx = lookBackMultiplier * atrPeriod;
    for (size_t j = bandValStartIdx; j < band.size(); ++j)
    {
        float y = chart->priceToY(band[j], chart->height(), chart->currentPriceMin, chart->currentPriceMax);
        vertices.push_back({ xStart + ((j - bandValStartIdx) * chart->currentState.totWidth), y });
    }
    return vertices;
}

std::vector<Vertex> KeltnerChannel::calculateBackgroundVertices(std::vector<Vertex>& lowerBand, std::vector<Vertex>& upperBand)
{
    std::vector<Vertex> vertices;
    vertices.reserve(lowerBand.size() * 2);
    float xStart = chart->calcLocalCandleLeftFromIdx(drawStartIdx) + chart->currentState.candleWidth / 2;
    for (size_t i = 0; i < lowerBand.size(); ++i)
    {
        float x = xStart + (i * chart->currentState.totWidth);
        vertices.push_back({ x, lowerBand[i].y });
        vertices.push_back({ x, upperBand[i].y });
    }
    return vertices;
}

void KeltnerChannel::setPeriod(uint16_t period)
{
    this->period = period;
    if (calcType == calcAll)
        calculateAll();
}

uint16_t KeltnerChannel::getPeriod()
{
    return period;
}

void KeltnerChannel::setAtrPeriod(uint16_t atrPeriod)
{
    this->atrPeriod = atrPeriod;
    if (calcType == calcAll)
        calculateAll();
}

uint16_t KeltnerChannel::getAtrPeriod()
{
    return atrPeriod;
}

void KeltnerChannel::setMultiplier(float multiplier)
{
    this->multiplier = multiplier;
    if (calcType == calcAll)
        calculateAll();
}

float KeltnerChannel::getMultiplier()
{
    return multiplier;
}

void KeltnerChannel::setThickness(float thickness, uint8_t component)
{
    if (component & UPPER_BAND)
        this->upperBandThickness = thickness;
    if (component & MIDDLE_BAND)
        this->middleBandThickness = thickness;
    if (component & LOWER_BAND)
        this->lowerBandThickness = thickness;
}

float KeltnerChannel::getThickness(uint8_t component)
{
    if (component & UPPER_BAND)
        return upperBandThickness;
    if (component & MIDDLE_BAND)
        return middleBandThickness;
    if (component & LOWER_BAND)
        return lowerBandThickness;
    return 0;
}

void KeltnerChannel::setThickness(float thickness)
{
    this->upperBandThickness = thickness;
    this->middleBandThickness = thickness;
    this->lowerBandThickness = thickness;
}

void KeltnerChannel::setColor(glm::vec4 color, uint8_t component)
{
    if (component & UPPER_BAND)
        this->upperBandColor = color;
    if (component & MIDDLE_BAND)
        this->middleBandColor = color;
    if (component & LOWER_BAND)
        this->lowerBandColor = color;
    if (component & BACKGROUND)
        this->backgroundColor = color;
}

glm::vec4 KeltnerChannel::getColor(uint8_t component)
{
    if (component & UPPER_BAND)
        return upperBandColor;
    if (component & MIDDLE_BAND)
        return middleBandColor;
    if (component & LOWER_BAND)
        return lowerBandColor;
    if (component & BACKGROUND)
        return backgroundColor;
    return glm::vec4();
}

void KeltnerChannel::setColor(glm::vec4 upperBandColor, glm::vec4 middleBandColor, glm::vec4 lowerBandColor, glm::vec4 backgroundColor)
{
    this->upperBandColor = upperBandColor;
    this->middleBandColor = middleBandColor;
    this->lowerBandColor = lowerBandColor;
    this->backgroundColor = backgroundColor;
}

void KeltnerChannel::enable(bool enable, uint8_t component)
{
    if (enable)
    {
        if (component & UPPER_BAND)
            enabledComponents |= UPPER_BAND;
        if (component & MIDDLE_BAND)
            enabledComponents |= MIDDLE_BAND;
        if (component & LOWER_BAND)
            enabledComponents |= LOWER_BAND;
        if (component & BACKGROUND)
            enabledComponents |= BACKGROUND;
    }
    else
    {
        if (component & UPPER_BAND)
            enabledComponents &= ~UPPER_BAND;
        if (component & MIDDLE_BAND)
            enabledComponents &= ~MIDDLE_BAND;
        if (component & LOWER_BAND)
            enabledComponents &= ~LOWER_BAND;
        if (component & BACKGROUND)
            enabledComponents &= ~BACKGROUND;
    }
}

bool KeltnerChannel::enabled(uint8_t component)
{
    return (enabledComponents & component) != 0;
}