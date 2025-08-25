#pragma once

#include <filesystem>
#include <functional>
#include <sstream>
#include <memory>
#include <string>
#include <vector>
#include <cmath>

#include <QtCore/QTimer>
#include <QtWidgets/QApplication>

#include <glm/gtc/matrix_transform.hpp>
#include <glm/matrix.hpp>

#include "renderer/Renderer.h"
#include "VerticalGridTime.h"
#include "SZGLWidget.h"
#include "structs.h"
#include "utils.h"

#include "libs/simdjson/simdjson.h"
#include "indicators/indicators.h"
#include "Drawings/DrawingsManager.h"

class BaseChart : public SZGLWidget
{
    Q_OBJECT

public:
    BaseChart(int timeframe, std::vector<Candle>& data, int fps = 144,  QWidget* parent = nullptr);
    BaseChart(std::string& filePath, int fps = 144, QWidget* parent = nullptr);
    ~BaseChart();

    std::unique_ptr<Renderer> renderer;

    int timeframe;
    int bottomRectHeight;
    int paddingTop, paddingBottom;
    float candleWidth, gap;
    
    std::vector<Candle> data;
    int alignmentOffset;
    static const unsigned int timezoneOffset;
    State currentState;

    // Price range animation
    QTimer* priceRangeAnimationTimer;
    bool priceRangeAnimationRunning;
    double currentPriceMin, currentPriceMax;
    double targetPriceMin , targetPriceMax;
    float  animationSpeed;
    
    // For grid
    std::unique_ptr<GridIntervalGenerator> intervalGenerator;
    std::function<void()> verticalGridCallback;
    double lastPriceInterval;
    int minHorizonalGrids, maxHorizonalGrids;
    std::map<double, float> gridPrices;

    // For cursor lines
    Vertex cursorPosition;
    int maxDecimalPlaces;

    // indicators
	std::unique_ptr<ParabolicSAR> psar;
    std::unique_ptr<MovingAverage> ma;

    // Manager for Drawings
	DrawingsManager* drawingsManager;

    // static utility functions
    static std::vector<Candle> readJsonFromFile(const std::string& filePath);
    static int readTimeframeFromJson(const std::string& filePath);

    // public utility funcs
    float priceToY(double price, int sceneHeight, double priceMin, double priceMax);
    double yToPrice(float y, int sceneHeight, double priceMin, double priceMax);
    float calcLocalCandleLeftFromIdx(int Idx);
    double timestampToX(unsigned long long timestamp);
    double xToTimestamp(float x);

protected:
    void initializeGL() override;
    void resizeGL(int w, int h) override;
    void paintGL() override;

    // For cursor lines
    void mousePressEvent(QMouseEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;

    // Set current state
    void setCurrentState() override;

    // For animation
    void animatePriceRange();
    void setupPriceRangeAnimation();

    // For Candles
    void updateVisibleCandles();

    // For grid
    void drawGrids();
    void drawHorizontalGrids();
    void drawVerticalGridsAligned();
    void drawVerticalGridsNonAligned();
    void drawPrice();
    double calculateHorizontalGridInterval(double dP, int minGridLines, int maxGridLines);

    // For cursor lines
    void drawCursorLines();
    float calcNearestCandleCenterToX();
    float calcNearestCandleToX();

    // Tooltip
    void drawToolTip();

    // utils
    int getAlignmentOffset(unsigned long long timestamp, int timeframe);
    std::pair<int, int> getCurrentlyVisibleRangeNoConstraints();
    unsigned long long getTimeFromIdxNoConstraints(int idx);

    // For data accesibility in SZGLWidget(parent)
    const unsigned int getDataLen() const override;
    const float getCandleTotWidth() const override;


	// For Drawings
	bool isModifyingDrawing() const override;

#ifdef BINDINGS_BUILD
public:
    // For Python bindings
    void addTrendLine(double startTimestamp, double startPrice, double endTimestamp, double endPrice,
        std::array<float, 4> color = { 1, 1, 1, 1 }, unsigned int thickness = 2);
    void addTrendLineU();
    void addExtendedRay(double startTimestamp, double startPrice, double endTimestamp, double endPrice,
        std::array<float, 4> color = { 1, 1, 1, 1 }, unsigned int thickness = 2);
    void addExtendedRayU();
    void addHorizontalLine(double price, std::array<float, 4> color = { 1, 1, 1, 1 }, unsigned int thickness = 3);
    void addHorizontalLineU();
    void addVerticalLine(double timestamp, std::array<float, 4> color = { 1, 1, 1, 1 }, unsigned int thickness = 3);
    void addVerticalLineU();
    void addRectangle(double startTimestamp, double startPrice, double endTimestamp, double endPrice,
        std::array<float, 4> color = { 1, 1, 1, 1 }, unsigned int lineWidth = 3, std::array<float, 4> fillColor = { 1,1,1,0.3 });
    void addRectangleU();

    int getSelectedDrawingIndex() const;

    void clearDrawings();
    void clearDrawing(int index);

    void setAccStep(float step);
    void setAccMax(float max);
    void setPeriod(int period);
#endif
};

