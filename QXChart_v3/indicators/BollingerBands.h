#pragma once

#include <glm/vec4.hpp>
#include "Indicator.h"
#include "extras.h"

class BaseChart;

class BollingerBands : public Indicator
{
public:
    static constexpr uint8_t UPPER_BAND = 1 << 0;
    static constexpr uint8_t MIDDLE_BAND = 1 << 1;
    static constexpr uint8_t LOWER_BAND = 1 << 2;
    static constexpr uint8_t BACKGROUND = 1 << 3;

    BollingerBands(
        BaseChart* chart,
        uint16_t period = 20,
        float stdDev = 2.0f,
        float thickness = 2.0f,
        uint8_t calcType = currentFrameCalc,
        glm::vec4 upperBandColor = { 0.2, 0.6, 0.2, 1.0 },
        glm::vec4 middleBandColor = { 0.2, 0.4, 0.8, 1.0 },
        glm::vec4 lowerBandColor = { 0.8, 0.2, 0.2, 1.0 },
        glm::vec4 backgroundColor = { 0.0, 0.3, 0.5, 0.25 },
        uint8_t enabledComponents = UPPER_BAND | MIDDLE_BAND | LOWER_BAND | BACKGROUND
    );

    virtual void currentFrameCalculate();
    virtual void calculateAll();
    virtual void currentFrameCalcRender();
    virtual void calcAllRender();

    // Getters and Setters
    void setPeriod(uint16_t period);
    uint16_t getPeriod();

    void setStdDev(float stdDev);
    float getStdDev();

    void setThickness(float thickness, uint8_t component);
    uint8_t getThickness(uint8_t component);
    void setThickness(uint16_t thickness);

    void setColor(glm::vec4 color, uint8_t component);
    glm::vec4 getColor(uint8_t component);
    void setColor(glm::vec4 upperBandColor, glm::vec4 middleBandColor, glm::vec4 lowerBandColor, glm::vec4 backgroundColor);

    void enable(bool enable, uint8_t component);
    bool enabled(uint8_t component);

private:
    std::vector<Vertex> calculateLineVertices(std::vector<double>& band);
    std::vector<Vertex> calculateBackgroundVertices(std::vector<Vertex>& lowerBand, std::vector<Vertex>& upperBand);

    uint16_t period;
    float stdDev;
    float upperBandThickness, middleBandThickness, lowerBandThickness;
    glm::vec4 upperBandColor, middleBandColor, lowerBandColor, backgroundColor;
    uint8_t enabledComponents;
    std::vector<double> upperBand, middleBand, lowerBand;
    uint32_t drawStartIdx, minRequiredCandles;
};