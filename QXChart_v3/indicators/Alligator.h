#pragma once

#include <glm/vec4.hpp>
#include "Indicator.h"
#include "extras.h"

class BaseChart;

class Alligator : public Indicator
{
public:
    static constexpr uint8_t SMA = 0;
    static constexpr uint8_t EMA = 1;
    static constexpr uint8_t WMA = 2;
    static constexpr uint8_t DEMA = 3;
    static constexpr uint8_t TEMA = 4;
    static constexpr uint8_t SMMA = 5;

    static constexpr uint8_t JAW = 1 << 0;
    static constexpr uint8_t TEETH = 1 << 1;
    static constexpr uint8_t LIPS = 1 << 2;
    static constexpr uint8_t BACKGROUND = 1 << 3;

    Alligator(
        BaseChart* chart,
        uint16_t jawPeriod = 14, uint16_t jawShift = 8,
        uint16_t teethPeriod = 7, uint16_t teethShift = 5,
        uint16_t lipsPeriod = 5, uint16_t lipsShift = 3,
        float lookBackMultiplier = 3.0f,
        float thickness = 2.0f,
        uint8_t type = SMA,
        uint8_t calcType = currentFrameCalc,
        glm::vec4 jawColor = { 0.2, 0.4, 0.8, 1.0 },
        glm::vec4 teethColor = { 0.8, 0.2, 0.2, 1.0 },
        glm::vec4 lipsColor = { 0.2, 0.6, 0.2, 1.0 },
        uint8_t enabledComponents = JAW | TEETH | LIPS
    );

    void currentFrameCalculate() override;
    void calculateAll() override;
    void currentFrameCalcRender() override;
    void calcAllRender() override;

    void setPeriod(uint16_t period, uint8_t component);
    uint16_t getPeriod(uint8_t component);
    void setPeriod(uint16_t jawPeriod, uint16_t teethPeriod, uint16_t lipsPeriod);

    void setShift(uint16_t shift, uint8_t component);
    uint16_t getShift(uint8_t component);
    void setShift(uint16_t jawShift, uint16_t teethShift, uint16_t lipsShift);

    void setThickness(float thickness, uint8_t component);
    float getThickness(uint8_t component);
    void setThickness(float thickness);

    void setColor(glm::vec4 color, uint8_t component);
    glm::vec4 getColor(uint8_t component);
    void setColor(glm::vec4 jawColor, glm::vec4 teethColor, glm::vec4 lipsColor);

    void setType(uint8_t type);
    uint8_t getType();

    void enable(bool enable, uint8_t component);
    bool enabled(uint8_t component);

private:
    std::vector<Vertex> calculateLineVertices(std::vector<double>& line, uint32_t startIdx, uint16_t period);

    uint16_t jawPeriod, teethPeriod, lipsPeriod;
    uint16_t jawShift, teethShift, lipsShift;
    float lookBackMultiplier, jawThickness, teethThickness, lipsThickness;
    uint8_t type, calcType;
    glm::vec4 jawColor, teethColor, lipsColor;
    uint8_t enabledComponents;
    std::vector<double> jaw, teeth, lips;
    uint32_t jawStartIdx, teethStartIdx, lipsStartIdx;
    uint32_t minRequiredCandles, drawStartIdx;

    std::function<int(const double*)> maStartFunc = nullptr;
    std::function<int(int, const double* const*, const double*, double* const*)> maFunc = nullptr;
};