#include "BaseChart.h"
#include "indicators/indicators.h"

using namespace simdjson;

const unsigned int BaseChart::timezoneOffset = utils::getSystemTimezoneOffset(); // 5:30 hours

BaseChart::BaseChart(int timeframe, std::vector<Candle>& data, int fps, QWidget* parent)
	: SZGLWidget(parent, fps),
	timeframe(timeframe), data(data),
	priceRangeAnimationRunning(false),
	bottomRectHeight(30),
	paddingTop(50), paddingBottom(80), // Padding bottom = bottomRectHeight + 20
	candleWidth(34), gap(10),
	currentPriceMin(NULL), currentPriceMax(NULL), targetPriceMin(NULL), targetPriceMax(NULL), animationSpeed(0.15),
	lastPriceInterval(NULL), minHorizonalGrids(4), maxHorizonalGrids(12),
	cursorPosition{0, 0}
{
	resize(1200, 800);
	setMinimumSize(300, 300);

	// Get the alignment with respect to 00:00:00
	alignmentOffset = getAlignmentOffset(data[0].tm, timeframe);

	priceRangeAnimationTimer = new QTimer(this);
	connect(priceRangeAnimationTimer, &QTimer::timeout, this, &BaseChart::animatePriceRange);

	intervalGenerator = std::make_unique<GridIntervalGenerator>(timeframe);

	if (!alignmentOffset)
		verticalGridCallback = std::bind(&BaseChart::drawVerticalGridsAligned, this);
	else
		verticalGridCallback = std::bind(&BaseChart::drawVerticalGridsNonAligned, this);

	setMouseTracking(1);
	setCurrentState();
}

BaseChart::BaseChart(std::string& filePath, int fps, QWidget* parent)
	: SZGLWidget(parent, fps),
	priceRangeAnimationRunning(false),
	bottomRectHeight(30),
	paddingTop(50), paddingBottom(80), // Padding bottom = bottomRectHeight + 20
	candleWidth(34), gap(10),
	currentPriceMin(NULL), currentPriceMax(NULL), targetPriceMin(NULL), targetPriceMax(NULL), animationSpeed(0.15),
	lastPriceInterval(NULL), minHorizonalGrids(4), maxHorizonalGrids(12),
	cursorPosition{ 0, 0 }
{
	timeframe = readTimeframeFromJson(filePath);
	data = readJsonFromFile(filePath);

	resize(1200, 800);
	setMinimumSize(300, 300);

	// Get the alignment with respect to 00:00:00
	alignmentOffset = getAlignmentOffset(data[0].tm, timeframe);

	priceRangeAnimationTimer = new QTimer(this);
	connect(priceRangeAnimationTimer, &QTimer::timeout, this, &BaseChart::animatePriceRange);

	intervalGenerator = std::make_unique<GridIntervalGenerator>(timeframe);

	if (!alignmentOffset)
		verticalGridCallback = std::bind(&BaseChart::drawVerticalGridsAligned, this);
	else
		verticalGridCallback = std::bind(&BaseChart::drawVerticalGridsNonAligned, this);

	setMouseTracking(1);
	setCurrentState();
}

BaseChart::~BaseChart()
{
	delete drawingsManager;
}

void BaseChart::initializeGL()
{
	renderer = std::make_unique<Renderer>();
	renderer->initialize();
	renderer->clearColor({ 0.1098f, 0.1215f, 0.1882f, 1.0f });

	//drawingsManager = std::make_unique<DrawingsManager>(this);
	drawingsManager = new DrawingsManager(this);
	psar = std::make_unique<ParabolicSAR>(this);
	psar->setCalcType(ParabolicSAR::calcAll);

	ma = std::make_unique<MovingAverage>(this);
	ma->setCalcType(MovingAverage::calcAll);
	ma->setType(MovingAverage::EMA);

}

void BaseChart::resizeGL(int w, int h)
{
	SZGLWidget::resizeGL(w, h);
	renderer->resize(w, h);
}

void BaseChart::paintGL()
{
	renderer->clear();
	drawGrids();
	updateVisibleCandles();	

	//auto start = std::chrono::high_resolution_clock::now();
	
	psar->render();
	ma->render();
	//auto end = std::chrono::high_resolution_clock::now();
	//std::cout << std::chrono::duration_cast<std::chrono::microseconds>(end - start) << std::endl;
	drawingsManager->render();


	drawPrice();
	drawCursorLines();
	drawToolTip();

}

void BaseChart::mousePressEvent(QMouseEvent* event)
{
	int selectedDrawingIndex = drawingsManager->getSelectedDrawingIndex();
	int selectedPointIndex = drawingsManager->getSelectedPointIndex();
	int prevSelecetdDrawingIndex = selectedDrawingIndex;

	if (event->button() == Qt::LeftButton)
	{
		float x = static_cast<float>(event->pos().x());
		float y = static_cast<float>(height() - event->pos().y());

		if (drawingsManager->isDrawingMode())
		{
			drawingsManager->addVertextoDrawing(xToTimestamp(x), yToPrice(y, height(), currentPriceMin, currentPriceMax));
			return;
		}

		if (drawingsManager->selectDrawing(x, y)) // selectedDrawingIndex and selectedPointIndex will be assigned internaly
		{
			if (prevSelecetdDrawingIndex != selectedDrawingIndex)
			{
				drawingsManager->setHighlightedDrawing(prevSelecetdDrawingIndex, 0);
			}

			// drawingsManager saves start position from accurate mouse position tracking
			drawingsManager->startDrag(xToTimestamp(x), yToPrice(y, height(), currentPriceMin, currentPriceMax));
			drawingsManager->setHighlightedDrawing(drawingsManager->getSelectedDrawingIndex(), 2);
			drawingsManager->setModifying(true);
		}
		else
		{
			drawingsManager->setHighlightedDrawing(prevSelecetdDrawingIndex, 0);
		}
		update();
	}
	SZGLWidget::mousePressEvent(event);
}

void BaseChart::mouseMoveEvent(QMouseEvent* event)
{
	cursorPosition = { static_cast<float>(event->pos().x()), static_cast<float>(height() - event->pos().y()) };
	SZGLWidget::mouseMoveEvent(event);

	if (drawingsManager->isDrawingMode())
	{
		drawingsManager->modifyCurrentlyDrawingItemVertex(
			xToTimestamp(cursorPosition.x), 
			yToPrice(cursorPosition.y, height(), currentPriceMin, currentPriceMax)
		);
		update();
		return;
	}

	if (drawingsManager->Modifying())
	{
		double newX = xToTimestamp(cursorPosition.x);
		double newY = yToPrice(cursorPosition.y, height(), currentPriceMin, currentPriceMax);
		drawingsManager->dragTo(newX, newY);
	}
	update();
}

void BaseChart::mouseReleaseEvent(QMouseEvent* event)
{
	SZGLWidget::mouseReleaseEvent(event);
	if (event->button() == Qt::LeftButton && drawingsManager->Modifying())
	{
		drawingsManager->endDrag();
		drawingsManager->setModifying(false);
		update();
	}
}

void BaseChart::setCurrentState()
{
	currentState.candleWidth = candleWidth * currentZoom;
	//currentState.gap = gap * currentZoom;

	if (currentZoom < 0.0625)
	{
		currentState.gap = 1;
	}
	else if (currentZoom < 0.125f)
	{
		currentState.gap = 2;
	}
	else if (currentZoom < 0.25f)
	{
		currentState.gap = 3;
	}
	else if (currentZoom < 0.5f)
	{
		currentState.gap = 4;
	}
	else if (currentZoom <= 1.2f && currentZoom >= 0.5f)
	{
		currentState.gap = 5;
	}

	currentState.totWidth = currentState.candleWidth + currentState.gap;

	currentState.startIdx = std::max(0, static_cast<int>(scrollOffset / currentState.totWidth));
	currentState.endIdx = std::min(static_cast<int>(data.size()), 
		static_cast<int>((scrollOffset + width()) / currentState.totWidth) + 1);
}

// For price range animation
void BaseChart::animatePriceRange()
{
	// Don't modify currentPriceMin or currentPriceMax outside setupPriceRangeAnimation or animatePriceRange

	float min_dy = targetPriceMin - currentPriceMin;
	float max_dy = targetPriceMax - currentPriceMax;
	currentPriceMin += min_dy * animationSpeed;
	currentPriceMax += max_dy * animationSpeed;

	// Near end
	if ((std::abs(min_dy) < 1e-8) && (std::abs(max_dy) < 1e-8))
	{
		priceRangeAnimationTimer->stop();
		priceRangeAnimationRunning = false;
		currentPriceMin = targetPriceMin;
		currentPriceMax = targetPriceMax;
	}
	update();
}

void BaseChart::setupPriceRangeAnimation()
{
	// Don't modify currentPriceMin or currentPriceMax outside setupPriceRangeAnimation or animatePriceRange

	// First time
	if (!currentPriceMax)
	{
		currentPriceMin = targetPriceMin;
		currentPriceMax = targetPriceMax;
	}
	// Price Range Changed
	else if ((currentPriceMin != targetPriceMin) || (currentPriceMax != targetPriceMax))
	{
		if (!priceRangeAnimationRunning)
		{
			priceRangeAnimationTimer->start(frameTime);
			priceRangeAnimationRunning = true;
		}
	}
}

// For candlesticks
void BaseChart::updateVisibleCandles()
{
	// return on no candles visible. At starting ot Ending
	if ((currentState.startIdx == currentState.endIdx) || (currentState.startIdx > data.size()))
	{
		return;
	}

	std::vector<CandleInstance> instances;

	for (int idx = currentState.startIdx; idx < currentState.endIdx; idx++)
	{
		const auto& elem = data.at(idx);

		float bottomLeft = currentState.gap + (idx * currentState.totWidth) - scrollOffset;
		float candleWidth = currentState.candleWidth;
		float openPrice = priceToY(elem.open, height(), currentPriceMin, currentPriceMax);
		float closePrice = priceToY(elem.close, height(), currentPriceMin, currentPriceMax);
		float highPrice = priceToY(elem.high, height(), currentPriceMin, currentPriceMax);
		float lowPrice = priceToY(elem.low, height(), currentPriceMin, currentPriceMax);

		CandleInstance instance;
		instance.xOffset = bottomLeft;
		instance.openY = openPrice;
		instance.closeY = closePrice;
		instance.highY = highPrice;
		instance.lowY = lowPrice;
		instance.candleWidth = candleWidth;

		if (closePrice > openPrice) // Bullish
		{ 
			instance.r = 0.0588f; instance.g = 0.6745f; instance.b = 0.4196f;
		}
		else if (closePrice == openPrice) // Doji
		{ 
			instance.r = 0.75f; instance.g = 0.75f; instance.b = 0.75f;
		}
		else // Bearish
		{
			instance.r = 0.9608f; instance.g = 0.2588f; instance.b = 0.2588f;
		}
		instances.push_back(instance);
	}
	renderer->renderCandlesticks(instances);
}

// For grids
void BaseChart::drawGrids()
{
	drawHorizontalGrids();
	verticalGridCallback();
}

void BaseChart::drawHorizontalGrids()
{
	gridPrices.clear();
	std::vector<double> prices;
	prices.reserve((currentState.endIdx - currentState.startIdx) * 2);
	for (int i = currentState.startIdx; i < currentState.endIdx; i++) {
		prices.push_back(data[i].high);
		prices.push_back(data[i].low);
	}

	// Find min and max price
	double priceMin = *std::min_element(prices.begin(), prices.end());
	double priceMax = *std::max_element(prices.begin(), prices.end());
	
	// For animation
	targetPriceMin = priceMin;
	targetPriceMax = priceMax;

	setupPriceRangeAnimation();

	double dP = currentPriceMax - currentPriceMin;

	if (!lastPriceInterval)
		lastPriceInterval = calculateHorizontalGridInterval(dP, minHorizonalGrids, maxHorizonalGrids);

	int nLines = (dP / lastPriceInterval) + 1;

	// Change the interval if nLines do not fall within constraints (self.min_horizontal_grids < nLines < self.max_horizontal_grids)
	if (nLines < minHorizonalGrids || nLines > maxHorizonalGrids)
		lastPriceInterval = calculateHorizontalGridInterval(dP, minHorizonalGrids, maxHorizonalGrids);

	double anchorPrice = currentPriceMin - std::fmod(currentPriceMin, lastPriceInterval);

	std::vector<Vertex> linePositions;
	linePositions.push_back({ 0.0f, static_cast<float>(bottomRectHeight) }); 
	linePositions.push_back({ static_cast<float>(width()), static_cast<float>(bottomRectHeight) });
	double tPrice = anchorPrice;
	while (tPrice < currentPriceMax)
	{
		float yPos = priceToY(tPrice, height(), currentPriceMin, currentPriceMax);

		if (yPos >= bottomRectHeight && yPos <= height()) // Horizonal can come down upto bottomRect width
		{
			linePositions.push_back({ 0.0f, yPos });
			linePositions.push_back({ static_cast<float>(width()), yPos });

			gridPrices[tPrice] = yPos + 5.0f;
		}
		tPrice += lastPriceInterval;
	}

	renderer->renderLines(linePositions, { 0.466f, 0.482f, 0.525f, 0.2f });
}

void BaseChart::drawVerticalGridsAligned()
{
	// Calculate visible range with no constraints
	auto [startIdx, endIdx] = getCurrentlyVisibleRangeNoConstraints();

	// Find interval
	int interval = intervalGenerator->getInterval(currentZoom);

	// Calc zeroAligner dynamically
	// Formula
	unsigned long long time_ = getTimeFromIdxNoConstraints(startIdx);
	unsigned long long midnight = utils::mFloor<unsigned long long>(time_, 86400) - (2 * timezoneOffset);
	int zeroAligner = midnight % interval;

	std::vector<Vertex> linePositions;
	for (int i = startIdx; i < endIdx; ++i)
	{
		time_ = getTimeFromIdxNoConstraints(i);

		// For removing grid moving effect
		// -timezoneOffset for timezone offset (5:30 = timezoneOffset seconds)
		// -> (time_ - timezoneOffset) % interval
		// For grid time starting from 00:00:00, subtract zeroAligner
		// -> (time_ - timezoneOffset - zeroAligner) % interval
		bool condition = (time_ - timezoneOffset - zeroAligner) % interval == 0;

		if (condition)
		{
			float xPos = calcLocalCandleLeftFromIdx(i) + currentState.candleWidth / 2;

			if (xPos >= 0 && xPos <= width())
			{
				linePositions.push_back({ xPos, static_cast<float>(bottomRectHeight) }); // Vertical grid lines should start from bottom rect
				linePositions.push_back({ xPos, static_cast<float>(height()) });

				// Draw text
				auto timeStr = intervalGenerator->getVerticalGridTimeStr(time_, interval);
				float textXPos = xPos - renderer->txtRenderer12->textSize(timeStr) / 2.0f;
				renderer->renderText(timeStr, textXPos, 10, { 1.0f, 1.0f, 1.0f, 1.0f }, width(), height());
			}
		}
	}

	renderer->renderLines(linePositions, { 0.466f, 0.482f, 0.525f, 0.2f });
}

void BaseChart::drawVerticalGridsNonAligned()
{
	// Find visible range with no constraints
	auto [startIdx, endIdx] = getCurrentlyVisibleRangeNoConstraints();

	// Find interval based on zoom
	int interval = intervalGenerator->getInterval(currentZoom);

	// Find time and x-coord of first visible candle.
	unsigned long long t0 = getTimeFromIdxNoConstraints(startIdx);
	// x0 is the centre of first visible candle (no constraint)
	float x0 = calcLocalCandleLeftFromIdx(startIdx) + currentState.candleWidth / 2;

	// Requirements for calculating xPos
	// pixelPerPixel only depends on timeframe and currentState.totWidth
	// Distance between 2 candle centres is 1 unit timeframe which is equal to currentState.totWidth
	// divide 1 unit timeframe by currentState.totWidth to get secondsPerPixel
	float secondsPerPixel = timeframe / (currentState.totWidth);
	// xStep is the x-distance between any two vertical grids
	float xStep = interval / secondsPerPixel;

	// Calc zeroAligner dynamically
	// Formula: midnight % interval
	unsigned long long midnight = utils::mFloor<unsigned long long>(t0, 86400) - (2 * timezoneOffset);
	int zeroAligner = midnight % interval;

	// Calculate the first grid line position (aligned to the interval)
	// First align it with minutes
	unsigned long long time_ = t0 - alignmentOffset;
	// For removing grid moving effect
	// -> time_ -= (time_ - timezoneOffset) % interval;
	// Then align it with 00:00:00
	if (interval < 86400)
		time_ -= (time_ - timezoneOffset - zeroAligner) % interval;
	else
	{
		// After interval > 86400, it is only at hour 11:00
		// so add 11 hours to align it to zero
		time_ -= (time_ - timezoneOffset + (11 * 3600)) % interval;
	}

	// Calc first grid's xPos
	// (t0 - time_) / secondsPerPixel. This calculates the pixel distance between first candle's center and time_ 
	// Then we need to SUBTRACT the above to get the time_'s actual x-distance
	float xPos = x0 - ((t0 - time_) / secondsPerPixel);
	
	std::vector<Vertex> linePositions;
	for (int i = startIdx; i < endIdx; i++)
	{
		if (xPos >= 0 && xPos <= width())
		{
			// Add grid line
			linePositions.push_back({ xPos, static_cast<float>(bottomRectHeight) });
			linePositions.push_back({ xPos, static_cast<float>(height()) });

			// Add text
			auto timeStr = intervalGenerator->getVerticalGridTimeStr(time_, interval);
			float textXPos = xPos - renderer->txtRenderer12->textSize(timeStr) / 2.0f;
			renderer->renderText(timeStr, textXPos, 10, { 1.0f, 1.0f, 1.0f, 1.0f }, width(), height());
		}
		// Increment
		xPos += xStep;
		time_ += interval;
	}

	renderer->renderLines(linePositions, { 0.466f, 0.482f, 0.525f, 0.2f });
}

void BaseChart::drawPrice()
{
	// Find maxDecimalPlaces
	maxDecimalPlaces = 0;
	int nDecimals = 0;
	for (auto it = gridPrices.begin(); it != gridPrices.end(); it++)
	{
		nDecimals = utils::getDecimalPlaces(it->first);
		if (nDecimals > maxDecimalPlaces) maxDecimalPlaces = nDecimals;
	}
	
	maxDecimalPlaces += 1; // For extra zero at end of price

	for (auto it = gridPrices.begin(); it != gridPrices.end(); it++)
	{
		auto fmtdStr = utils::getFormattedPriceNDecimalPlaces(it->first, maxDecimalPlaces);
		renderer->renderText(
			fmtdStr,
			width() - renderer->txtRenderer12->textSize(fmtdStr) - 5, // right aligned text
			it->second,
			{ 1.0f, 1.0f, 1.0f, 1.0f }, width(), height()
		);
	}
}

double BaseChart::calculateHorizontalGridInterval(double dP, int minGridLines, int maxGridLines)
{
	double avgGridLines = (minGridLines + maxGridLines) / 2.0;
	double rawInterval = dP / avgGridLines;

	// Step 2: Round to friendly interval
	double powerOfTen = std::pow(10, std::floor(std::log10(rawInterval)));
	double normalized = rawInterval / powerOfTen;

	double snapped;
	if (normalized <= 1.5) snapped = 1.0;
	else if (normalized <= 3.0) snapped = 2.0;
	else if (normalized <= 7.5) snapped = 5.0;
	else snapped = 10.0; // Add snapping to 10 for large normalized values

	double interval = snapped * powerOfTen;

	// Step 3: Validate number of grid lines
	double numGridLines = dP / interval;
	if (numGridLines > maxGridLines) {
		// If too many grid lines, increase interval (try next snapping value)
		snapped *= 2.0; // e.g., 5 -> 10, 2 -> 4 (or adjust logic)
		interval = snapped * powerOfTen;
	}
	else if (numGridLines < minGridLines) {
		// If too few grid lines, decrease interval
		snapped /= 2.0; // e.g., 2 -> 1, 5 -> 2.5 (or adjust logic)
		interval = snapped * powerOfTen;
	}

	return interval;
}

// For cursor lines
void BaseChart::drawCursorLines()
{
	if (cursorPosition.x < 0 || cursorPosition.y < 0) {
		return; 
	}
	
	// Find the nearest candle
	int nearestCandle = calcNearestCandleToX();
	currentState.nearestCandle = nearestCandle;
	float candleCenter = calcLocalCandleLeftFromIdx(nearestCandle) + currentState.candleWidth / 2;

	// Get formatted time str and calc its xPos
	auto timeStr = utils::formatTime(getTimeFromIdxNoConstraints(nearestCandle), "%d %b %G %H:%M:%S");
	int textSize = renderer->txtRenderer12->textSize(timeStr);
	float textXPos = candleCenter - textSize / 2;

	// calc yToPrice, convert it to string then find its xPos
	float yPos = std::max(bottomRectHeight, static_cast<int>(cursorPosition.y));
	double price = utils::roundToNDecimals(yToPrice(yPos, height(), currentPriceMin, currentPriceMax), maxDecimalPlaces);
	std::string priceStr = utils::getFormattedPriceNDecimalPlaces(price, maxDecimalPlaces);
	// padding left and padding right for text and box = 5px
	int priceSize = renderer->txtRenderer12->textSize(priceStr);
	float priceXPos = width() - priceSize - 5;

	std::vector<Vertex> cursorLines = {
		// Vertical line
		{ candleCenter, static_cast<float>(bottomRectHeight)}, // Vertical line should come upto bottom rect
		{ candleCenter, static_cast<float>(height())},

		// Horizontal line
		{ 0.0f                       , yPos },
		{ static_cast<float>(width()), yPos },

		// Time Box
		{textXPos - 5           , 0.0f},
		{textXPos + textSize + 5, 0.0f},
		{textXPos + textSize + 5, static_cast<float>(bottomRectHeight)},

		{textXPos + textSize + 5, static_cast<float>(bottomRectHeight)},
		{textXPos - 5           , static_cast<float>(bottomRectHeight)},
		{textXPos - 5           , 0.0f},

		// Price Box
		{priceXPos - 5            , yPos - 6 - 5},
		{priceXPos + priceSize + 5, yPos - 6 - 5},
		{priceXPos + priceSize + 5, yPos + 6 + 5},

		{priceXPos + priceSize + 5, yPos + 6 + 5},
		{priceXPos - 5            , yPos + 6 + 5},
		{priceXPos - 5            , yPos - 6 - 5}
	};

	renderer->renderCursor(cursorLines);
	renderer->renderText(timeStr, textXPos, 10, { 0.13725f, 0.13725f, 0.13725f, 1 }, width(), height());
	renderer->renderText(priceStr, priceXPos, yPos - 6, { 0.13725f, 0.13725f, 0.13725f, 1 }, width(), height());
}

float BaseChart::calcNearestCandleCenterToX()
{
	// Get StartIdx and endIdx with no constraints
	auto [startIdx, endIdx] = getCurrentlyVisibleRangeNoConstraints();

	// Find the Left and right Candle's center
	auto candleInLeft  = utils::mFloor<float>(cursorPosition.x, currentState.totWidth) + currentState.gap + currentState.candleWidth / 2;
	auto candleInRight = utils::mCeil<float>(cursorPosition.x, currentState.totWidth) + currentState.gap + currentState.candleWidth / 2;

	// Scroll correction
	// Without scroll correction the vertical cursor-line will not be centered when scrolled
	auto scrollCorrection = std::fmod(scrollOffset, currentState.totWidth);
	if (scrollCorrection < 0) {
		scrollCorrection += currentState.totWidth; // Normalize negative correction
	}
	candleInLeft  -= scrollCorrection; 
	candleInRight -= scrollCorrection;

	return (std::abs(cursorPosition.x - candleInLeft) < std::abs(cursorPosition.x - candleInRight)) ? candleInLeft : candleInRight;
}

float BaseChart::calcNearestCandleToX()
{
	float nearestCandleCenter = calcNearestCandleCenterToX();

	// Calculate the index of the nearest candle
	float nearestCandleIdxF = (nearestCandleCenter + currentState.gap + scrollOffset) / currentState.totWidth;
	// out : ...., -3.15, -2.15, -1.15, -0.15, 0.84, 1.84, 2.84, 3.84, .....
	// static_cast<int>(-0.15) is 0 which is not expected return value
	// So subtract 1 from static_cast<int>(nearestCandleIdxF) when nearestCandleIdxF < -0.1 
	// -0.1 used instead of 0 in comparison to avoid precision error
	if (nearestCandleIdxF < -0.1)
		return static_cast<int>(nearestCandleIdxF) - 1;
	return static_cast<int>(nearestCandleIdxF);
}

// For tooltip
void BaseChart::drawToolTip()
{
	if (currentState.nearestCandle < 0 || currentState.nearestCandle >= data.size())
		return;

	const Candle& candle = data[currentState.nearestCandle];
	int startY = paddingBottom;

	std::string strs[] = {
		"open: " + utils::getFormattedPrice(candle.open),
		"close: " + utils::getFormattedPrice(candle.close),
		"high:  " + utils::getFormattedPrice(candle.high),
		"low:   " + utils::getFormattedPrice(candle.low),
	};

	for (int i = 0; i < 4; i++)
	{
		renderer->renderText(strs[i], 30, startY, { 1, 1, 1, 1 }, width(), height());
		startY += 16;
	}
}

// Utils
float BaseChart::priceToY(double price, int sceneHeight, double priceMin, double priceMax)
{
	float effectiveHeight = sceneHeight - paddingTop - paddingBottom;
	float y = ((price - priceMin) / (priceMax - priceMin)) * effectiveHeight;
	return y + paddingBottom;
}

double BaseChart::yToPrice(float y, int sceneHeight, double priceMin, double priceMax)
{
	float effectiveHeight = sceneHeight - paddingTop - paddingBottom;
	float adjustedY = y - paddingBottom;
	double price = priceMin + ((adjustedY / effectiveHeight) * (priceMax - priceMin));
	return price;
}

double BaseChart::timestampToX(unsigned long long timestamp)
{
	unsigned long long firstCandleTime = data.empty() ? 0 : data[0].tm;
	double timeDiff = timestamp - firstCandleTime;
	double idx = timeDiff / timeframe;
	return currentState.gap + (idx * currentState.totWidth) - scrollOffset;
}

double BaseChart::xToTimestamp(float x) 
{
	unsigned long long firstCandleTime = data.empty() ? 0 : data[0].tm;
	double idx = (x + scrollOffset - currentState.gap) / currentState.totWidth;
	return firstCandleTime + (idx * timeframe);
}

std::pair<int, int> BaseChart::getCurrentlyVisibleRangeNoConstraints()
{
	// Calculate visible range with no constraints
	int startIdx = static_cast<int>(scrollOffset / currentState.totWidth);
	int endIdx = static_cast<int>((scrollOffset + width()) / currentState.totWidth) + 1;

	return std::make_pair(startIdx, endIdx);
}

float BaseChart::calcLocalCandleLeftFromIdx(int idx)
{
	// scrollOffset is subracted to get local coords. local coords belongs to [0, width()]
	// Works with no constraints
	return (currentState.gap + (idx * currentState.totWidth) - scrollOffset);
}

int BaseChart::getAlignmentOffset(unsigned long long timestamp, int timeframe)
{
	// -timezoneOffset for timezone offset
	return (timestamp - timezoneOffset) % timeframe;
}

unsigned long long BaseChart::getTimeFromIdxNoConstraints(int idx)
{
	unsigned long long time_ = 0;
	int totIdx = data.size() - 1;
	int di = 0;

	// handler for no constraints
	if (idx > totIdx)
	{
		int di = idx - totIdx;
		time_ = data[totIdx].tm + (di * timeframe);
	}
	else if (idx < 0)
	{
		int di = -idx;
		time_ = data[0].tm - (di * timeframe);
	}
	else
	{
		time_ = data[idx].tm;
	}

	return time_;
}

// Static utilty functions
std::vector<Candle> BaseChart::readJsonFromFile(const std::string& filePath)
{
	std::vector<Candle> data;

	simdjson::padded_string json;
	try {
		json = simdjson::padded_string::load(filePath);
	}
	catch (const std::exception& e) {
		std::cerr << "Could not open file: " << e.what() << std::endl;
		return data;
	}

	simdjson::ondemand::parser parser;

	try {
		auto doc = parser.iterate(json);
		auto arr = doc["data"].get_array();

		for (auto val : arr) {
			auto obj = val.get_object();

			Candle candle;
			candle.tm = uint64_t(obj["time"].get_uint64());
			candle.open = double(obj["open"].get_double());
			candle.close = double(obj["close"].get_double());
			candle.high = double(obj["high"].get_double());
			candle.low = double(obj["low"].get_double());

			data.push_back(candle);
		}

	}
	catch (const simdjson::simdjson_error& e) {
		std::cerr << "JSON parsing error: " << e.what() << std::endl;
	}

	return data;
}

int BaseChart::readTimeframeFromJson(const std::string& filePath)
{
	simdjson::padded_string json;
	try {
		json = simdjson::padded_string::load(filePath);
	}
	catch (const std::exception& e) {
		std::cerr << "Could not open file: " << filePath << ": " << e.what() << std::endl;
		return -1;
	}

	simdjson::ondemand::parser parser;
	try {
		auto doc = parser.iterate(json);
		auto timeframe_field = doc.find_field("timeframe");

		if (timeframe_field.error() != simdjson::SUCCESS) {
			std::cerr << "JSON error: 'timeframe' field not found in " << filePath << std::endl;
			return -1;
		}

		// Parse timeframe as a number (int64 or double)
		int64_t timeframe;
		auto error = timeframe_field.get_int64().get(timeframe);
		if (error != simdjson::SUCCESS) {
			std::cerr << "JSON error: 'timeframe' is not a valid integer in " << filePath << std::endl;
			return -1;
		}

		// Ensure the value fits in an int
		if (timeframe < std::numeric_limits<int>::min() || timeframe > std::numeric_limits<int>::max()) {
			std::cerr << "JSON error: 'timeframe' value out of int range in " << filePath << std::endl;
			return -1;
		}

		return static_cast<int>(timeframe);
	}
	catch (const simdjson::simdjson_error& e) {
		std::cerr << "JSON parsing error in " << filePath << ": " << e.what() << std::endl;
		return -1;
	}
}
// For data accesibility in SZGLWidget
const unsigned int BaseChart::getDataLen() const
{
	return data.size();
}

const float BaseChart::getCandleTotWidth() const
{
	return currentState.totWidth;
}

bool BaseChart::isModifyingDrawing() const
{
	return drawingsManager->Modifying();
}

#include "BaseChart.moc"

// x = gap + (idx * candleWidth)
// idx = (x - gap) / candleWidth
// (gap + (startIdx * currentState.totWidth) - scrollOffset) for candle left at any time


#ifdef BINDINGS_BUILD
void BaseChart::addTrendLine(double startTimestamp, double startPrice, double endTimestamp, double endPrice,
	std::array<float, 4> color, unsigned int thickness)
{
	glm::vec4 glmColor(color[0], color[1], color[2], color[3]);
	drawingsManager->addTrendLine(startTimestamp, startPrice, endTimestamp, endPrice, glmColor, thickness);
}

void BaseChart::addTrendLineU()
{
	drawingsManager->addTrendLineU();
}

void BaseChart::addExtendedRay(double startTimestamp, double startPrice, double endTimestamp, double endPrice,
	std::array<float, 4> color, unsigned int thickness)
{
	glm::vec4 glmColor(color[0], color[1], color[2], color[3]);
	drawingsManager->addExtendedRay(startTimestamp, startPrice, endTimestamp, endPrice, glmColor, thickness);
}

void BaseChart::addExtendedRayU()
{
	drawingsManager->addExtendedRayU();
}

void BaseChart::addHorizontalLine(double price, std::array<float, 4> color, unsigned int thickness)
{
	glm::vec4 glmColor(color[0], color[1], color[2], color[3]);
	drawingsManager->addHorizontalLine(price, glmColor, thickness);
}

void BaseChart::addHorizontalLineU()
{
	drawingsManager->addHorizontalLineU();
}

void BaseChart::addVerticalLine(double timestamp, std::array<float, 4> color, unsigned int thickness)
{
	glm::vec4 glmColor(color[0], color[1], color[2], color[3]);
	drawingsManager->addVerticalLine(timestamp, glmColor, thickness);
}

void BaseChart::addVerticalLineU()
{
	drawingsManager->addVerticalLineU();
}

void BaseChart::addRectangle(double startTimestamp, double startPrice, double endTimestamp, double endPrice,
	std::array<float, 4> color, unsigned int lineWidth, std::array<float, 4> fillColor)
{
	glm::vec4 glmColor(color[0], color[1], color[2], color[3]);
	glm::vec4 glmFillColor(fillColor[0], fillColor[1], fillColor[2], fillColor[3]);
	drawingsManager->addRectangle(startTimestamp, startPrice, endTimestamp, endPrice, glmColor, lineWidth, glmFillColor);
}

void BaseChart::addRectangleU()
{
	drawingsManager->addRectangleU();
}

int BaseChart::getSelectedDrawingIndex() const
{
	return drawingsManager->getSelectedDrawingIndex();
}

void BaseChart::clearDrawings()
{
	drawingsManager->clearDrawings();
}

void BaseChart::clearDrawing(int index)
{
	drawingsManager->clearDrawing(index);
}

void BaseChart::setAccStep(float step)
{
	psar->setAccelerationStep(step);
}

void BaseChart::setAccMax(float max)
{
	psar->setAccelerationMax(max);
}

void BaseChart::setPeriod(int period)
{
	ma->setPeriod(period);
}
#endif // !BINDINGS_BUILD
