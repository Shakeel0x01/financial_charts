#include "Alligator.h"
#include "../BaseChart.h"

#include <iostream>

Alligator::Alligator(
    BaseChart* chart,
    uint16_t jawPeriod, uint16_t jawShift,
    uint16_t teethPeriod, uint16_t teethShift,
    uint16_t lipsPeriod, uint16_t lipsShift,
    float lookBackMultiplier, float thickness,
    uint8_t type, uint8_t calcType, 
    glm::vec4 jawColor, glm::vec4 teethColor, glm::vec4 lipsColor,
    uint8_t enabledComponents
) : jawPeriod(jawPeriod), jawShift(jawShift), teethPeriod(teethPeriod), teethShift(teethShift),
    lipsPeriod(lipsPeriod), lipsShift(lipsShift), lookBackMultiplier(lookBackMultiplier), 
    jawThickness(thickness), teethThickness(thickness),  lipsThickness(thickness), 
    type(type), calcType(calcType),
    jawColor(jawColor), teethColor(teethColor), lipsColor(lipsColor), enabledComponents(enabledComponents)
{
    this->chart = chart;
    setCalcType(calcType);
	setType(type);
    name = "Alligator";
}

void Alligator::currentFrameCalculate()
{
    const double optionsJaw[] = { jawPeriod };
    const double optionsTeeth[] = { teethPeriod };
    const double optionsLips[] = { lipsPeriod };

    uint32_t minReqCandlesJaw = maStartFunc(optionsJaw);
    uint32_t minReqCandlesTeeth = maStartFunc(optionsTeeth);
    uint32_t minReqCandlesLips = maStartFunc(optionsLips);

    int jawStartIdxWithLookback = minReqCandlesJaw + jawShift + (lookBackMultiplier * jawPeriod);
    int teethStartIdxWithLookback = minReqCandlesTeeth + teethShift + (lookBackMultiplier * teethPeriod);
    int lipsStartIdxWithLookback = minReqCandlesLips + lipsShift + (lookBackMultiplier * lipsPeriod);

    int minRequiredCandles = std::min({ jawStartIdxWithLookback, teethStartIdxWithLookback, lipsStartIdxWithLookback});
    if (std::max(minRequiredCandles, chart->currentState.startIdx) > chart->currentState.endIdx) return;

    jawStartIdx = std::max(jawStartIdxWithLookback, chart->currentState.startIdx);
    teethStartIdx = std::max(teethStartIdxWithLookback, chart->currentState.startIdx);
    lipsStartIdx = std::max(lipsStartIdxWithLookback, chart->currentState.startIdx);

    jaw.clear(); teeth.clear(); lips.clear();

    auto calcMA = [&](int drawStartIdx, int minReqCandles, int shift, const double options[], std::vector<double>& out) {
        auto state = chart->currentState;
        std::vector<double> medianPrices;
        medianPrices.reserve(state.endIdx - (drawStartIdx - minReqCandles - shift - (lookBackMultiplier * options[0])));
        for (size_t i = drawStartIdx - minReqCandles - shift - (lookBackMultiplier * options[0]); i < state.endIdx; ++i) {
			medianPrices.push_back((chart->data[i].high + chart->data[i].low) / 2.0);
        }

        if ((int)medianPrices.size() - minReqCandles <= 0) return;
        out.resize(medianPrices.size() - minReqCandles);
        const double* inputs[1] = { medianPrices.data() };
        double* outputs[1] = { out.data() };
        maFunc(medianPrices.size(), inputs, options, outputs);
    };

    calcMA(jawStartIdx, minReqCandlesJaw, jawShift, optionsJaw, jaw);
    calcMA(teethStartIdx, minReqCandlesTeeth, teethShift, optionsTeeth, teeth);
    calcMA(lipsStartIdx, minReqCandlesLips, lipsShift, optionsLips, lips);
}

void Alligator::calculateAll()
{
	const double optionsJaw[] = { jawPeriod };
	const double optionsTeeth[] = { teethPeriod };
	const double optionsLips[] = { lipsPeriod };

	uint32_t minReqCandlesJaw = maStartFunc(optionsJaw);
	uint32_t minReqCandlesTeeth = maStartFunc(optionsTeeth);
	uint32_t minReqCandlesLips = maStartFunc(optionsLips);

	jawStartIdx = std::max((int)minReqCandlesJaw + jawShift, chart->currentState.startIdx);
	teethStartIdx = std::max((int)minReqCandlesTeeth + teethShift, chart->currentState.startIdx);
	lipsStartIdx = std::max((int)minReqCandlesLips + lipsShift, chart->currentState.startIdx);

	int minRequiredCandles = std::max({ jawStartIdx, teethStartIdx, lipsStartIdx });
	if (chart->data.size() <= minRequiredCandles) return;

	jaw.clear(); teeth.clear(); lips.clear();

	auto calcMA = [&](const size_t minReqCandles, const double options[], std::vector<double>& out) {
		std::vector<double> medianPrices(chart->data.size());
        for (size_t i = 0; i < chart->data.size(); i++)
			medianPrices[i] = (chart->data[i].high + chart->data[i].low) / 2.0;

		out.resize(medianPrices.size() - minReqCandles);
		const double* inputs[1] = { medianPrices.data() };
		double* outputs[1] = { out.data() };
		maFunc(medianPrices.size(), inputs, options, outputs);
	};

	calcMA(minReqCandlesJaw, optionsJaw, jaw);
	calcMA(minReqCandlesTeeth, optionsTeeth, teeth);
	calcMA(minReqCandlesLips, optionsLips, lips);
}

void Alligator::currentFrameCalcRender()
{
    currentFrameCalculate();
    if (jaw.empty() && teeth.empty() && lips.empty()) return;

    std::vector<Vertex> jawVertices = calculateLineVertices(jaw, jawStartIdx, jawPeriod);
    std::vector<Vertex> teethVertices = calculateLineVertices(teeth, teethStartIdx, teethPeriod);
    std::vector<Vertex> lipsVertices = calculateLineVertices(lips, lipsStartIdx, lipsPeriod);

    if (enabledComponents & JAW)
        chart->renderer->renderLineStrip(jawVertices, jawColor, jawThickness);
    if (enabledComponents & TEETH)
        chart->renderer->renderLineStrip(teethVertices, teethColor, teethThickness);
    if (enabledComponents & LIPS)
        chart->renderer->renderLineStrip(lipsVertices, lipsColor, lipsThickness);
}

void Alligator::calcAllRender()
{
    auto state = chart->currentState;
    int minRequiredCandles = std::min({ jawStartIdx, teethStartIdx, lipsStartIdx });
    if (std::max(minRequiredCandles, state.startIdx) > state.endIdx) return;

    auto calcVertices = [&](const std::vector<double> band, size_t bandStartIdx, uint16_t bandShift) -> std::vector<Vertex> {
        uint32_t drawStartIdx = std::max((int)bandStartIdx, state.startIdx);
        if (drawStartIdx > state.endIdx) return std::vector<Vertex>();

        std::vector<Vertex> vertices;
        vertices.reserve(state.endIdx - state.startIdx);
        for (size_t i = drawStartIdx; i < chart->currentState.endIdx + bandShift; ++i)
        {
            float x = chart->calcLocalCandleLeftFromIdx(i) + state.candleWidth / 2;
            float y = chart->priceToY(band[i - bandStartIdx], chart->height(), chart->currentPriceMin, chart->currentPriceMax);
            vertices.push_back({ x, y });
        }
        return vertices;
    };

	if (enabledComponents & JAW)
	{
		auto jawVertices = calcVertices(jaw, jawStartIdx, jawShift);
		chart->renderer->renderLineStrip(jawVertices, jawColor, jawThickness);
	}

	if (enabledComponents & TEETH)
	{
		auto teethVertices = calcVertices(teeth, teethStartIdx, teethShift);
		chart->renderer->renderLineStrip(teethVertices, teethColor, teethThickness);
	}

	if (enabledComponents & LIPS)
	{
		auto lipsVertices = calcVertices(lips, lipsStartIdx, lipsShift);
		chart->renderer->renderLineStrip(lipsVertices, lipsColor, lipsThickness);
	}
}

std::vector<Vertex> Alligator::calculateLineVertices(std::vector<double>& line, uint32_t drawStartIdx, uint16_t period)
{
    std::vector<Vertex> vertices;
    vertices.reserve(line.size());
    float xStart = chart->calcLocalCandleLeftFromIdx(drawStartIdx) + chart->currentState.candleWidth / 2;

    for (size_t j = lookBackMultiplier * period; j < line.size(); ++j)
    {
        float y = chart->priceToY(line[j], chart->height(), chart->currentPriceMin, chart->currentPriceMax);
        vertices.push_back({ xStart, y });
        xStart += chart->currentState.totWidth;
    }
    return vertices;
}

void Alligator::setPeriod(uint16_t period, uint8_t component)
{
    if (component & JAW)
        this->jawPeriod = period;
    if (component & TEETH)
        this->teethPeriod = period;
    if (component & LIPS)
        this->lipsPeriod = period;
}

uint16_t Alligator::getPeriod(uint8_t component)
{
    if (component & JAW)
        return jawPeriod;
    if (component & TEETH)
        return teethPeriod;
    if (component & LIPS)
        return lipsPeriod;
    return 0;
}

void Alligator::setPeriod(uint16_t jawPeriod, uint16_t teethPeriod, uint16_t lipsPeriod)
{
    this->jawPeriod = jawPeriod;
    this->teethPeriod = teethPeriod;
    this->lipsPeriod = lipsPeriod;
}

void Alligator::setShift(uint16_t shift, uint8_t component)
{
    if (component & JAW)
        this->jawShift = shift;
    if (component & TEETH)
        this->teethShift = shift;
    if (component & LIPS)
        this->lipsShift = shift;
}

uint16_t Alligator::getShift(uint8_t component)
{
    if (component & JAW)
        return jawShift;
    if (component & TEETH)
        return teethShift;
    if (component & LIPS)
        return lipsShift;
    return 0;
}

void Alligator::setShift(uint16_t jawShift, uint16_t teethShift, uint16_t lipsShift)
{
    this->jawShift = jawShift;
    this->teethShift = teethShift;
    this->lipsShift = lipsShift;
}

void Alligator::setThickness(float thickness, uint8_t component)
{
    if (component & JAW)
        this->jawThickness = thickness;
    if (component & TEETH)
        this->teethThickness = thickness;
    if (component & LIPS)
        this->lipsThickness = thickness;
}

float Alligator::getThickness(uint8_t component)
{
    if (component & JAW)
        return jawThickness;
    if (component & TEETH)
        return teethThickness;
    if (component & LIPS)
        return lipsThickness;
    return 0;
}

void Alligator::setThickness(float thickness)
{
    this->jawThickness = thickness;
    this->teethThickness = thickness;
    this->lipsThickness = thickness;
}

void Alligator::setColor(glm::vec4 color, uint8_t component)
{
    if (component & JAW)
        this->jawColor = color;
    if (component & TEETH)
        this->teethColor = color;
    if (component & LIPS)
        this->lipsColor = color;
}

glm::vec4 Alligator::getColor(uint8_t component)
{
    if (component & JAW)
        return jawColor;
    if (component & TEETH)
        return teethColor;
    if (component & LIPS)
        return lipsColor;
    return glm::vec4();
}

void Alligator::setColor(glm::vec4 jawColor, glm::vec4 teethColor, glm::vec4 lipsColor)
{
    this->jawColor = jawColor;
    this->teethColor = teethColor;
    this->lipsColor = lipsColor;
}

void Alligator::setType(uint8_t type) {
    static const std::unordered_map<uint8_t, std::pair<ti_indicator_start_function, ti_indicator_function>> maFuncs = {
        {SMA , {ti_sma_start , ti_sma}},
        {EMA , {ti_ema_start , ti_ema}},
        {WMA , {ti_wma_start , ti_wma}},
        {DEMA, {ti_dema_start, ti_dema}},
        {TEMA, {ti_tema_start, ti_tema}},
        {SMMA, {extras::ti_smma_start, extras::ti_smma}}
    };

    this->type = type;
    if (auto it = maFuncs.find(type); it != maFuncs.end())
    {
        maStartFunc = it->second.first;
        maFunc = it->second.second;
    }

    if (calcType == Indicator::calcAll)
        calculateAll();
}

uint8_t Alligator::getType()
{
    return type;
}

void Alligator::enable(bool enable, uint8_t component)
{
    if (enable)
    {
        if (component & JAW)
            enabledComponents |= JAW;
        if (component & TEETH)
            enabledComponents |= TEETH;
        if (component & LIPS)
            enabledComponents |= LIPS;
    }
    else
    {
        if (component & JAW)
            enabledComponents &= ~JAW;
        if (component & TEETH)
            enabledComponents &= ~TEETH;
        if (component & LIPS)
            enabledComponents &= ~LIPS;
    }
}

bool Alligator::enabled(uint8_t component)
{
    return (enabledComponents & component) != 0;
}