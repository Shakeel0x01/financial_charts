#pragma once

#include <glm/vec4.hpp>
#include "Indicator.h"

class BaseChart;

class ZigZag : public Indicator
{
public:
    static constexpr uint8_t LINE = 1 << 0;

    ZigZag(
        BaseChart* chart,
        float deviation = 0.0005f, // Percentage deviation (e.g., 0.05 = 5%)
        float thickness = 3.0f,
        uint8_t calcType = calcAll,
        glm::vec4 color = { 0.0117, 1, 0.9490, 1.0 }, // Red by default
        uint8_t enabledComponents = LINE
    );

    void currentFrameCalculate() override;
    void calculateAll() override;
    void currentFrameCalcRender() override;
    void calcAllRender() override;

    // Getters and Setters
    void setDeviation(float deviation);
    float getDeviation();
    void setDepth(unsigned int depth);
    uint16_t getDepth();
    void setBackstep();
    uint16_t getBackstep();
    void setThickness(float thickness);
    float getThickness();
    void setColor(glm::vec4 color);
    glm::vec4 getColor();
    void enable(bool enable, uint8_t component);
    bool enabled(uint8_t component);

public:
    struct Pivot {
        size_t index; // Candle index
        double price; // Price at pivot
        bool isHigh;  // True for peak, false for trough
    };

    void calculatePivots(const std::vector<Candle>& data, size_t startIdx, size_t endIdx, std::vector<Pivot>& pivots);
    std::vector<Vertex> pivotsToVertices(const std::vector<Pivot>& pivots);

    float deviation; // Percentage deviation for pivot detection
    uint16_t depth, backstep;
    float thickness;
    glm::vec4 color;
    uint8_t enabledComponents;
    std::vector<Pivot> pivots;
    int drawStartIdx, minRequiredCandles;
};