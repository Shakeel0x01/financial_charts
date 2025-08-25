#pragma once

#include "HorizontalLine.h"
#include "VerticalLine.h"
#include "ExtendedRay.h"
#include "TrendLine.h"
#include "Rectangle.h"

#include <memory>
#include <vector>
#include <limits>

class DrawingsManager 
{
public:
    DrawingsManager(BaseChart* chart);

    void addTrendLine(double startTimestamp, double startPrice, double endTimestamp, double endPrice, 
        glm::vec4 color = { 1, 1, 1, 1 }, unsigned int thickness = 2);
	void addTrendLineU();
    void addExtendedRay(double startTimestamp, double startPrice, double endTimestamp, double endPrice,
        glm::vec4 color = { 1, 1, 1, 1 }, unsigned int thickness = 2);
    void addExtendedRayU();
    void addHorizontalLine(double price, glm::vec4 color = { 1, 1, 1, 1 }, unsigned int thickness = 3);
	void addHorizontalLineU();
    void addVerticalLine(double timestamp, glm::vec4 color = { 1, 1, 1, 1 }, unsigned int thickness = 3);
	void addVerticalLineU();
    void addRectangle(double startTimestamp, double startPrice, double endTimestamp, double endPrice, 
        glm::vec4 color = { 1, 1, 1, 1 }, unsigned int lineWidth = 3, glm::vec4 fillColor = {1,1,1,0.3});
	void addRectangleU();

    void render();
    bool selectDrawing(float x, float y);
    void startDrag(double cursorChartX, double cursorChartY);
    void dragTo(double cursorChartX, double cursorChartY);
    void endDrag();
	void setHighlightedDrawing(int index, int highlighted);
    bool isDrawingMode() const;
    void addVertextoDrawing(double timestamp, double price);
    void modifyCurrentlyDrawingItemVertex(double timestamp, double price);
	void setModifying(bool modifying) { isModifying = modifying; }
	bool Modifying() const { return isModifying; }
	void setSelectedDrawingIndex(int index) { selectedDrawingIndex = index; }
    int getSelectedDrawingIndex() const { return selectedDrawingIndex; }
    void setSelectedPointIndex(int index) { selectedPointIndex = index; }
    int getSelectedPointIndex() const { return selectedPointIndex; }

	void clearDrawings() { m_drawings.clear(); }
    void clearDrawing(int index);

private:
    BaseChart* m_chart;
    std::vector<std::unique_ptr<Drawing>> m_drawings;
    unsigned int currentlyDrawingItemIdx;
	bool drawingMode = false;
    int vertexNeeded = -1, currentVertexIdx;

    int selectedDrawingIndex, selectedPointIndex;
	bool isModifying = false; // For dragging
};