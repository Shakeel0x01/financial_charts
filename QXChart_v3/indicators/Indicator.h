#pragma once

#include <glm/matrix.hpp>
#include <functional>
#include <algorithm>
#include <stdexcept>
#include <vector>
#include <string>

#include "..\structs.h"
#include "..\libs\tulip\indicators.h"

class BaseChart; // Forward declaration

class Indicator 
{
public:
    static constexpr uint8_t currentFrameCalc = 1;
    static constexpr uint8_t calcAll = 2;

    virtual ~Indicator() = default;
    virtual void currentFrameCalculate() = 0;
    virtual void calculateAll() = 0;
    virtual void currentFrameCalcRender() = 0;
    virtual void calcAllRender() = 0;
    std::function<void()> render;

    std::string getName() const { return name; }
    void setCalcType(uint8_t calcType)
    {
        this->calcType = calcType;
        if (calcAll == calcType)
        {
            render = [this]() { calcAllRender(); };
            calculateAll();
        }
        else if (currentFrameCalc == calcType)
        {
            render = [this]() { currentFrameCalcRender(); };
        }
        else
        {
            throw std::invalid_argument("Invalid calculation type");
        }
    }

protected:
    std::string name;
    uint8_t calcType;
    BaseChart* chart;
};
