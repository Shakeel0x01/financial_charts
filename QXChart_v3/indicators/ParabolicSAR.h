#pragma once

#include <glm/vec4.hpp>
#include "Indicator.h"
#include "extras.h"

class BaseChart;

class ParabolicSAR : public Indicator
{
public:
    static constexpr uint8_t DOTS = 1 << 0;

    ParabolicSAR(
        BaseChart* chart,
        float accelerationStep = 0.02f, // Acceleration increment
        float accelerationMax = 0.2f, // Maximum acceleration factor
		float lookBackMultipler = 3, // Lookback multiplier
        float thickness = 3.0f, // Dot size
        uint8_t calcType = currentFrameCalc,
        glm::vec4 color = { 0.0, 1.0, 0.0, 1.0 },
        uint8_t enabledComponents = DOTS
    );

    void currentFrameCalculate() override;
    void calculateAll() override;
    void currentFrameCalcRender() override;
    void calcAllRender() override;

    // Getters and Setters
    void setAccelerationStep(float step);
    float getAccelerationStep();
    void setAccelerationMax(float max);
    float getAccelerationMax();
    void setThickness(float thickness);
    float getThickness();
    void setColor(glm::vec4 color);
    glm::vec4 getColor();
    void enable(bool enable, uint8_t component);
    bool enabled(uint8_t component);

private:
    float accelerationStep; // Acceleration increment
    float accelerationMax; // Maximum acceleration factor
    float lookBackMultiplier;
    float thickness; // Dot size
    glm::vec4 color;
    uint8_t enabledComponents;
    std::vector<double> sar; // SAR values
    int drawStartIdx, minRequiredCandles;
};