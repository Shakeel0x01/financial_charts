#include "BollingerBands.h"
#include "../BaseChart.h"

#include <iostream>

BollingerBands::BollingerBands(
    BaseChart* chart, uint16_t period, float stdDev, float thickness, uint8_t calcType,
    glm::vec4 upperBandColor, glm::vec4 middleBandColor, glm::vec4 lowerBandColor, glm::vec4 backgroundColor,
    uint8_t enabledComponents
) : period(period), stdDev(stdDev), upperBandThickness(thickness), middleBandThickness(thickness), lowerBandThickness(thickness),
    upperBandColor(upperBandColor), middleBandColor(middleBandColor), lowerBandColor(lowerBandColor), backgroundColor(backgroundColor),
    enabledComponents(enabledComponents), drawStartIdx(-1), minRequiredCandles(-1)
{
    this->chart = chart;
    this->calcType = calcType;
    setCalcType(calcType);
    name = "Bollinger Bands";
}

void BollingerBands::currentFrameCalculate()
{
    std::cout << "CFC\n";
    const double options[] = { period, stdDev };
    minRequiredCandles = ti_bbands_start(options);
    drawStartIdx = std::max((int)minRequiredCandles, chart->currentState.startIdx);
    if (minRequiredCandles > chart->currentState.endIdx) return;

    upperBand.clear(); middleBand.clear(); lowerBand.clear();

    std::vector<double> closePrices;
    closePrices.reserve(chart->currentState.endIdx - (drawStartIdx - minRequiredCandles) + 1);
    for (auto it = chart->data.begin() + (drawStartIdx - minRequiredCandles); it < chart->data.begin() + chart->currentState.endIdx; ++it)
        closePrices.push_back(it->close);

    upperBand.resize(closePrices.size() - minRequiredCandles);
    middleBand.resize(closePrices.size() - minRequiredCandles);
    lowerBand.resize(closePrices.size() - minRequiredCandles);

    const double* inputs[1] = { closePrices.data() };
    double* outputs[3] = { lowerBand.data(), middleBand.data(), upperBand.data() };
    ti_bbands(closePrices.size(), inputs, options, outputs);
}

void BollingerBands::calculateAll()
{
    const double options[] = { period, stdDev };
    minRequiredCandles = ti_bbands_start(options);
    if (chart->data.size() <= minRequiredCandles) return;

    upperBand.clear(); middleBand.clear(); lowerBand.clear();

    std::vector<double> closePrices(chart->data.size());
    for (size_t i = 0; i < chart->data.size(); ++i)
        closePrices[i] = chart->data[i].close;


    upperBand.resize(closePrices.size() - minRequiredCandles);
    middleBand.resize(closePrices.size() - minRequiredCandles);
    lowerBand.resize(closePrices.size() - minRequiredCandles);

    const double* inputs[1] = { closePrices.data() };
    double* outputs[3] = { lowerBand.data(), middleBand.data(), upperBand.data() };
    ti_bbands(closePrices.size(), inputs, options, outputs);
}

void BollingerBands::currentFrameCalcRender()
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

void BollingerBands::calcAllRender()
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

std::vector<Vertex> BollingerBands::calculateLineVertices(std::vector<double>& band)
{
    std::vector<Vertex> vertices;
    vertices.reserve(band.size());
    float xStart = chart->calcLocalCandleLeftFromIdx(drawStartIdx) + chart->currentState.candleWidth / 2;
    for (size_t j = 0; j < band.size(); ++j)
    {
        float y = chart->priceToY(band[j], chart->height(), chart->currentPriceMin, chart->currentPriceMax);
        vertices.push_back({ xStart + (j * chart->currentState.totWidth), y });
    }
    return vertices;
}

std::vector<Vertex> BollingerBands::calculateBackgroundVertices(std::vector<Vertex>& lowerBand, std::vector<Vertex>& upperBand)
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

void BollingerBands::setPeriod(uint16_t period)
{
    this->period = period;
    if (calcType == calcAll) calculateAll();
}

uint16_t BollingerBands::getPeriod()
{
    return period;
}

void BollingerBands::setStdDev(float stdDev)
{
    this->stdDev = stdDev;
    if (calcType == calcAll) calculateAll();
}

float BollingerBands::getStdDev()
{
    return stdDev;
}

void BollingerBands::setThickness(float thickness, uint8_t component)
{
    if (component & UPPER_BAND)
        this->upperBandThickness = thickness;
    if (component & MIDDLE_BAND)
        this->middleBandThickness = thickness;
    if (component & LOWER_BAND)
        this->lowerBandThickness = thickness;
}

uint8_t BollingerBands::getThickness(uint8_t component)
{
    if (component & UPPER_BAND)
        return upperBandThickness;
    if (component & MIDDLE_BAND)
        return middleBandThickness;
    if (component & LOWER_BAND)
        return lowerBandThickness;
    return 0;
}

void BollingerBands::setThickness(uint16_t thickness)
{
    this->upperBandThickness = thickness;
    this->middleBandThickness = thickness;
    this->lowerBandThickness = thickness;
}

void BollingerBands::setColor(glm::vec4 color, uint8_t component)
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

glm::vec4 BollingerBands::getColor(uint8_t component)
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

void BollingerBands::setColor(glm::vec4 upperBandColor, glm::vec4 middleBandColor, glm::vec4 lowerBandColor, glm::vec4 backgroundColor)
{
    this->upperBandColor = upperBandColor;
    this->middleBandColor = middleBandColor;
    this->lowerBandColor = lowerBandColor;
    this->backgroundColor = backgroundColor;
}

void BollingerBands::enable(bool enable, uint8_t component)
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

bool BollingerBands::enabled(uint8_t component)
{
    return (enabledComponents & component) != 0;
}