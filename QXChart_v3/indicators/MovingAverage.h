#pragma once

#include <unordered_map>
#include "Indicator.h"


class MovingAverage : public Indicator
{
public:
	static constexpr uint8_t SMA = 0;
	static constexpr uint8_t EMA = 1;
	static constexpr uint8_t WMA = 2;
	static constexpr uint8_t DEMA = 3;
	static constexpr uint8_t TEMA = 4;

	MovingAverage(
		BaseChart* chart, int period = 20, uint8_t lookBackMultiplier = 3.0f, uint8_t type = SMA, glm::vec4 color = { 1, 0, 0, 1 },
		float thickness = 2, uint8_t calcType = currentFrameCalc
	);
    void currentFrameCalculate() override;
	void calculateAll() override;
	void currentFrameCalcRender() override;
	void calcAllRender() override;

    void setPeriod(int newPeriod);
    int getPeriod();
	void setType(uint8_t type);
	uint8_t getType();
	void setColor(glm::vec4 color);
	glm::vec4 getColor();
	void setThickness(uint16_t thickness);
	uint16_t getThickness();

private:
    int period, drawStartIdx;
	uint8_t type, lookBackMultiplier;
	glm::vec4 color;
	float thickness;
	int minRequiredCandles;
    std::vector<double> maValues;

	std::function<int(const double*)> maStartFunc = nullptr;
	std::function<int(int, const double* const*, const double *, double* const*)> maFunc = nullptr;
};