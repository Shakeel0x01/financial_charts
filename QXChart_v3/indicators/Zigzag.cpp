#include "ZigZag.h"
#include "../BaseChart.h"

#include <iostream>

ZigZag::ZigZag(
    BaseChart* chart,
    float deviation, float thickness, uint8_t calcType,
    glm::vec4 color, uint8_t enabledComponents
) : deviation(deviation), thickness(thickness), color(color),
    enabledComponents(enabledComponents), drawStartIdx(-1), minRequiredCandles(2)
{
    name = "ZigZag";
    this->chart = chart;
    setCalcType(calcType);
}

void ZigZag::currentFrameCalculate()
{
}

void ZigZag::calculateAll()
{
    pivots.clear();
    if (chart->data.size() < minRequiredCandles) return;

    calculatePivots(chart->data, 0, chart->data.size() - 1, pivots);
    drawStartIdx = 0;
}

void ZigZag::calculatePivots(const std::vector<Candle>& data, size_t startIdx, size_t endIdx, std::vector<Pivot>& pivots)
{
    size_t lastPivotIdx = startIdx;
    bool lastUpTrend;

    // First loop: Detect the first two pivots (unchanged)
    for (size_t i = startIdx + 1; i <= endIdx; ++i)
    {
        if (data[i].close > data[lastPivotIdx].close)
        {
            float priceChange = (data[lastPivotIdx].low - data[i].high) / data[i].high;
            if (priceChange <= -deviation)
            {
                pivots.push_back({ lastPivotIdx, data[lastPivotIdx].low, false });
                lastPivotIdx = i;
                pivots.push_back({ lastPivotIdx, data[lastPivotIdx].high, true });
                lastUpTrend = true;
                break;
            }
        }
        else
        {
            float priceChange = (data[lastPivotIdx].high - data[i].low) / data[i].low;
            if (priceChange >= deviation)
            {
                pivots.push_back({ lastPivotIdx, data[lastPivotIdx].high, true });
                lastPivotIdx = i;
                pivots.push_back({ lastPivotIdx, data[lastPivotIdx].low, false });
                lastUpTrend = false;
                break;
            }
        }
    }

    // Second loop: Detect subsequent pivots
    for (size_t i = lastPivotIdx + 1; i <= endIdx; ++i)
    {
        // Get the price of the last pivot
        float lastPivotPrice = pivots.back().price;
        bool lastPivotIsHigh = pivots.back().isHigh;

        if (lastPivotIsHigh)
        {
            // Looking for a low pivot (downtrend)
            float priceChange = (lastPivotPrice - data[i].low) / lastPivotPrice;
            if (priceChange >= deviation)
            {
                // Found a new low pivot
                pivots.push_back({ i, data[i].low, false });
                lastPivotIdx = i;
                lastUpTrend = false;
            }
            else if (data[i].high > lastPivotPrice)
            {
                // Update the last high pivot if a higher high is found
                pivots.back().index = i;
                pivots.back().price = data[i].high;
                lastPivotIdx = i;
            }
        }
        else
        {
            // Looking for a high pivot (uptrend)
            float priceChange = (data[i].high - lastPivotPrice) / lastPivotPrice;
            if (priceChange >= deviation)
            {
                // Found a new high pivot
                pivots.push_back({ i, data[i].high, true });
                lastPivotIdx = i;
                lastUpTrend = true;
            }
            else if (data[i].low < lastPivotPrice)
            {
                // Update the last low pivot if a lower low is found
                pivots.back().index = i;
                pivots.back().price = data[i].low;
                lastPivotIdx = i;
            }
        }
    }
}

void ZigZag::currentFrameCalcRender()
{

}

void ZigZag::calcAllRender()
{
    drawStartIdx = std::max(minRequiredCandles, chart->currentState.startIdx);
    if (drawStartIdx > chart->currentState.endIdx) return;

    std::vector<Pivot> visiblePivots;
    int firstPivotIdx = -1, lastPivotIndex = -1;

    // Find the first visible pivot
    for (int i = 0; i < pivots.size(); ++i)
    {
        if (pivots[i].index >= drawStartIdx && pivots[i].index <= chart->currentState.endIdx)
        {
            firstPivotIdx = i;
            visiblePivots.push_back(pivots[i]);
            break;
        }
    }

    // It means no pivot is in visible region.
    // when it occurs?: Sometimes if deviation is high and if no pivot occurs in a given small interval.
    if (firstPivotIdx == -1)
    {
        // will implement in future when needed
    }
    else // Atleast one pivot is found
    {
        if (firstPivotIdx != 0)
            visiblePivots.insert(visiblePivots.begin(), pivots[firstPivotIdx - 1]);

        // Then add all the pivots until last visible pivot and note the index the last pivot
        for (int i = firstPivotIdx + 1; i < pivots.size(); ++i)
        {
            if (pivots.at(i).index >= drawStartIdx && pivots.at(i).index <= chart->currentState.endIdx)
                visiblePivots.push_back(pivots.at(i));
            else
            {
                visiblePivots.push_back(pivots.at(i));
                break;
            }
        }
    }

    if (enabled(LINE))
        chart->renderer->renderLineStrip(pivotsToVertices(visiblePivots), color, thickness);
}

std::vector<Vertex> ZigZag::pivotsToVertices(const std::vector<Pivot>& pivots)
{
    std::vector<Vertex> vertices;
    vertices.reserve(pivots.size());

    for (const auto& pivot : pivots)
    {
        float x = chart->calcLocalCandleLeftFromIdx(pivot.index) + chart->currentState.candleWidth / 2;
        float y = chart->priceToY(pivot.price, chart->height(), chart->currentPriceMin, chart->currentPriceMax);
        vertices.push_back({ x, y });
    }

    return vertices;
}

void ZigZag::setDeviation(float deviation)
{
    this->deviation = deviation;
    if (calcType == calcAll)
        calculateAll();
}

float ZigZag::getDeviation()
{
    return deviation;
}

void ZigZag::setDepth(unsigned int depth)
{
    this->depth = depth;
    if (calcType == calcAll)
        calculateAll();
}

uint16_t ZigZag::getDepth()
{
    return depth;
}

void ZigZag::setBackstep()
{
    this->backstep = backstep;
    if (calcType == calcAll)
        calculateAll();
}

uint16_t ZigZag::getBackstep()
{
    return backstep;
}

void ZigZag::setThickness(float thickness)
{
    this->thickness = thickness;
}

float ZigZag::getThickness()
{
    return thickness;
}

void ZigZag::setColor(glm::vec4 color)
{
    this->color = color;
}

glm::vec4 ZigZag::getColor()
{
    return color;
}

void ZigZag::enable(bool enable, uint8_t component)
{
    if (enable)
        if (component & LINE)
            enabledComponents |= LINE;
    else
        if (component & LINE)
            enabledComponents &= ~LINE;
}

bool ZigZag::enabled(uint8_t component)
{
    return (enabledComponents & component) != 0;
}