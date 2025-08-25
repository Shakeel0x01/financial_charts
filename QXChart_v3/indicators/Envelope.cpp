#include "Envelope.h"
#include "../BaseChart.h"

#include <iostream>

Envelope::Envelope(
    BaseChart* chart,
    int period, float deviation, uint8_t lookBackMultiplier, uint8_t type, float thickness,
    uint8_t calcType,
    glm::vec4 upperBandColor, glm::vec4 middleBandColor, glm::vec4 lowerBandColor, glm::vec4 backgroundColor,
    uint8_t enabledComponents
) : period(period), deviation(deviation), lookBackMultiplier(lookBackMultiplier), type(type),
upperBandThickness(thickness), middleBandThickness(thickness), lowerBandThickness(thickness),
upperBandColor(upperBandColor), middleBandColor(middleBandColor), lowerBandColor(lowerBandColor), backgroundColor(backgroundColor),
enabledComponents(enabledComponents), drawStartIdx(-1), minRequiredCandles(-1)
{
    name = "Envelope";
    this->chart = chart;
    setCalcType(calcType);
    setType(type);
}

void Envelope::currentFrameCalculate()
{
    const double options[] = { period };
    int minRequiredCandles = maStartFunc(options);
    int minRequiredCandlesWithLookBack = minRequiredCandles + (lookBackMultiplier * period);
    drawStartIdx = std::max(minRequiredCandlesWithLookBack, chart->currentState.startIdx);
    if (drawStartIdx > chart->currentState.endIdx) return;

    upperBand.clear();
    middleBand.clear();
    lowerBand.clear();

    std::vector<double> closePrices;
    closePrices.reserve(chart->currentState.endIdx - (drawStartIdx - minRequiredCandlesWithLookBack));
    for (auto it = chart->data.begin() + (drawStartIdx - minRequiredCandlesWithLookBack); it < chart->data.begin() + chart->currentState.endIdx; ++it)
    {
        closePrices.push_back(it->close);
    }

    middleBand.resize(closePrices.size() - minRequiredCandles);
    const double* inputs[] = { closePrices.data() };
    double* outputs[] = { middleBand.data() };
    maFunc(closePrices.size(), inputs, options, outputs);

    // Calculate upper and lower bands
    upperBand.resize(middleBand.size());
    lowerBand.resize(middleBand.size());
    for (size_t i = 0; i < middleBand.size(); ++i)
    {
        upperBand[i] = middleBand[i] * (1.0 + deviation);
        lowerBand[i] = middleBand[i] * (1.0 - deviation);
    }
}

void Envelope::calculateAll()
{
    const double options[] = { period };
    minRequiredCandles = maStartFunc(options);
    if (chart->data.size() <= minRequiredCandles) return;

    upperBand.clear();
    middleBand.clear();
    lowerBand.clear();

    std::vector<double> closePrices;
    closePrices.reserve(chart->data.size());
    for (size_t i = 0; i < chart->data.size(); ++i)
    {
        closePrices.push_back(chart->data[i].close);
    }

    middleBand.resize(closePrices.size() - minRequiredCandles);
    const double* inputs[] = { closePrices.data() };
    double* outputs[] = { middleBand.data() };
    maFunc(closePrices.size(), inputs, options, outputs);

    // Calculate upper and lower bands
    upperBand.resize(middleBand.size());
    lowerBand.resize(middleBand.size());
    for (size_t i = 0; i < middleBand.size(); ++i)
    {
        upperBand[i] = middleBand[i] * (1.0 + deviation);
        lowerBand[i] = middleBand[i] * (1.0 - deviation);
    }
}

void Envelope::currentFrameCalcRender()
{
    currentFrameCalculate();
    if (middleBand.empty()) return;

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

void Envelope::calcAllRender()
{
    drawStartIdx = std::max(minRequiredCandles, chart->currentState.startIdx);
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

std::vector<Vertex> Envelope::calculateLineVertices(std::vector<double>& band)
{
    std::vector<Vertex> vertices;
    vertices.reserve(band.size());
    float xStart = chart->calcLocalCandleLeftFromIdx(drawStartIdx) + chart->currentState.candleWidth / 2;
    int bandValStartIdx = lookBackMultiplier * period;
    for (size_t j = bandValStartIdx; j < band.size(); ++j)
    {
        float y = chart->priceToY(band[j], chart->height(), chart->currentPriceMin, chart->currentPriceMax);
        vertices.push_back({ xStart + ((j - bandValStartIdx) * chart->currentState.totWidth), y });
    }
    return vertices;
}

std::vector<Vertex> Envelope::calculateBackgroundVertices(std::vector<Vertex>& lowerBand, std::vector<Vertex>& upperBand)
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

void Envelope::setPeriod(int period)
{
    this->period = period;
    if (calcType == calcAll)
        calculateAll();
}

int Envelope::getPeriod()
{
    return period;
}

void Envelope::setDeviation(float deviation)
{
    this->deviation = deviation;
    if (calcType == calcAll)
        calculateAll();
}

float Envelope::getDeviation()
{
    return deviation;
}

void Envelope::setLookBackMultiplier(uint8_t multiplier)
{
    this->lookBackMultiplier = multiplier;
    if (calcType == calcAll)
        calculateAll();
}

uint8_t Envelope::getLookBackMultiplier()
{
    return lookBackMultiplier;
}

void Envelope::setType(uint8_t type)
{
    static const std::unordered_map<uint8_t, std::pair<std::function<int(const double*)>, std::function<int(int, const double* const*, const double*, double* const*)>>> maFuncs = {
        {SMA,  {ti_sma_start,  ti_sma}},
        {EMA,  {ti_ema_start,  ti_ema}},
        {WMA,  {ti_wma_start,  ti_wma}},
        {DEMA, {ti_dema_start, ti_dema}},
        {TEMA, {ti_tema_start, ti_tema}}
    };

    this->type = type;
    if (auto it = maFuncs.find(type); it != maFuncs.end())
    {
        maStartFunc = it->second.first;
        maFunc = it->second.second;
    }
    else
    {
        // Default to EMA if type is invalid
        maStartFunc = ti_ema_start;
        maFunc = ti_ema;
        this->type = EMA;
    }

    if (calcType == calcAll)
        calculateAll();
}

uint8_t Envelope::getType()
{
    return type;
}

void Envelope::setThickness(float thickness, uint8_t component)
{
    if (component & UPPER_BAND)
        this->upperBandThickness = thickness;
    if (component & MIDDLE_BAND)
        this->middleBandThickness = thickness;
    if (component & LOWER_BAND)
        this->lowerBandThickness = thickness;
}

float Envelope::getThickness(uint8_t component)
{
    if (component & UPPER_BAND)
        return upperBandThickness;
    if (component & MIDDLE_BAND)
        return middleBandThickness;
    if (component & LOWER_BAND)
        return lowerBandThickness;
    return 0;
}

void Envelope::setThickness(float thickness)
{
    this->upperBandThickness = thickness;
    this->middleBandThickness = thickness;
    this->lowerBandThickness = thickness;
}

void Envelope::setColor(glm::vec4 color, uint8_t component)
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

glm::vec4 Envelope::getColor(uint8_t component)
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

void Envelope::setColor(glm::vec4 upperBandColor, glm::vec4 middleBandColor, glm::vec4 lowerBandColor, glm::vec4 backgroundColor)
{
    this->upperBandColor = upperBandColor;
    this->middleBandColor = middleBandColor;
    this->lowerBandColor = lowerBandColor;
    this->backgroundColor = backgroundColor;
}

void Envelope::enable(bool enable, uint8_t component)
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

bool Envelope::enabled(uint8_t component)
{
    return (enabledComponents & component) != 0;
}