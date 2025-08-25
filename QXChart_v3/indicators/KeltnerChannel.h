#pragma once

#include <glm/vec4.hpp>
#include "Indicator.h"
#include "extras.h"

class BaseChart;

class KeltnerChannel : public Indicator
{
public:
    static constexpr uint8_t UPPER_BAND = 1 << 0;
    static constexpr uint8_t MIDDLE_BAND = 1 << 1;
    static constexpr uint8_t LOWER_BAND = 1 << 2;
    static constexpr uint8_t BACKGROUND = 1 << 3;

    KeltnerChannel(
        BaseChart* chart,
        uint16_t period = 20,
        uint16_t atrPeriod = 14,
        float multiplier = 1.0f,
        float lookBackMultiplier = 3.0f,
        float thickness = 1.5f,
        uint8_t calcType = currentFrameCalc,
        glm::vec4 upperBandColor = { 0.2, 0.6, 0.2, 1.0 },
        glm::vec4 middleBandColor = { 0.2, 0.4, 0.8, 1.0 },
        glm::vec4 lowerBandColor = { 0.8, 0.2, 0.2, 1.0 },
        glm::vec4 backgroundColor = { 0.0, 0.3, 0.5, 0.25 },
        uint8_t enabledComponents = UPPER_BAND | MIDDLE_BAND | LOWER_BAND | BACKGROUND
    );

    void currentFrameCalculate() override;
    void calculateAll() override;
    void currentFrameCalcRender() override;
    void calcAllRender() override;

    // Getters and Setters
    void setPeriod(uint16_t period);
    uint16_t getPeriod();
    void setAtrPeriod(uint16_t atrPeriod);
    uint16_t getAtrPeriod();
    void setMultiplier(float multiplier);
    float getMultiplier();

    void setThickness(float thickness, uint8_t component);
    float getThickness(uint8_t component);
    void setThickness(float thickness);

    void setColor(glm::vec4 color, uint8_t component);
    glm::vec4 getColor(uint8_t component);
    void setColor(glm::vec4 upperBandColor, glm::vec4 middleBandColor, glm::vec4 lowerBandColor, glm::vec4 backgroundColor);

    void enable(bool enable, uint8_t component);
    bool enabled(uint8_t component);

private:
    std::vector<Vertex> calculateLineVertices(std::vector<double>& band);
    std::vector<Vertex> calculateBackgroundVertices(std::vector<Vertex>& lowerBand, std::vector<Vertex>& upperBand);

    uint16_t period; // EMA period
    uint16_t atrPeriod; // ATR period
    float multiplier; // ATR multiplier
    float lookBackMultiplier;
    float upperBandThickness, middleBandThickness, lowerBandThickness;
    glm::vec4 upperBandColor, middleBandColor, lowerBandColor, backgroundColor;
    uint8_t enabledComponents;
    std::vector<double> upperBand, middleBand, lowerBand;
    uint32_t drawStartIdx, minRequiredCandles;
};