#pragma once

#include <QtOpenGLWidgets/QOpenGLWidget>
#include <QtGui/QMouseEvent>
#include <QtGui/QWheelEvent>
#include <QtCore/QTimer>
#include <QtCore/Qt>
#include "structs.h"

class SZGLWidget : public QOpenGLWidget
{
    Q_OBJECT

private:

protected:
	void initializeGL() override;
	void mousePressEvent(QMouseEvent* event) override;
	void mouseMoveEvent(QMouseEvent* event) override;
	void mouseReleaseEvent(QMouseEvent* event) override;
    void resizeGL(int w, int h) override;
	void wheelEvent(QWheelEvent* event) override;
    virtual bool isModifyingDrawing() const { return false; }

	void setupZoomAnimation();
	void animateZoom();

public:
	SZGLWidget(QWidget* parent = nullptr, int fps = 144);

    // For horizontal scrolling
    int scrollOffset;
    int minScrollOffset;
    int maxScrollOffset;
    bool mouseDragging;
    int lastMouseX;
    float dragSpeed;

    // For Scroll inertia
    int frameTime;
    float scrollSpeed;
    QTimer* scrollInertiaTimer;
    float scrollSpeedReductionFactor;

    // For Zooming
    float currentZoom;
    float maxZoomIn;
    float maxZoomOut;

    void updateMaxScrollOffset();
	void setScrollOffset(int offset);
	void scrollContentsBy(int dx);
	void applyScrollInertia();

    virtual const unsigned int getDataLen() const = 0;
    virtual const float getCandleTotWidth() const = 0;
	virtual void setCurrentState() = 0;
};
