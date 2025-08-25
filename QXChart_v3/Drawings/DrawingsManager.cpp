#include "DrawingsManager.h"

#include "../BaseChart.h"

DrawingsManager::DrawingsManager(BaseChart* chart) : m_chart(chart) {
     //m_drawings.push_back(std::make_unique<Rectangle>(1744656300, 0.86875, 1744656960, 0.86803));
     //m_drawings.push_back(std::make_unique<TrendLine>(1744656600, 0.86875, 1744656960, 0.86803));//
     //m_drawings.push_back(std::make_unique<HorizontalLine>(0.86803));
     //m_drawings.push_back(std::make_unique<VerticalLine>(1744656300));
}

void DrawingsManager::addTrendLine(double startTimestamp, double startPrice, double endTimestamp,
    double endPrice, glm::vec4 color, unsigned int thickness )
{
    m_drawings.push_back(std::make_unique<TrendLine>(startTimestamp, startPrice, endTimestamp, endPrice, color, thickness));
    if (m_chart) m_chart->update();
}

void DrawingsManager::addTrendLineU()
{
	currentlyDrawingItemIdx = m_drawings.size();
    m_drawings.push_back(std::make_unique<TrendLine>(-1, -1, -1, -1));
    drawingMode = true;
    vertexNeeded = 2;
    currentVertexIdx = 0;
}

void DrawingsManager::addExtendedRay(double startTimestamp, double startPrice, double endTimestamp, double endPrice, glm::vec4 color, unsigned int thickness)
{
    m_drawings.push_back(std::make_unique<ExtendedRay>(startTimestamp, startPrice, endTimestamp, endPrice, color, thickness));
	if (m_chart) m_chart->update();
}

void DrawingsManager::addExtendedRayU()
{
    currentlyDrawingItemIdx = m_drawings.size();
    m_drawings.push_back(std::make_unique<ExtendedRay>(-1, -1, -1, -1));
    drawingMode = true;
    vertexNeeded = 2;
	currentVertexIdx = 0;
}

void DrawingsManager::addHorizontalLine(double price, glm::vec4 color, unsigned int thickness)
{
    m_drawings.push_back(std::make_unique<HorizontalLine>(price, color, thickness));
    if (m_chart) m_chart->update();
}

void DrawingsManager::addHorizontalLineU()
{
    currentlyDrawingItemIdx = m_drawings.size();
    m_drawings.push_back(std::make_unique<HorizontalLine>(-1));
    drawingMode = true;
    vertexNeeded = 1;
	currentVertexIdx = 0;
}

void DrawingsManager::addVerticalLine(double timestamp, glm::vec4 color, unsigned int thickness)
{
    m_drawings.push_back(std::make_unique<VerticalLine>(timestamp, color, thickness));
    if (m_chart) m_chart->update();
}

void DrawingsManager::addVerticalLineU()
{
    currentlyDrawingItemIdx = m_drawings.size();
    m_drawings.push_back(std::make_unique<VerticalLine>(-1));
    drawingMode = true;
    vertexNeeded = 1;
    currentVertexIdx = 0;
}

void DrawingsManager::addRectangle(double startTimestamp, double startPrice, double endTimestamp, double endPrice, 
    glm::vec4 color, unsigned int lineWidth, glm::vec4 fillColor)
{
    m_drawings.push_back(std::make_unique<Rectangle>(startTimestamp, startPrice, endTimestamp, endPrice, color, lineWidth, fillColor));
	if (m_chart) m_chart->update();
}

void DrawingsManager::addRectangleU()
{
    currentlyDrawingItemIdx = m_drawings.size();
    m_drawings.push_back(std::make_unique<Rectangle>(-1, -1, -1, -1));
    drawingMode = true;
    vertexNeeded = 2;
    currentVertexIdx = 0;
}

void DrawingsManager::render() {
    if (!m_chart || m_drawings.empty()) return;

    // Highlighting: Check cursor proximity
    int pointIndex;
    for (size_t i = 0; i < m_drawings.size(); ++i) 
    {
        if (m_drawings[i]->hitTest(m_chart->cursorPosition.x, m_chart->cursorPosition.y, m_chart, pointIndex))
        {
            if (m_drawings[i]->isHighlighted == 2)
            {

            }
            else
            {
                m_drawings[i]->setHighlighted(1);
            }
        }
        else
        {
            if (!(m_drawings[i]->isHighlighted == 2))
                m_drawings[i]->setHighlighted(0);
        }
    }

    // Render all drawings
    for (auto& drawing : m_drawings)
        drawing->render(m_chart);
}

bool DrawingsManager::selectDrawing(float x, float y/*, int& selectedIndex, int& pointIndex*/) {
    if (m_drawings.empty()) return false;

    //selectedIndex = -1;
    //pointIndex = -1;

    selectedDrawingIndex = -1;
    selectedPointIndex = -1;

    for (size_t i = 0; i < m_drawings.size(); ++i) 
    {
        int tempPointIndex;
        if (m_drawings[i]->hitTest(x, y, m_chart, tempPointIndex)) 
        {
            selectedDrawingIndex = static_cast<int>(i);
            selectedPointIndex = tempPointIndex;

            // preference is given to already selected drawing
            if (m_drawings[i]->isHighlighted == 2)
                break;
        }
    }
    return selectedDrawingIndex != -1;
}

void DrawingsManager::startDrag(/*int selectedIndex, int pointIndex, */double cursorChartX, double cursorChartY)
{
    if (selectedDrawingIndex >= 0 && selectedDrawingIndex < static_cast<int>(m_drawings.size()))
        m_drawings[selectedDrawingIndex]->startDrag(selectedPointIndex, cursorChartX, cursorChartY);
}

void DrawingsManager::dragTo(/*int selectedIndex, */double cursorChartX, double cursorChartY) 
{
    if (selectedDrawingIndex >= 0 && selectedDrawingIndex < static_cast<int>(m_drawings.size()))
        m_drawings[selectedDrawingIndex]->dragTo(cursorChartX, cursorChartY);
}

void DrawingsManager::endDrag(/*int selectedIndex*/) 
{
    if (selectedDrawingIndex >= 0 && selectedDrawingIndex < static_cast<int>(m_drawings.size()))
        m_drawings[selectedDrawingIndex]->endDrag();
}

void DrawingsManager::setHighlightedDrawing(int index, int highlighted)
{
    if (index >= 0 && index < static_cast<int>(m_drawings.size()))
        m_drawings[index]->setHighlighted(highlighted);
}

bool DrawingsManager::isDrawingMode() const
{
    return drawingMode;
}

void DrawingsManager::addVertextoDrawing(double timestamp, double price)
{
    m_drawings[currentlyDrawingItemIdx]->addVertex(currentVertexIdx, timestamp, price);
    currentVertexIdx++;
    if (vertexNeeded == currentVertexIdx)
        drawingMode = false;
}

void DrawingsManager::modifyCurrentlyDrawingItemVertex(double timestamp, double price)
{
    if (currentVertexIdx)
        m_drawings[currentlyDrawingItemIdx]->addVertex(currentVertexIdx, timestamp, price);
}

void DrawingsManager::clearDrawing(int index)
{
    if (index >= 0 && index < static_cast<int>(m_drawings.size()))
        m_drawings.erase(m_drawings.begin() + index);
}
