#include "SZGLWidget.h"

#include <iostream>

SZGLWidget::SZGLWidget(QWidget* parent, int fps)
    : QOpenGLWidget(parent),
    scrollOffset(0), minScrollOffset(0), maxScrollOffset(0), mouseDragging(false), lastMouseX(0), dragSpeed(1.3f),
    scrollSpeed(0), scrollSpeedReductionFactor(0.98f),
    currentZoom(1.0f), maxZoomIn(1.2f), maxZoomOut(0.02f)
{
    frameTime = 1000 / fps;
    scrollInertiaTimer = new QTimer(this);
    connect(scrollInertiaTimer, &QTimer::timeout, this, &SZGLWidget::applyScrollInertia);
}

void SZGLWidget::initializeGL()
{

}

void SZGLWidget::mousePressEvent(QMouseEvent* event)
{
    if (event->button() == Qt::LeftButton)
    {
        mouseDragging = true;
        lastMouseX = event->pos().x();

        // reset speed and stop timer if clicked
        scrollInertiaTimer->stop();
        scrollSpeed = 0;
    }
}

void SZGLWidget::mouseMoveEvent(QMouseEvent* event)
{
    if (mouseDragging && !isModifyingDrawing())
    {
        int currentX = event->pos().x();
        int dx = (lastMouseX - currentX) * dragSpeed;
        scrollSpeed = dx;
        lastMouseX = currentX;
        scrollContentsBy(dx);
    }
}

void SZGLWidget::mouseReleaseEvent(QMouseEvent* event)
{
    if (event->button() == Qt::LeftButton)
    {
        mouseDragging = false;
        if (!isModifyingDrawing())
            scrollInertiaTimer->start(frameTime);
    }
}

void SZGLWidget::resizeGL(int w, int h)
{
    // Set scroll constraints
    minScrollOffset = -(0.4 * w);

	setCurrentState();
    updateMaxScrollOffset();
}


void SZGLWidget::wheelEvent(QWheelEvent* event) {
    float zoomFactor = 1.1f;
    float scaleFactor = (event->angleDelta().y() < 0) ? (1 / zoomFactor) : zoomFactor;

    int cursorPosX = event->position().x();

	float totSceneSize = getCandleTotWidth() * getDataLen();
    float dataPosBeforeZoom = (scrollOffset + cursorPosX) / totSceneSize;

    currentZoom *= scaleFactor;
    currentZoom = std::clamp(currentZoom, maxZoomOut, maxZoomIn);

    setCurrentState();
	updateMaxScrollOffset();

	// CandleTotWidth is changed after setCurrentState()
	totSceneSize = getCandleTotWidth() * getDataLen();
    setScrollOffset((dataPosBeforeZoom * totSceneSize) - cursorPosX);
}

void SZGLWidget::setupZoomAnimation()
{

}

void SZGLWidget::animateZoom()
{
}

void SZGLWidget::updateMaxScrollOffset()
{
	maxScrollOffset = (getDataLen() * getCandleTotWidth()) - (0.6 * width());
}

void SZGLWidget::setScrollOffset(int offset)
{
    scrollOffset = std::clamp(offset, minScrollOffset, maxScrollOffset);
    setCurrentState();
    update();
}

void SZGLWidget::scrollContentsBy(int dx)
{
    setScrollOffset(scrollOffset + dx);
}

void SZGLWidget::applyScrollInertia()
{
    if (std::abs(scrollSpeed) < 0.01)
    {
        scrollInertiaTimer->stop();
        scrollSpeed = 0;
        return;
    }
    
    scrollContentsBy(scrollSpeed);
    scrollSpeed *= scrollSpeedReductionFactor;
}


#include "SZGLWidget.moc"