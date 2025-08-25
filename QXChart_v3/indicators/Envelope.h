#pragma once

#include <glm/vec4.hpp>
#include <unordered_map>
#include <functional>
#include "Indicator.h"
#include "extras.h"

class BaseChart;

class Envelope : public Indicator
{
public:
    static constexpr uint8_t SMA = 0;
    static constexpr uint8_t EMA = 1;
    static constexpr uint8_t WMA = 2;
    static constexpr uint8_t DEMA = 3;
    static constexpr uint8_t TEMA = 4;

    static constexpr uint8_t UPPER_BAND = 1 << 0;
    static constexpr uint8_t MIDDLE_BAND = 1 << 1;
    static constexpr uint8_t LOWER_BAND = 1 << 2;
    static constexpr uint8_t BACKGROUND = 1 << 3;

    Envelope(
        BaseChart* chart,
        int period = 20,
        float deviation = 0.001f, // Percentage deviation (e.g., 0.001 = 0.1%)
        uint8_t lookBackMultiplier = 3,
        uint8_t type = EMA,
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
    void setPeriod(int period);
    int getPeriod();
    void setDeviation(float deviation);
    float getDeviation();
    void setLookBackMultiplier(uint8_t multiplier);
    uint8_t getLookBackMultiplier();
    void setType(uint8_t type);
    uint8_t getType();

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

    int period; // Moving average period
    float deviation; // Percentage deviation for bands
    uint8_t lookBackMultiplier; // Multiplier for lookback period
    uint8_t type; // Type of moving average
    float upperBandThickness, middleBandThickness, lowerBandThickness;
    glm::vec4 upperBandColor, middleBandColor, lowerBandColor, backgroundColor;
    uint8_t enabledComponents;
    std::vector<double> upperBand, middleBand, lowerBand;
    int drawStartIdx, minRequiredCandles;

    std::function<int(const double*)> maStartFunc = nullptr;
    std::function<int(int, const double* const*, const double*, double* const*)> maFunc = nullptr;
};