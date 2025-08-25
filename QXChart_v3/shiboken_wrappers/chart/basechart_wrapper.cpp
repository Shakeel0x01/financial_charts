
// default includes
#include <shiboken.h>

#define PYSIDE6_COMOPT_FULLNAME 1
#define PYSIDE6_COMOPT_COMPRESS 1
// TODO: #define PYSIDE6_COMOPT_FOLDING 1

#ifndef QT_NO_VERSION_TAGGING
#  define QT_NO_VERSION_TAGGING
#endif
#include <QtCore/QDebug>
#include <pysideqobject.h>
#include <pysidesignal.h>
#include <pysideproperty.h>
#include <signalmanager.h>
#include <pysidemetafunction.h>
#include <pysideqenum.h>
#include <pysideqmetatype.h>
#include <pysideutils.h>
#include <feature_select.h>
QT_WARNING_DISABLE_DEPRECATED


// module include
#include "chart_python.h"

// main header
#include "basechart_wrapper.h"

// Wrappers providing overrides
#include "szglwidget_wrapper.h"

// Wrappers
#include "szglwidget_wrapper.h"

#include <algorithm>
#include <cctype>
#include <cstring>
#include <iterator>
#include <set>
#include <type_traits>
#include <typeinfo>

// Native ---------------------------------------------------------

void BaseChartWrapper::pysideInitQtMetaTypes()
{
}

void BaseChartWrapper::resetPyMethodCache()
{
    std::fill_n(m_PyMethodCache, sizeof(m_PyMethodCache) / sizeof(m_PyMethodCache[0]), false);
}

BaseChartWrapper::BaseChartWrapper(int timeframe, ::std::vector<Candle> & data, int fps, ::QWidget * parent) : BaseChart(timeframe, data, fps, parent)
{
}

BaseChartWrapper::BaseChartWrapper(::std::string & filePath, int fps, ::QWidget * parent) : BaseChart(filePath, fps, parent)
{
}

void BaseChartWrapper::actionEvent(::QActionEvent * event)
{
    static const char *funcName = "actionEvent";
    static PyObject *nameCache[2] = {};
    Shiboken::GilState gil(false);
    Shiboken::AutoDecRef pyOverride(Sbk_GetPyOverride(this, gil, funcName, &m_PyMethodCache[0], nameCache));
    if (pyOverride.isNull()) {
        return this->::QWidget::actionEvent(event);
    }
    SZGLWidgetWrapper::sbk_o_actionEvent("BaseChart", funcName, gil, pyOverride, event);
}

void BaseChartWrapper::changeEvent(::QEvent * event)
{
    static const char *funcName = "changeEvent";
    static PyObject *nameCache[2] = {};
    Shiboken::GilState gil(false);
    Shiboken::AutoDecRef pyOverride(Sbk_GetPyOverride(this, gil, funcName, &m_PyMethodCache[1], nameCache));
    if (pyOverride.isNull()) {
        return this->::QWidget::changeEvent(event);
    }
    SZGLWidgetWrapper::sbk_o_changeEvent("BaseChart", funcName, gil, pyOverride, event);
}

void BaseChartWrapper::childEvent(::QChildEvent * event)
{
    static const char *funcName = "childEvent";
    static PyObject *nameCache[2] = {};
    Shiboken::GilState gil(false);
    Shiboken::AutoDecRef pyOverride(Sbk_GetPyOverride(this, gil, funcName, &m_PyMethodCache[2], nameCache));
    if (pyOverride.isNull()) {
        return this->::QObject::childEvent(event);
    }
    SZGLWidgetWrapper::sbk_o_childEvent("BaseChart", funcName, gil, pyOverride, event);
}

void BaseChartWrapper::closeEvent(::QCloseEvent * event)
{
    static const char *funcName = "closeEvent";
    static PyObject *nameCache[2] = {};
    Shiboken::GilState gil(false);
    Shiboken::AutoDecRef pyOverride(Sbk_GetPyOverride(this, gil, funcName, &m_PyMethodCache[3], nameCache));
    if (pyOverride.isNull()) {
        return this->::QWidget::closeEvent(event);
    }
    SZGLWidgetWrapper::sbk_o_closeEvent("BaseChart", funcName, gil, pyOverride, event);
}

void BaseChartWrapper::connectNotify(const ::QMetaMethod & signal)
{
    static const char *funcName = "connectNotify";
    static PyObject *nameCache[2] = {};
    Shiboken::GilState gil(false);
    Shiboken::AutoDecRef pyOverride(Sbk_GetPyOverride(this, gil, funcName, &m_PyMethodCache[4], nameCache));
    if (pyOverride.isNull()) {
        return this->::QObject::connectNotify(signal);
    }
    SZGLWidgetWrapper::sbk_o_connectNotify("BaseChart", funcName, gil, pyOverride, signal);
}

void BaseChartWrapper::contextMenuEvent(::QContextMenuEvent * event)
{
    static const char *funcName = "contextMenuEvent";
    static PyObject *nameCache[2] = {};
    Shiboken::GilState gil(false);
    Shiboken::AutoDecRef pyOverride(Sbk_GetPyOverride(this, gil, funcName, &m_PyMethodCache[5], nameCache));
    if (pyOverride.isNull()) {
        return this->::QWidget::contextMenuEvent(event);
    }
    SZGLWidgetWrapper::sbk_o_contextMenuEvent("BaseChart", funcName, gil, pyOverride, event);
}

void BaseChartWrapper::customEvent(::QEvent * event)
{
    static const char *funcName = "customEvent";
    static PyObject *nameCache[2] = {};
    Shiboken::GilState gil(false);
    Shiboken::AutoDecRef pyOverride(Sbk_GetPyOverride(this, gil, funcName, &m_PyMethodCache[6], nameCache));
    if (pyOverride.isNull()) {
        return this->::QObject::customEvent(event);
    }
    SZGLWidgetWrapper::sbk_o_customEvent("BaseChart", funcName, gil, pyOverride, event);
}

int BaseChartWrapper::devType() const
{
    static const char *funcName = "devType";
    static PyObject *nameCache[2] = {};
    Shiboken::GilState gil(false);
    Shiboken::AutoDecRef pyOverride(Sbk_GetPyOverride(this, gil, funcName, &m_PyMethodCache[7], nameCache));
    if (pyOverride.isNull()) {
        return this->::QWidget::devType();
    }
    return SZGLWidgetWrapper::sbk_o_devType("BaseChart", funcName, gil, pyOverride);
}

void BaseChartWrapper::disconnectNotify(const ::QMetaMethod & signal)
{
    static const char *funcName = "disconnectNotify";
    static PyObject *nameCache[2] = {};
    Shiboken::GilState gil(false);
    Shiboken::AutoDecRef pyOverride(Sbk_GetPyOverride(this, gil, funcName, &m_PyMethodCache[8], nameCache));
    if (pyOverride.isNull()) {
        return this->::QObject::disconnectNotify(signal);
    }
    SZGLWidgetWrapper::sbk_o_connectNotify("BaseChart", funcName, gil, pyOverride, signal);
}

void BaseChartWrapper::dragEnterEvent(::QDragEnterEvent * event)
{
    static const char *funcName = "dragEnterEvent";
    static PyObject *nameCache[2] = {};
    Shiboken::GilState gil(false);
    Shiboken::AutoDecRef pyOverride(Sbk_GetPyOverride(this, gil, funcName, &m_PyMethodCache[9], nameCache));
    if (pyOverride.isNull()) {
        return this->::QWidget::dragEnterEvent(event);
    }
    SZGLWidgetWrapper::sbk_o_dragEnterEvent("BaseChart", funcName, gil, pyOverride, event);
}

void BaseChartWrapper::dragLeaveEvent(::QDragLeaveEvent * event)
{
    static const char *funcName = "dragLeaveEvent";
    static PyObject *nameCache[2] = {};
    Shiboken::GilState gil(false);
    Shiboken::AutoDecRef pyOverride(Sbk_GetPyOverride(this, gil, funcName, &m_PyMethodCache[10], nameCache));
    if (pyOverride.isNull()) {
        return this->::QWidget::dragLeaveEvent(event);
    }
    SZGLWidgetWrapper::sbk_o_dragLeaveEvent("BaseChart", funcName, gil, pyOverride, event);
}

void BaseChartWrapper::dragMoveEvent(::QDragMoveEvent * event)
{
    static const char *funcName = "dragMoveEvent";
    static PyObject *nameCache[2] = {};
    Shiboken::GilState gil(false);
    Shiboken::AutoDecRef pyOverride(Sbk_GetPyOverride(this, gil, funcName, &m_PyMethodCache[11], nameCache));
    if (pyOverride.isNull()) {
        return this->::QWidget::dragMoveEvent(event);
    }
    SZGLWidgetWrapper::sbk_o_dragMoveEvent("BaseChart", funcName, gil, pyOverride, event);
}

void BaseChartWrapper::dropEvent(::QDropEvent * event)
{
    static const char *funcName = "dropEvent";
    static PyObject *nameCache[2] = {};
    Shiboken::GilState gil(false);
    Shiboken::AutoDecRef pyOverride(Sbk_GetPyOverride(this, gil, funcName, &m_PyMethodCache[12], nameCache));
    if (pyOverride.isNull()) {
        return this->::QWidget::dropEvent(event);
    }
    SZGLWidgetWrapper::sbk_o_dropEvent("BaseChart", funcName, gil, pyOverride, event);
}

void BaseChartWrapper::enterEvent(::QEnterEvent * event)
{
    static const char *funcName = "enterEvent";
    static PyObject *nameCache[2] = {};
    Shiboken::GilState gil(false);
    Shiboken::AutoDecRef pyOverride(Sbk_GetPyOverride(this, gil, funcName, &m_PyMethodCache[13], nameCache));
    if (pyOverride.isNull()) {
        return this->::QWidget::enterEvent(event);
    }
    SZGLWidgetWrapper::sbk_o_enterEvent("BaseChart", funcName, gil, pyOverride, event);
}

bool BaseChartWrapper::event(::QEvent * e)
{
    static const char *funcName = "event";
    static PyObject *nameCache[2] = {};
    Shiboken::GilState gil(false);
    Shiboken::AutoDecRef pyOverride(Sbk_GetPyOverride(this, gil, funcName, &m_PyMethodCache[14], nameCache));
    if (pyOverride.isNull()) {
        return this->::QOpenGLWidget::event(e);
    }
    return SZGLWidgetWrapper::sbk_o_event("BaseChart", funcName, gil, pyOverride, e);
}

bool BaseChartWrapper::eventFilter(::QObject * watched, ::QEvent * event)
{
    static const char *funcName = "eventFilter";
    static PyObject *nameCache[2] = {};
    Shiboken::GilState gil(false);
    Shiboken::AutoDecRef pyOverride(Sbk_GetPyOverride(this, gil, funcName, &m_PyMethodCache[15], nameCache));
    if (pyOverride.isNull()) {
        return this->::QObject::eventFilter(watched, event);
    }
    return SZGLWidgetWrapper::sbk_o_eventFilter("BaseChart", funcName, gil, pyOverride, watched, event);
}

void BaseChartWrapper::focusInEvent(::QFocusEvent * event)
{
    static const char *funcName = "focusInEvent";
    static PyObject *nameCache[2] = {};
    Shiboken::GilState gil(false);
    Shiboken::AutoDecRef pyOverride(Sbk_GetPyOverride(this, gil, funcName, &m_PyMethodCache[16], nameCache));
    if (pyOverride.isNull()) {
        return this->::QWidget::focusInEvent(event);
    }
    SZGLWidgetWrapper::sbk_o_focusInEvent("BaseChart", funcName, gil, pyOverride, event);
}

bool BaseChartWrapper::focusNextPrevChild(bool next)
{
    static const char *funcName = "focusNextPrevChild";
    static PyObject *nameCache[2] = {};
    Shiboken::GilState gil(false);
    Shiboken::AutoDecRef pyOverride(Sbk_GetPyOverride(this, gil, funcName, &m_PyMethodCache[17], nameCache));
    if (pyOverride.isNull()) {
        return this->::QWidget::focusNextPrevChild(next);
    }
    return SZGLWidgetWrapper::sbk_o_focusNextPrevChild("BaseChart", funcName, gil, pyOverride, next);
}

void BaseChartWrapper::focusOutEvent(::QFocusEvent * event)
{
    static const char *funcName = "focusOutEvent";
    static PyObject *nameCache[2] = {};
    Shiboken::GilState gil(false);
    Shiboken::AutoDecRef pyOverride(Sbk_GetPyOverride(this, gil, funcName, &m_PyMethodCache[18], nameCache));
    if (pyOverride.isNull()) {
        return this->::QWidget::focusOutEvent(event);
    }
    SZGLWidgetWrapper::sbk_o_focusOutEvent("BaseChart", funcName, gil, pyOverride, event);
}

const float BaseChartWrapper::getCandleTotWidth() const
{
    static const char *funcName = "getCandleTotWidth";
    static PyObject *nameCache[2] = {};
    Shiboken::GilState gil(false);
    Shiboken::AutoDecRef pyOverride(Sbk_GetPyOverride(this, gil, funcName, &m_PyMethodCache[19], nameCache));
    if (pyOverride.isNull()) {
        return this->::BaseChart::getCandleTotWidth();
    }
    return SZGLWidgetWrapper::sbk_o_getCandleTotWidth("BaseChart", funcName, gil, pyOverride);
}

const unsigned int BaseChartWrapper::getDataLen() const
{
    static const char *funcName = "getDataLen";
    static PyObject *nameCache[2] = {};
    Shiboken::GilState gil(false);
    Shiboken::AutoDecRef pyOverride(Sbk_GetPyOverride(this, gil, funcName, &m_PyMethodCache[20], nameCache));
    if (pyOverride.isNull()) {
        return this->::BaseChart::getDataLen();
    }
    return SZGLWidgetWrapper::sbk_o_getDataLen("BaseChart", funcName, gil, pyOverride);
}

bool BaseChartWrapper::hasHeightForWidth() const
{
    static const char *funcName = "hasHeightForWidth";
    static PyObject *nameCache[2] = {};
    Shiboken::GilState gil(false);
    Shiboken::AutoDecRef pyOverride(Sbk_GetPyOverride(this, gil, funcName, &m_PyMethodCache[21], nameCache));
    if (pyOverride.isNull()) {
        return this->::QWidget::hasHeightForWidth();
    }
    return SZGLWidgetWrapper::sbk_o_hasHeightForWidth("BaseChart", funcName, gil, pyOverride);
}

int BaseChartWrapper::heightForWidth(int arg__1) const
{
    static const char *funcName = "heightForWidth";
    static PyObject *nameCache[2] = {};
    Shiboken::GilState gil(false);
    Shiboken::AutoDecRef pyOverride(Sbk_GetPyOverride(this, gil, funcName, &m_PyMethodCache[22], nameCache));
    if (pyOverride.isNull()) {
        return this->::QWidget::heightForWidth(arg__1);
    }
    return SZGLWidgetWrapper::sbk_o_heightForWidth("BaseChart", funcName, gil, pyOverride, arg__1);
}

void BaseChartWrapper::hideEvent(::QHideEvent * event)
{
    static const char *funcName = "hideEvent";
    static PyObject *nameCache[2] = {};
    Shiboken::GilState gil(false);
    Shiboken::AutoDecRef pyOverride(Sbk_GetPyOverride(this, gil, funcName, &m_PyMethodCache[23], nameCache));
    if (pyOverride.isNull()) {
        return this->::QWidget::hideEvent(event);
    }
    SZGLWidgetWrapper::sbk_o_hideEvent("BaseChart", funcName, gil, pyOverride, event);
}

void BaseChartWrapper::initPainter(::QPainter * painter) const
{
    static const char *funcName = "initPainter";
    static PyObject *nameCache[2] = {};
    Shiboken::GilState gil(false);
    Shiboken::AutoDecRef pyOverride(Sbk_GetPyOverride(this, gil, funcName, &m_PyMethodCache[24], nameCache));
    if (pyOverride.isNull()) {
        return this->::QWidget::initPainter(painter);
    }
    SZGLWidgetWrapper::sbk_o_initPainter("BaseChart", funcName, gil, pyOverride, painter);
}

void BaseChartWrapper::initializeGL()
{
    static const char *funcName = "initializeGL";
    static PyObject *nameCache[2] = {};
    Shiboken::GilState gil(false);
    Shiboken::AutoDecRef pyOverride(Sbk_GetPyOverride(this, gil, funcName, &m_PyMethodCache[25], nameCache));
    if (pyOverride.isNull()) {
        return this->::BaseChart::initializeGL();
    }
    SZGLWidgetWrapper::sbk_o_initializeGL("BaseChart", funcName, gil, pyOverride);
}

void BaseChartWrapper::inputMethodEvent(::QInputMethodEvent * event)
{
    static const char *funcName = "inputMethodEvent";
    static PyObject *nameCache[2] = {};
    Shiboken::GilState gil(false);
    Shiboken::AutoDecRef pyOverride(Sbk_GetPyOverride(this, gil, funcName, &m_PyMethodCache[26], nameCache));
    if (pyOverride.isNull()) {
        return this->::QWidget::inputMethodEvent(event);
    }
    SZGLWidgetWrapper::sbk_o_inputMethodEvent("BaseChart", funcName, gil, pyOverride, event);
}

::QVariant BaseChartWrapper::inputMethodQuery(::Qt::InputMethodQuery arg__1) const
{
    static const char *funcName = "inputMethodQuery";
    static PyObject *nameCache[2] = {};
    Shiboken::GilState gil(false);
    Shiboken::AutoDecRef pyOverride(Sbk_GetPyOverride(this, gil, funcName, &m_PyMethodCache[27], nameCache));
    if (pyOverride.isNull()) {
        return this->::QWidget::inputMethodQuery(arg__1);
    }
    return SZGLWidgetWrapper::sbk_o_inputMethodQuery("BaseChart", funcName, gil, pyOverride, arg__1);
}

bool BaseChartWrapper::isModifyingDrawing() const
{
    static const char *funcName = "isModifyingDrawing";
    static PyObject *nameCache[2] = {};
    Shiboken::GilState gil(false);
    Shiboken::AutoDecRef pyOverride(Sbk_GetPyOverride(this, gil, funcName, &m_PyMethodCache[28], nameCache));
    if (pyOverride.isNull()) {
        return this->::BaseChart::isModifyingDrawing();
    }
    return SZGLWidgetWrapper::sbk_o_hasHeightForWidth("BaseChart", funcName, gil, pyOverride);
}

void BaseChartWrapper::keyPressEvent(::QKeyEvent * event)
{
    static const char *funcName = "keyPressEvent";
    static PyObject *nameCache[2] = {};
    Shiboken::GilState gil(false);
    Shiboken::AutoDecRef pyOverride(Sbk_GetPyOverride(this, gil, funcName, &m_PyMethodCache[29], nameCache));
    if (pyOverride.isNull()) {
        return this->::QWidget::keyPressEvent(event);
    }
    SZGLWidgetWrapper::sbk_o_keyPressEvent("BaseChart", funcName, gil, pyOverride, event);
}

void BaseChartWrapper::keyReleaseEvent(::QKeyEvent * event)
{
    static const char *funcName = "keyReleaseEvent";
    static PyObject *nameCache[2] = {};
    Shiboken::GilState gil(false);
    Shiboken::AutoDecRef pyOverride(Sbk_GetPyOverride(this, gil, funcName, &m_PyMethodCache[30], nameCache));
    if (pyOverride.isNull()) {
        return this->::QWidget::keyReleaseEvent(event);
    }
    SZGLWidgetWrapper::sbk_o_keyReleaseEvent("BaseChart", funcName, gil, pyOverride, event);
}

void BaseChartWrapper::leaveEvent(::QEvent * event)
{
    static const char *funcName = "leaveEvent";
    static PyObject *nameCache[2] = {};
    Shiboken::GilState gil(false);
    Shiboken::AutoDecRef pyOverride(Sbk_GetPyOverride(this, gil, funcName, &m_PyMethodCache[31], nameCache));
    if (pyOverride.isNull()) {
        return this->::QWidget::leaveEvent(event);
    }
    SZGLWidgetWrapper::sbk_o_leaveEvent("BaseChart", funcName, gil, pyOverride, event);
}

int BaseChartWrapper::metric(::QPaintDevice::PaintDeviceMetric metric) const
{
    static const char *funcName = "metric";
    static PyObject *nameCache[2] = {};
    Shiboken::GilState gil(false);
    Shiboken::AutoDecRef pyOverride(Sbk_GetPyOverride(this, gil, funcName, &m_PyMethodCache[32], nameCache));
    if (pyOverride.isNull()) {
        return this->::QOpenGLWidget::metric(metric);
    }
    return SZGLWidgetWrapper::sbk_o_metric("BaseChart", funcName, gil, pyOverride, metric);
}

::QSize BaseChartWrapper::minimumSizeHint() const
{
    // This method belongs to a property.
    static const char *funcName = "1:minimumSizeHint";
    static PyObject *nameCache[2] = {};
    Shiboken::GilState gil(false);
    Shiboken::AutoDecRef pyOverride(Sbk_GetPyOverride(this, gil, funcName, &m_PyMethodCache[33], nameCache));
    if (pyOverride.isNull()) {
        return this->::QWidget::minimumSizeHint();
    }
    return SZGLWidgetWrapper::sbk_o_minimumSizeHint("BaseChart", funcName, gil, pyOverride);
}

void BaseChartWrapper::mouseDoubleClickEvent(::QMouseEvent * event)
{
    static const char *funcName = "mouseDoubleClickEvent";
    static PyObject *nameCache[2] = {};
    Shiboken::GilState gil(false);
    Shiboken::AutoDecRef pyOverride(Sbk_GetPyOverride(this, gil, funcName, &m_PyMethodCache[34], nameCache));
    if (pyOverride.isNull()) {
        return this->::QWidget::mouseDoubleClickEvent(event);
    }
    SZGLWidgetWrapper::sbk_o_mouseDoubleClickEvent("BaseChart", funcName, gil, pyOverride, event);
}

void BaseChartWrapper::mouseMoveEvent(::QMouseEvent * event)
{
    static const char *funcName = "mouseMoveEvent";
    static PyObject *nameCache[2] = {};
    Shiboken::GilState gil(false);
    Shiboken::AutoDecRef pyOverride(Sbk_GetPyOverride(this, gil, funcName, &m_PyMethodCache[35], nameCache));
    if (pyOverride.isNull()) {
        return this->::BaseChart::mouseMoveEvent(event);
    }
    SZGLWidgetWrapper::sbk_o_mouseMoveEvent("BaseChart", funcName, gil, pyOverride, event);
}

void BaseChartWrapper::mousePressEvent(::QMouseEvent * event)
{
    static const char *funcName = "mousePressEvent";
    static PyObject *nameCache[2] = {};
    Shiboken::GilState gil(false);
    Shiboken::AutoDecRef pyOverride(Sbk_GetPyOverride(this, gil, funcName, &m_PyMethodCache[36], nameCache));
    if (pyOverride.isNull()) {
        return this->::BaseChart::mousePressEvent(event);
    }
    SZGLWidgetWrapper::sbk_o_mousePressEvent("BaseChart", funcName, gil, pyOverride, event);
}

void BaseChartWrapper::mouseReleaseEvent(::QMouseEvent * event)
{
    static const char *funcName = "mouseReleaseEvent";
    static PyObject *nameCache[2] = {};
    Shiboken::GilState gil(false);
    Shiboken::AutoDecRef pyOverride(Sbk_GetPyOverride(this, gil, funcName, &m_PyMethodCache[37], nameCache));
    if (pyOverride.isNull()) {
        return this->::BaseChart::mouseReleaseEvent(event);
    }
    SZGLWidgetWrapper::sbk_o_mouseReleaseEvent("BaseChart", funcName, gil, pyOverride, event);
}

void BaseChartWrapper::moveEvent(::QMoveEvent * event)
{
    static const char *funcName = "moveEvent";
    static PyObject *nameCache[2] = {};
    Shiboken::GilState gil(false);
    Shiboken::AutoDecRef pyOverride(Sbk_GetPyOverride(this, gil, funcName, &m_PyMethodCache[38], nameCache));
    if (pyOverride.isNull()) {
        return this->::QWidget::moveEvent(event);
    }
    SZGLWidgetWrapper::sbk_o_moveEvent("BaseChart", funcName, gil, pyOverride, event);
}

bool BaseChartWrapper::nativeEvent(const ::QByteArray & eventType, void * message, ::qintptr * result)
{
    static const char *funcName = "nativeEvent";
    static PyObject *nameCache[2] = {};
    Shiboken::GilState gil(false);
    Shiboken::AutoDecRef pyOverride(Sbk_GetPyOverride(this, gil, funcName, &m_PyMethodCache[39], nameCache));
    if (pyOverride.isNull()) {
        return this->::QWidget::nativeEvent(eventType, message, result);
    }
    return SZGLWidgetWrapper::sbk_o_nativeEvent("BaseChart", funcName, gil, pyOverride, eventType, message, result);
}

::QPaintEngine * BaseChartWrapper::paintEngine() const
{
    static const char *funcName = "paintEngine";
    static PyObject *nameCache[2] = {};
    Shiboken::GilState gil(false);
    Shiboken::AutoDecRef pyOverride(Sbk_GetPyOverride(this, gil, funcName, &m_PyMethodCache[40], nameCache));
    if (pyOverride.isNull()) {
        return this->::QOpenGLWidget::paintEngine();
    }
    return SZGLWidgetWrapper::sbk_o_paintEngine("BaseChart", funcName, gil, pyOverride);
}

void BaseChartWrapper::paintEvent(::QPaintEvent * e)
{
    static const char *funcName = "paintEvent";
    static PyObject *nameCache[2] = {};
    Shiboken::GilState gil(false);
    Shiboken::AutoDecRef pyOverride(Sbk_GetPyOverride(this, gil, funcName, &m_PyMethodCache[41], nameCache));
    if (pyOverride.isNull()) {
        return this->::QOpenGLWidget::paintEvent(e);
    }
    SZGLWidgetWrapper::sbk_o_paintEvent("BaseChart", funcName, gil, pyOverride, e);
}

void BaseChartWrapper::paintGL()
{
    static const char *funcName = "paintGL";
    static PyObject *nameCache[2] = {};
    Shiboken::GilState gil(false);
    Shiboken::AutoDecRef pyOverride(Sbk_GetPyOverride(this, gil, funcName, &m_PyMethodCache[42], nameCache));
    if (pyOverride.isNull()) {
        return this->::BaseChart::paintGL();
    }
    SZGLWidgetWrapper::sbk_o_initializeGL("BaseChart", funcName, gil, pyOverride);
}

::QPaintDevice * BaseChartWrapper::redirected(::QPoint * p) const
{
    static const char *funcName = "redirected";
    static PyObject *nameCache[2] = {};
    Shiboken::GilState gil(false);
    Shiboken::AutoDecRef pyOverride(Sbk_GetPyOverride(this, gil, funcName, &m_PyMethodCache[43], nameCache));
    if (pyOverride.isNull()) {
        return this->::QOpenGLWidget::redirected(p);
    }
    return SZGLWidgetWrapper::sbk_o_redirected("BaseChart", funcName, gil, pyOverride, p);
}

void BaseChartWrapper::resizeEvent(::QResizeEvent * e)
{
    static const char *funcName = "resizeEvent";
    static PyObject *nameCache[2] = {};
    Shiboken::GilState gil(false);
    Shiboken::AutoDecRef pyOverride(Sbk_GetPyOverride(this, gil, funcName, &m_PyMethodCache[44], nameCache));
    if (pyOverride.isNull()) {
        return this->::QOpenGLWidget::resizeEvent(e);
    }
    SZGLWidgetWrapper::sbk_o_resizeEvent("BaseChart", funcName, gil, pyOverride, e);
}

void BaseChartWrapper::resizeGL(int w, int h)
{
    static const char *funcName = "resizeGL";
    static PyObject *nameCache[2] = {};
    Shiboken::GilState gil(false);
    Shiboken::AutoDecRef pyOverride(Sbk_GetPyOverride(this, gil, funcName, &m_PyMethodCache[45], nameCache));
    if (pyOverride.isNull()) {
        return this->::BaseChart::resizeGL(w, h);
    }
    SZGLWidgetWrapper::sbk_o_resizeGL("BaseChart", funcName, gil, pyOverride, w, h);
}

void BaseChartWrapper::setCurrentState()
{
    static const char *funcName = "setCurrentState";
    static PyObject *nameCache[2] = {};
    Shiboken::GilState gil(false);
    Shiboken::AutoDecRef pyOverride(Sbk_GetPyOverride(this, gil, funcName, &m_PyMethodCache[46], nameCache));
    if (pyOverride.isNull()) {
        return this->::BaseChart::setCurrentState();
    }
    SZGLWidgetWrapper::sbk_o_initializeGL("BaseChart", funcName, gil, pyOverride);
}

void BaseChartWrapper::setVisible(bool visible)
{
    // This method belongs to a property.
    static const char *funcName = "2:setVisible";
    static PyObject *nameCache[2] = {};
    Shiboken::GilState gil(false);
    Shiboken::AutoDecRef pyOverride(Sbk_GetPyOverride(this, gil, funcName, &m_PyMethodCache[47], nameCache));
    if (pyOverride.isNull()) {
        return this->::QWidget::setVisible(visible);
    }
    SZGLWidgetWrapper::sbk_o_setVisible("BaseChart", funcName, gil, pyOverride, visible);
}

::QPainter * BaseChartWrapper::sharedPainter() const
{
    static const char *funcName = "sharedPainter";
    static PyObject *nameCache[2] = {};
    Shiboken::GilState gil(false);
    Shiboken::AutoDecRef pyOverride(Sbk_GetPyOverride(this, gil, funcName, &m_PyMethodCache[48], nameCache));
    if (pyOverride.isNull()) {
        return this->::QWidget::sharedPainter();
    }
    return SZGLWidgetWrapper::sbk_o_sharedPainter("BaseChart", funcName, gil, pyOverride);
}

void BaseChartWrapper::showEvent(::QShowEvent * event)
{
    static const char *funcName = "showEvent";
    static PyObject *nameCache[2] = {};
    Shiboken::GilState gil(false);
    Shiboken::AutoDecRef pyOverride(Sbk_GetPyOverride(this, gil, funcName, &m_PyMethodCache[49], nameCache));
    if (pyOverride.isNull()) {
        return this->::QWidget::showEvent(event);
    }
    SZGLWidgetWrapper::sbk_o_showEvent("BaseChart", funcName, gil, pyOverride, event);
}

::QSize BaseChartWrapper::sizeHint() const
{
    // This method belongs to a property.
    static const char *funcName = "1:sizeHint";
    static PyObject *nameCache[2] = {};
    Shiboken::GilState gil(false);
    Shiboken::AutoDecRef pyOverride(Sbk_GetPyOverride(this, gil, funcName, &m_PyMethodCache[50], nameCache));
    if (pyOverride.isNull()) {
        return this->::QWidget::sizeHint();
    }
    return SZGLWidgetWrapper::sbk_o_minimumSizeHint("BaseChart", funcName, gil, pyOverride);
}

void BaseChartWrapper::tabletEvent(::QTabletEvent * event)
{
    static const char *funcName = "tabletEvent";
    static PyObject *nameCache[2] = {};
    Shiboken::GilState gil(false);
    Shiboken::AutoDecRef pyOverride(Sbk_GetPyOverride(this, gil, funcName, &m_PyMethodCache[51], nameCache));
    if (pyOverride.isNull()) {
        return this->::QWidget::tabletEvent(event);
    }
    SZGLWidgetWrapper::sbk_o_tabletEvent("BaseChart", funcName, gil, pyOverride, event);
}

void BaseChartWrapper::timerEvent(::QTimerEvent * event)
{
    static const char *funcName = "timerEvent";
    static PyObject *nameCache[2] = {};
    Shiboken::GilState gil(false);
    Shiboken::AutoDecRef pyOverride(Sbk_GetPyOverride(this, gil, funcName, &m_PyMethodCache[52], nameCache));
    if (pyOverride.isNull()) {
        return this->::QObject::timerEvent(event);
    }
    SZGLWidgetWrapper::sbk_o_timerEvent("BaseChart", funcName, gil, pyOverride, event);
}

void BaseChartWrapper::wheelEvent(::QWheelEvent * event)
{
    static const char *funcName = "wheelEvent";
    static PyObject *nameCache[2] = {};
    Shiboken::GilState gil(false);
    Shiboken::AutoDecRef pyOverride(Sbk_GetPyOverride(this, gil, funcName, &m_PyMethodCache[53], nameCache));
    if (pyOverride.isNull()) {
        return this->::SZGLWidget::wheelEvent(event);
    }
    SZGLWidgetWrapper::sbk_o_wheelEvent("BaseChart", funcName, gil, pyOverride, event);
}

const QMetaObject *BaseChartWrapper::metaObject() const
{
    if (QObject::d_ptr->metaObject != nullptr)
        return QObject::d_ptr->dynamicMetaObject();
    SbkObject *pySelf = Shiboken::BindingManager::instance().retrieveWrapper(this);
    if (pySelf == nullptr)
        return BaseChart::metaObject();
    return PySide::SignalManager::retrieveMetaObject(reinterpret_cast<PyObject *>(pySelf));
}

int BaseChartWrapper::qt_metacall(QMetaObject::Call call, int id, void **args)
{
    int result = BaseChart::qt_metacall(call, id, args);
    return result < 0 ? result : PySide::SignalManager::qt_metacall(this, call, id, args);
}

void *BaseChartWrapper::qt_metacast(const char *_clname)
{
    if (_clname == nullptr)
        return {};
    SbkObject *pySelf = Shiboken::BindingManager::instance().retrieveWrapper(this);
    if (pySelf != nullptr && PySide::inherits(Py_TYPE(pySelf), _clname))
        return static_cast<void *>(const_cast< BaseChartWrapper *>(this));
    return BaseChart::qt_metacast(_clname);
}

BaseChartWrapper::~BaseChartWrapper()
{
    SbkObject *wrapper = Shiboken::BindingManager::instance().retrieveWrapper(this);
    Shiboken::Object::destroy(wrapper, this);
}

// Target ---------------------------------------------------------

extern "C" {
static int
Sbk_BaseChart_Init(PyObject *self, PyObject *args, PyObject *kwds)
{
    SBK_UNUSED(kwds)
    auto *sbkSelf = reinterpret_cast<SbkObject *>(self);
    PySide::Feature::Select(self);
    if (Shiboken::Object::isUserType(self) && !Shiboken::ObjectType::canCallConstructor(self->ob_type, Shiboken::SbkType< ::BaseChart >()))
        return -1;

    BaseChartWrapper *cptr{};
    Shiboken::AutoDecRef errInfo{};
    Shiboken::PythonContextMarker pcm;
    int overloadId = -1;
    Shiboken::Conversions::PythonToCppConversion pythonToCpp[4];
    SBK_UNUSED(pythonToCpp)
    const Py_ssize_t numArgs = PyTuple_Size(args);
    SBK_UNUSED(numArgs)
    PyObject *pyArgs[] = {nullptr, nullptr, nullptr, nullptr};

    // invalid argument lengths

    if (PyArg_ParseTuple(args, "|OOOO:BaseChart", &(pyArgs[0]), &(pyArgs[1]), &(pyArgs[2]), &(pyArgs[3])) == 0)
        return -1;


    // Overloaded function decisor
    // 0: BaseChart::BaseChart(int,std::vector<Candle>&,int=,QWidget*=)
    // 1: BaseChart::BaseChart(std::string&,int=,QWidget*=)
    if (numArgs >= 1
        && (pythonToCpp[0] = Shiboken::Conversions::pythonToCppConversion(Shiboken::Conversions::PrimitiveTypeConverter<std::string>(), (pyArgs[0])))) {
        if (numArgs == 1) {
            overloadId = 1; // BaseChart(std::string&,int,QWidget*)
        } else if (numArgs >= 2
            && (pythonToCpp[1] = Shiboken::Conversions::pythonToCppConversion(Shiboken::Conversions::PrimitiveTypeConverter<int>(), (pyArgs[1])))) {
            if (numArgs == 2) {
                overloadId = 1; // BaseChart(std::string&,int,QWidget*)
            } else if (numArgs >= 3
                && (pythonToCpp[2] = Shiboken::Conversions::pythonToCppPointerConversion(Shiboken::Module::get(SbkPySide6_QtWidgetsTypeStructs[SBK_QWidget_IDX]), (pyArgs[2])))) {
                overloadId = 1; // BaseChart(std::string&,int,QWidget*)
            }
        }
    } else if (numArgs >= 2
        && (pythonToCpp[0] = Shiboken::Conversions::pythonToCppConversion(Shiboken::Conversions::PrimitiveTypeConverter<int>(), (pyArgs[0])))
        && (pythonToCpp[1] = Shiboken::Conversions::pythonToCppConversion(SbkchartTypeConverters[SBK_chart_std_vector_Candle_IDX], (pyArgs[1])))) {
        if (numArgs == 2) {
            overloadId = 0; // BaseChart(int,std::vector<Candle>&,int,QWidget*)
        } else if (numArgs >= 3
            && (pythonToCpp[2] = Shiboken::Conversions::pythonToCppConversion(Shiboken::Conversions::PrimitiveTypeConverter<int>(), (pyArgs[2])))) {
            if (numArgs == 3) {
                overloadId = 0; // BaseChart(int,std::vector<Candle>&,int,QWidget*)
            } else if (numArgs >= 4
                && (pythonToCpp[3] = Shiboken::Conversions::pythonToCppPointerConversion(Shiboken::Module::get(SbkPySide6_QtWidgetsTypeStructs[SBK_QWidget_IDX]), (pyArgs[3])))) {
                overloadId = 0; // BaseChart(int,std::vector<Candle>&,int,QWidget*)
            }
        }
    }

    // Function signature not found.
    if (overloadId == -1)
        return Shiboken::returnWrongArguments_MinusOne(args, "__init__", errInfo, SbkchartTypeStructs[SBK_BaseChart_IDX]);


    // PyMI support
    bool usesPyMI = Shiboken::callInheritedInit(self, args, kwds, SbkchartTypeStructs[SBK_BaseChart_IDX]);
    if (Shiboken::Errors::occurred() != nullptr)
        return -1;

    // Call function/method
    switch (overloadId) {
        case 0: // BaseChart(int timeframe, std::vector<Candle> &data, int fps, QWidget *parent)
        {
            if (kwds && PyDict_Size(kwds) > 0) {
                static const Shiboken::ArgumentNameIndexMapping mapping[2] = {{"fps", 2}, {"parent", 3}};
                if (!Shiboken::parseConstructorKeywordArguments(kwds, mapping, 2, errInfo, pyArgs)
                    || (pyArgs[2] != nullptr && !(pythonToCpp[2] = Shiboken::Conversions::pythonToCppConversion(Shiboken::Conversions::PrimitiveTypeConverter<int>(), (pyArgs[2]))))
                    || (pyArgs[3] != nullptr && !(pythonToCpp[3] = Shiboken::Conversions::pythonToCppPointerConversion(Shiboken::Module::get(SbkPySide6_QtWidgetsTypeStructs[SBK_QWidget_IDX]), (pyArgs[3]))))) {
                    Py_INCREF(errInfo.object());
                    return Shiboken::returnWrongArguments_MinusOne(args, "__init__", errInfo, SbkchartTypeStructs[SBK_BaseChart_IDX]);
                }
            }
            int cppArg0;
            pythonToCpp[0](pyArgs[0], &cppArg0);
            std::vector<Candle> cppArg1;
            pythonToCpp[1](pyArgs[1], &cppArg1);
            int cppArg2 = 144;
            if (pythonToCpp[2])
                pythonToCpp[2](pyArgs[2], &cppArg2);
            if (!Shiboken::Object::isValid(pyArgs[3]))
                return -1;
            ::QWidget *cppArg3 = nullptr;
            if (pythonToCpp[3])
                pythonToCpp[3](pyArgs[3], &cppArg3);

            if (Shiboken::Errors::occurred() == nullptr) {
                // BaseChart(int,std::vector<Candle>&,int,QWidget*)
                void *addr = PySide::nextQObjectMemoryAddr();
                if (addr != nullptr) {
                    cptr = new (addr) BaseChartWrapper(cppArg0, cppArg1, cppArg2, cppArg3);
                    PySide::setNextQObjectMemoryAddr(nullptr);
                } else {
                    cptr = new BaseChartWrapper(cppArg0, cppArg1, cppArg2, cppArg3);
                }

                // Ownership transferences (constructor heuristics).
                Shiboken::Object::setParent(pyArgs[3], self);
            }
            break;
        }
        case 1: // BaseChart(std::string &filePath, int fps, QWidget *parent)
        {
            if (kwds && PyDict_Size(kwds) > 0) {
                static const Shiboken::ArgumentNameIndexMapping mapping[2] = {{"fps", 1}, {"parent", 2}};
                if (!Shiboken::parseConstructorKeywordArguments(kwds, mapping, 2, errInfo, pyArgs)
                    || (pyArgs[1] != nullptr && !(pythonToCpp[1] = Shiboken::Conversions::pythonToCppConversion(Shiboken::Conversions::PrimitiveTypeConverter<int>(), (pyArgs[1]))))
                    || (pyArgs[2] != nullptr && !(pythonToCpp[2] = Shiboken::Conversions::pythonToCppPointerConversion(Shiboken::Module::get(SbkPySide6_QtWidgetsTypeStructs[SBK_QWidget_IDX]), (pyArgs[2]))))) {
                    Py_INCREF(errInfo.object());
                    return Shiboken::returnWrongArguments_MinusOne(args, "__init__", errInfo, SbkchartTypeStructs[SBK_BaseChart_IDX]);
                }
            }
            std::string cppArg0;
            pythonToCpp[0](pyArgs[0], &cppArg0);
            int cppArg1 = 144;
            if (pythonToCpp[1])
                pythonToCpp[1](pyArgs[1], &cppArg1);
            if (!Shiboken::Object::isValid(pyArgs[2]))
                return -1;
            ::QWidget *cppArg2 = nullptr;
            if (pythonToCpp[2])
                pythonToCpp[2](pyArgs[2], &cppArg2);

            if (Shiboken::Errors::occurred() == nullptr) {
                // BaseChart(std::string&,int,QWidget*)
                void *addr = PySide::nextQObjectMemoryAddr();
                if (addr != nullptr) {
                    cptr = new (addr) BaseChartWrapper(cppArg0, cppArg1, cppArg2);
                    PySide::setNextQObjectMemoryAddr(nullptr);
                } else {
                    cptr = new BaseChartWrapper(cppArg0, cppArg1, cppArg2);
                }

                // Ownership transferences (constructor heuristics).
                Shiboken::Object::setParent(pyArgs[2], self);
            }
            break;
        }
    }

    if (Shiboken::Errors::occurred() != nullptr || !Shiboken::Object::setCppPointer(sbkSelf, Shiboken::SbkType< BaseChart >(), cptr)) {
        delete cptr;
        return -1;
    }
    if (cptr == nullptr)
        return Shiboken::returnWrongArguments_MinusOne(args, "__init__", errInfo, SbkchartTypeStructs[SBK_BaseChart_IDX]);

    Shiboken::Object::setValidCpp(sbkSelf, true);
    Shiboken::Object::setHasCppWrapper(sbkSelf, true);
    if (Shiboken::BindingManager::instance().hasWrapper(cptr)) {
        Shiboken::BindingManager::instance().releaseWrapper(Shiboken::BindingManager::instance().retrieveWrapper(cptr));
    }
    Shiboken::BindingManager::instance().registerWrapper(sbkSelf, cptr);

    // QObject setup
    PySide::Signal::updateSourceObject(self);
    const auto *metaObject = cptr->metaObject(); // <- init python qt properties
    if (!errInfo.isNull() && PyDict_Check(errInfo.object())) {
        if (!PySide::fillQtProperties(self, metaObject, errInfo, usesPyMI))
            return Shiboken::returnWrongArguments_MinusOne(args, "__init__", errInfo, SbkchartTypeStructs[SBK_BaseChart_IDX]);
    };


    return 1;
}

static PyObject *Sbk_BaseChartFunc_addExtendedRay(PyObject *self, PyObject *args, PyObject *kwds)
{
    SBK_UNUSED(kwds)
    if (!Shiboken::Object::isValid(self))
        return {};
    auto *cppSelf = static_cast<BaseChartWrapper *>(reinterpret_cast< ::BaseChart *>(Shiboken::Conversions::cppPointer(Shiboken::Module::get(SbkchartTypeStructs[SBK_BaseChart_IDX]), reinterpret_cast<SbkObject *>(self))));
    SBK_UNUSED(cppSelf)
    Shiboken::AutoDecRef errInfo{};
    Shiboken::PythonContextMarker pcm;
    int overloadId = -1;
    Shiboken::Conversions::PythonToCppConversion pythonToCpp[6];
    SBK_UNUSED(pythonToCpp)
    const Py_ssize_t numArgs = PyTuple_Size(args);
    SBK_UNUSED(numArgs)
    PyObject *pyArgs[] = {nullptr, nullptr, nullptr, nullptr, nullptr, nullptr};

    // invalid argument lengths
    errInfo.reset(Shiboken::checkInvalidArgumentCount(numArgs, 4, 6));
    if (!errInfo.isNull())
        return Shiboken::returnWrongArguments(args, "addExtendedRay", errInfo, SbkchartTypeStructs[SBK_BaseChart_IDX]);

    if (PyArg_ParseTuple(args, "|OOOOOO:addExtendedRay", &(pyArgs[0]), &(pyArgs[1]), &(pyArgs[2]), &(pyArgs[3]), &(pyArgs[4]), &(pyArgs[5])) == 0)
        return {};


    // Overloaded function decisor
    // 0: BaseChart::addExtendedRay(double,double,double,double,std::array<float,4>=,uint=)
    if (numArgs >= 4
        && (pythonToCpp[0] = Shiboken::Conversions::pythonToCppConversion(Shiboken::Conversions::PrimitiveTypeConverter<double>(), (pyArgs[0])))
        && (pythonToCpp[1] = Shiboken::Conversions::pythonToCppConversion(Shiboken::Conversions::PrimitiveTypeConverter<double>(), (pyArgs[1])))
        && (pythonToCpp[2] = Shiboken::Conversions::pythonToCppConversion(Shiboken::Conversions::PrimitiveTypeConverter<double>(), (pyArgs[2])))
        && (pythonToCpp[3] = Shiboken::Conversions::pythonToCppConversion(Shiboken::Conversions::PrimitiveTypeConverter<double>(), (pyArgs[3])))) {
        if (numArgs == 4) {
            overloadId = 0; // addExtendedRay(double,double,double,double,std::array<float,4>,uint)
        } else if (numArgs >= 5
            && (pythonToCpp[4] = Shiboken::Conversions::pythonToCppConversion(SbkchartTypeConverters[SBK_chart_std_array_float_4_IDX], (pyArgs[4])))) {
            if (numArgs == 5) {
                overloadId = 0; // addExtendedRay(double,double,double,double,std::array<float,4>,uint)
            } else if (numArgs >= 6
                && (pythonToCpp[5] = Shiboken::Conversions::pythonToCppConversion(Shiboken::Conversions::PrimitiveTypeConverter<unsigned int>(), (pyArgs[5])))) {
                overloadId = 0; // addExtendedRay(double,double,double,double,std::array<float,4>,uint)
            }
        }
    }

    // Function signature not found.
    if (overloadId == -1)
        return Shiboken::returnWrongArguments(args, "addExtendedRay", errInfo, SbkchartTypeStructs[SBK_BaseChart_IDX]);

    // Call function/method
    {
        if (kwds && PyDict_Size(kwds) > 0) {
            static const Shiboken::ArgumentNameIndexMapping mapping[2] = {{"color", 4}, {"thickness", 5}};
            if (!Shiboken::parseKeywordArguments(kwds, mapping, 2, errInfo, pyArgs)
                || (pyArgs[4] != nullptr && !(pythonToCpp[4] = Shiboken::Conversions::pythonToCppConversion(SbkchartTypeConverters[SBK_chart_std_array_float_4_IDX], (pyArgs[4]))))
                || (pyArgs[5] != nullptr && !(pythonToCpp[5] = Shiboken::Conversions::pythonToCppConversion(Shiboken::Conversions::PrimitiveTypeConverter<unsigned int>(), (pyArgs[5]))))) {
                Py_INCREF(errInfo.object());
                return Shiboken::returnWrongArguments(args, "addExtendedRay", errInfo, SbkchartTypeStructs[SBK_BaseChart_IDX]);
            }
        }
        double cppArg0;
        pythonToCpp[0](pyArgs[0], &cppArg0);
        double cppArg1;
        pythonToCpp[1](pyArgs[1], &cppArg1);
        double cppArg2;
        pythonToCpp[2](pyArgs[2], &cppArg2);
        double cppArg3;
        pythonToCpp[3](pyArgs[3], &cppArg3);
        std::array<float,4> cppArg4({ 1, 1, 1, 1 });
        if (pythonToCpp[4])
            pythonToCpp[4](pyArgs[4], &cppArg4);
        unsigned int cppArg5 = 2;
        if (pythonToCpp[5])
            pythonToCpp[5](pyArgs[5], &cppArg5);

        if (Shiboken::Errors::occurred() == nullptr) {
            // addExtendedRay(double,double,double,double,std::array<float,4>,uint)
            cppSelf->addExtendedRay(cppArg0, cppArg1, cppArg2, cppArg3, cppArg4, cppArg5);
        }
    }

     return Sbk_ReturnFromPython_None();
}

static PyObject *Sbk_BaseChartFunc_addExtendedRayU(PyObject *self)
{
    if (!Shiboken::Object::isValid(self))
        return {};
    auto *cppSelf = static_cast<BaseChartWrapper *>(reinterpret_cast< ::BaseChart *>(Shiboken::Conversions::cppPointer(Shiboken::Module::get(SbkchartTypeStructs[SBK_BaseChart_IDX]), reinterpret_cast<SbkObject *>(self))));
    SBK_UNUSED(cppSelf)
    Shiboken::PythonContextMarker pcm;

    // Call function/method
    {

        // addExtendedRayU()
        cppSelf->addExtendedRayU();
    }

     return Sbk_ReturnFromPython_None();
}

static PyObject *Sbk_BaseChartFunc_addHorizontalLine(PyObject *self, PyObject *args, PyObject *kwds)
{
    SBK_UNUSED(kwds)
    if (!Shiboken::Object::isValid(self))
        return {};
    auto *cppSelf = static_cast<BaseChartWrapper *>(reinterpret_cast< ::BaseChart *>(Shiboken::Conversions::cppPointer(Shiboken::Module::get(SbkchartTypeStructs[SBK_BaseChart_IDX]), reinterpret_cast<SbkObject *>(self))));
    SBK_UNUSED(cppSelf)
    Shiboken::AutoDecRef errInfo{};
    Shiboken::PythonContextMarker pcm;
    int overloadId = -1;
    Shiboken::Conversions::PythonToCppConversion pythonToCpp[3];
    SBK_UNUSED(pythonToCpp)
    const Py_ssize_t numArgs = PyTuple_Size(args);
    SBK_UNUSED(numArgs)
    PyObject *pyArgs[] = {nullptr, nullptr, nullptr};

    // invalid argument lengths
    errInfo.reset(Shiboken::checkInvalidArgumentCount(numArgs, 1, 3));
    if (!errInfo.isNull())
        return Shiboken::returnWrongArguments(args, "addHorizontalLine", errInfo, SbkchartTypeStructs[SBK_BaseChart_IDX]);

    if (PyArg_ParseTuple(args, "|OOO:addHorizontalLine", &(pyArgs[0]), &(pyArgs[1]), &(pyArgs[2])) == 0)
        return {};


    // Overloaded function decisor
    // 0: BaseChart::addHorizontalLine(double,std::array<float,4>=,uint=)
    if (numArgs >= 1
        && (pythonToCpp[0] = Shiboken::Conversions::pythonToCppConversion(Shiboken::Conversions::PrimitiveTypeConverter<double>(), (pyArgs[0])))) {
        if (numArgs == 1) {
            overloadId = 0; // addHorizontalLine(double,std::array<float,4>,uint)
        } else if (numArgs >= 2
            && (pythonToCpp[1] = Shiboken::Conversions::pythonToCppConversion(SbkchartTypeConverters[SBK_chart_std_array_float_4_IDX], (pyArgs[1])))) {
            if (numArgs == 2) {
                overloadId = 0; // addHorizontalLine(double,std::array<float,4>,uint)
            } else if (numArgs >= 3
                && (pythonToCpp[2] = Shiboken::Conversions::pythonToCppConversion(Shiboken::Conversions::PrimitiveTypeConverter<unsigned int>(), (pyArgs[2])))) {
                overloadId = 0; // addHorizontalLine(double,std::array<float,4>,uint)
            }
        }
    }

    // Function signature not found.
    if (overloadId == -1)
        return Shiboken::returnWrongArguments(args, "addHorizontalLine", errInfo, SbkchartTypeStructs[SBK_BaseChart_IDX]);

    // Call function/method
    {
        if (kwds && PyDict_Size(kwds) > 0) {
            static const Shiboken::ArgumentNameIndexMapping mapping[2] = {{"color", 1}, {"thickness", 2}};
            if (!Shiboken::parseKeywordArguments(kwds, mapping, 2, errInfo, pyArgs)
                || (pyArgs[1] != nullptr && !(pythonToCpp[1] = Shiboken::Conversions::pythonToCppConversion(SbkchartTypeConverters[SBK_chart_std_array_float_4_IDX], (pyArgs[1]))))
                || (pyArgs[2] != nullptr && !(pythonToCpp[2] = Shiboken::Conversions::pythonToCppConversion(Shiboken::Conversions::PrimitiveTypeConverter<unsigned int>(), (pyArgs[2]))))) {
                Py_INCREF(errInfo.object());
                return Shiboken::returnWrongArguments(args, "addHorizontalLine", errInfo, SbkchartTypeStructs[SBK_BaseChart_IDX]);
            }
        }
        double cppArg0;
        pythonToCpp[0](pyArgs[0], &cppArg0);
        std::array<float,4> cppArg1({ 1, 1, 1, 1 });
        if (pythonToCpp[1])
            pythonToCpp[1](pyArgs[1], &cppArg1);
        unsigned int cppArg2 = 3;
        if (pythonToCpp[2])
            pythonToCpp[2](pyArgs[2], &cppArg2);

        if (Shiboken::Errors::occurred() == nullptr) {
            // addHorizontalLine(double,std::array<float,4>,uint)
            cppSelf->addHorizontalLine(cppArg0, cppArg1, cppArg2);
        }
    }

     return Sbk_ReturnFromPython_None();
}

static PyObject *Sbk_BaseChartFunc_addHorizontalLineU(PyObject *self)
{
    if (!Shiboken::Object::isValid(self))
        return {};
    auto *cppSelf = static_cast<BaseChartWrapper *>(reinterpret_cast< ::BaseChart *>(Shiboken::Conversions::cppPointer(Shiboken::Module::get(SbkchartTypeStructs[SBK_BaseChart_IDX]), reinterpret_cast<SbkObject *>(self))));
    SBK_UNUSED(cppSelf)
    Shiboken::PythonContextMarker pcm;

    // Call function/method
    {

        // addHorizontalLineU()
        cppSelf->addHorizontalLineU();
    }

     return Sbk_ReturnFromPython_None();
}

static PyObject *Sbk_BaseChartFunc_addRectangle(PyObject *self, PyObject *args, PyObject *kwds)
{
    SBK_UNUSED(kwds)
    if (!Shiboken::Object::isValid(self))
        return {};
    auto *cppSelf = static_cast<BaseChartWrapper *>(reinterpret_cast< ::BaseChart *>(Shiboken::Conversions::cppPointer(Shiboken::Module::get(SbkchartTypeStructs[SBK_BaseChart_IDX]), reinterpret_cast<SbkObject *>(self))));
    SBK_UNUSED(cppSelf)
    Shiboken::AutoDecRef errInfo{};
    Shiboken::PythonContextMarker pcm;
    int overloadId = -1;
    Shiboken::Conversions::PythonToCppConversion pythonToCpp[7];
    SBK_UNUSED(pythonToCpp)
    const Py_ssize_t numArgs = PyTuple_Size(args);
    SBK_UNUSED(numArgs)
    PyObject *pyArgs[] = {nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr};

    // invalid argument lengths
    errInfo.reset(Shiboken::checkInvalidArgumentCount(numArgs, 4, 7));
    if (!errInfo.isNull())
        return Shiboken::returnWrongArguments(args, "addRectangle", errInfo, SbkchartTypeStructs[SBK_BaseChart_IDX]);

    if (PyArg_ParseTuple(args, "|OOOOOOO:addRectangle", &(pyArgs[0]), &(pyArgs[1]), &(pyArgs[2]), &(pyArgs[3]), &(pyArgs[4]), &(pyArgs[5]), &(pyArgs[6])) == 0)
        return {};


    // Overloaded function decisor
    // 0: BaseChart::addRectangle(double,double,double,double,std::array<float,4>=,uint=,std::array<float,4>=)
    if (numArgs >= 4
        && (pythonToCpp[0] = Shiboken::Conversions::pythonToCppConversion(Shiboken::Conversions::PrimitiveTypeConverter<double>(), (pyArgs[0])))
        && (pythonToCpp[1] = Shiboken::Conversions::pythonToCppConversion(Shiboken::Conversions::PrimitiveTypeConverter<double>(), (pyArgs[1])))
        && (pythonToCpp[2] = Shiboken::Conversions::pythonToCppConversion(Shiboken::Conversions::PrimitiveTypeConverter<double>(), (pyArgs[2])))
        && (pythonToCpp[3] = Shiboken::Conversions::pythonToCppConversion(Shiboken::Conversions::PrimitiveTypeConverter<double>(), (pyArgs[3])))) {
        if (numArgs == 4) {
            overloadId = 0; // addRectangle(double,double,double,double,std::array<float,4>,uint,std::array<float,4>)
        } else if (numArgs >= 5
            && (pythonToCpp[4] = Shiboken::Conversions::pythonToCppConversion(SbkchartTypeConverters[SBK_chart_std_array_float_4_IDX], (pyArgs[4])))) {
            if (numArgs == 5) {
                overloadId = 0; // addRectangle(double,double,double,double,std::array<float,4>,uint,std::array<float,4>)
            } else if (numArgs >= 6
                && (pythonToCpp[5] = Shiboken::Conversions::pythonToCppConversion(Shiboken::Conversions::PrimitiveTypeConverter<unsigned int>(), (pyArgs[5])))) {
                if (numArgs == 6) {
                    overloadId = 0; // addRectangle(double,double,double,double,std::array<float,4>,uint,std::array<float,4>)
                } else if (numArgs >= 7
                    && (pythonToCpp[6] = Shiboken::Conversions::pythonToCppConversion(SbkchartTypeConverters[SBK_chart_std_array_float_4_IDX], (pyArgs[6])))) {
                    overloadId = 0; // addRectangle(double,double,double,double,std::array<float,4>,uint,std::array<float,4>)
                }
            }
        }
    }

    // Function signature not found.
    if (overloadId == -1)
        return Shiboken::returnWrongArguments(args, "addRectangle", errInfo, SbkchartTypeStructs[SBK_BaseChart_IDX]);

    // Call function/method
    {
        if (kwds && PyDict_Size(kwds) > 0) {
            static const Shiboken::ArgumentNameIndexMapping mapping[3] = {{"color", 4}, {"lineWidth", 5}, {"fillColor", 6}};
            if (!Shiboken::parseKeywordArguments(kwds, mapping, 3, errInfo, pyArgs)
                || (pyArgs[4] != nullptr && !(pythonToCpp[4] = Shiboken::Conversions::pythonToCppConversion(SbkchartTypeConverters[SBK_chart_std_array_float_4_IDX], (pyArgs[4]))))
                || (pyArgs[5] != nullptr && !(pythonToCpp[5] = Shiboken::Conversions::pythonToCppConversion(Shiboken::Conversions::PrimitiveTypeConverter<unsigned int>(), (pyArgs[5]))))
                || (pyArgs[6] != nullptr && !(pythonToCpp[6] = Shiboken::Conversions::pythonToCppConversion(SbkchartTypeConverters[SBK_chart_std_array_float_4_IDX], (pyArgs[6]))))) {
                Py_INCREF(errInfo.object());
                return Shiboken::returnWrongArguments(args, "addRectangle", errInfo, SbkchartTypeStructs[SBK_BaseChart_IDX]);
            }
        }
        double cppArg0;
        pythonToCpp[0](pyArgs[0], &cppArg0);
        double cppArg1;
        pythonToCpp[1](pyArgs[1], &cppArg1);
        double cppArg2;
        pythonToCpp[2](pyArgs[2], &cppArg2);
        double cppArg3;
        pythonToCpp[3](pyArgs[3], &cppArg3);
        std::array<float,4> cppArg4({ 1, 1, 1, 1 });
        if (pythonToCpp[4])
            pythonToCpp[4](pyArgs[4], &cppArg4);
        unsigned int cppArg5 = 3;
        if (pythonToCpp[5])
            pythonToCpp[5](pyArgs[5], &cppArg5);
        std::array<float,4> cppArg6({ 1,1,1,0.3 });
        if (pythonToCpp[6])
            pythonToCpp[6](pyArgs[6], &cppArg6);

        if (Shiboken::Errors::occurred() == nullptr) {
            // addRectangle(double,double,double,double,std::array<float,4>,uint,std::array<float,4>)
            cppSelf->addRectangle(cppArg0, cppArg1, cppArg2, cppArg3, cppArg4, cppArg5, cppArg6);
        }
    }

     return Sbk_ReturnFromPython_None();
}

static PyObject *Sbk_BaseChartFunc_addRectangleU(PyObject *self)
{
    if (!Shiboken::Object::isValid(self))
        return {};
    auto *cppSelf = static_cast<BaseChartWrapper *>(reinterpret_cast< ::BaseChart *>(Shiboken::Conversions::cppPointer(Shiboken::Module::get(SbkchartTypeStructs[SBK_BaseChart_IDX]), reinterpret_cast<SbkObject *>(self))));
    SBK_UNUSED(cppSelf)
    Shiboken::PythonContextMarker pcm;

    // Call function/method
    {

        // addRectangleU()
        cppSelf->addRectangleU();
    }

     return Sbk_ReturnFromPython_None();
}

static PyObject *Sbk_BaseChartFunc_addTrendLine(PyObject *self, PyObject *args, PyObject *kwds)
{
    SBK_UNUSED(kwds)
    if (!Shiboken::Object::isValid(self))
        return {};
    auto *cppSelf = static_cast<BaseChartWrapper *>(reinterpret_cast< ::BaseChart *>(Shiboken::Conversions::cppPointer(Shiboken::Module::get(SbkchartTypeStructs[SBK_BaseChart_IDX]), reinterpret_cast<SbkObject *>(self))));
    SBK_UNUSED(cppSelf)
    Shiboken::AutoDecRef errInfo{};
    Shiboken::PythonContextMarker pcm;
    int overloadId = -1;
    Shiboken::Conversions::PythonToCppConversion pythonToCpp[6];
    SBK_UNUSED(pythonToCpp)
    const Py_ssize_t numArgs = PyTuple_Size(args);
    SBK_UNUSED(numArgs)
    PyObject *pyArgs[] = {nullptr, nullptr, nullptr, nullptr, nullptr, nullptr};

    // invalid argument lengths
    errInfo.reset(Shiboken::checkInvalidArgumentCount(numArgs, 4, 6));
    if (!errInfo.isNull())
        return Shiboken::returnWrongArguments(args, "addTrendLine", errInfo, SbkchartTypeStructs[SBK_BaseChart_IDX]);

    if (PyArg_ParseTuple(args, "|OOOOOO:addTrendLine", &(pyArgs[0]), &(pyArgs[1]), &(pyArgs[2]), &(pyArgs[3]), &(pyArgs[4]), &(pyArgs[5])) == 0)
        return {};


    // Overloaded function decisor
    // 0: BaseChart::addTrendLine(double,double,double,double,std::array<float,4>=,uint=)
    if (numArgs >= 4
        && (pythonToCpp[0] = Shiboken::Conversions::pythonToCppConversion(Shiboken::Conversions::PrimitiveTypeConverter<double>(), (pyArgs[0])))
        && (pythonToCpp[1] = Shiboken::Conversions::pythonToCppConversion(Shiboken::Conversions::PrimitiveTypeConverter<double>(), (pyArgs[1])))
        && (pythonToCpp[2] = Shiboken::Conversions::pythonToCppConversion(Shiboken::Conversions::PrimitiveTypeConverter<double>(), (pyArgs[2])))
        && (pythonToCpp[3] = Shiboken::Conversions::pythonToCppConversion(Shiboken::Conversions::PrimitiveTypeConverter<double>(), (pyArgs[3])))) {
        if (numArgs == 4) {
            overloadId = 0; // addTrendLine(double,double,double,double,std::array<float,4>,uint)
        } else if (numArgs >= 5
            && (pythonToCpp[4] = Shiboken::Conversions::pythonToCppConversion(SbkchartTypeConverters[SBK_chart_std_array_float_4_IDX], (pyArgs[4])))) {
            if (numArgs == 5) {
                overloadId = 0; // addTrendLine(double,double,double,double,std::array<float,4>,uint)
            } else if (numArgs >= 6
                && (pythonToCpp[5] = Shiboken::Conversions::pythonToCppConversion(Shiboken::Conversions::PrimitiveTypeConverter<unsigned int>(), (pyArgs[5])))) {
                overloadId = 0; // addTrendLine(double,double,double,double,std::array<float,4>,uint)
            }
        }
    }

    // Function signature not found.
    if (overloadId == -1)
        return Shiboken::returnWrongArguments(args, "addTrendLine", errInfo, SbkchartTypeStructs[SBK_BaseChart_IDX]);

    // Call function/method
    {
        if (kwds && PyDict_Size(kwds) > 0) {
            static const Shiboken::ArgumentNameIndexMapping mapping[2] = {{"color", 4}, {"thickness", 5}};
            if (!Shiboken::parseKeywordArguments(kwds, mapping, 2, errInfo, pyArgs)
                || (pyArgs[4] != nullptr && !(pythonToCpp[4] = Shiboken::Conversions::pythonToCppConversion(SbkchartTypeConverters[SBK_chart_std_array_float_4_IDX], (pyArgs[4]))))
                || (pyArgs[5] != nullptr && !(pythonToCpp[5] = Shiboken::Conversions::pythonToCppConversion(Shiboken::Conversions::PrimitiveTypeConverter<unsigned int>(), (pyArgs[5]))))) {
                Py_INCREF(errInfo.object());
                return Shiboken::returnWrongArguments(args, "addTrendLine", errInfo, SbkchartTypeStructs[SBK_BaseChart_IDX]);
            }
        }
        double cppArg0;
        pythonToCpp[0](pyArgs[0], &cppArg0);
        double cppArg1;
        pythonToCpp[1](pyArgs[1], &cppArg1);
        double cppArg2;
        pythonToCpp[2](pyArgs[2], &cppArg2);
        double cppArg3;
        pythonToCpp[3](pyArgs[3], &cppArg3);
        std::array<float,4> cppArg4({ 1, 1, 1, 1 });
        if (pythonToCpp[4])
            pythonToCpp[4](pyArgs[4], &cppArg4);
        unsigned int cppArg5 = 2;
        if (pythonToCpp[5])
            pythonToCpp[5](pyArgs[5], &cppArg5);

        if (Shiboken::Errors::occurred() == nullptr) {
            // addTrendLine(double,double,double,double,std::array<float,4>,uint)
            cppSelf->addTrendLine(cppArg0, cppArg1, cppArg2, cppArg3, cppArg4, cppArg5);
        }
    }

     return Sbk_ReturnFromPython_None();
}

static PyObject *Sbk_BaseChartFunc_addTrendLineU(PyObject *self)
{
    if (!Shiboken::Object::isValid(self))
        return {};
    auto *cppSelf = static_cast<BaseChartWrapper *>(reinterpret_cast< ::BaseChart *>(Shiboken::Conversions::cppPointer(Shiboken::Module::get(SbkchartTypeStructs[SBK_BaseChart_IDX]), reinterpret_cast<SbkObject *>(self))));
    SBK_UNUSED(cppSelf)
    Shiboken::PythonContextMarker pcm;

    // Call function/method
    {

        // addTrendLineU()
        cppSelf->addTrendLineU();
    }

     return Sbk_ReturnFromPython_None();
}

static PyObject *Sbk_BaseChartFunc_addVerticalLine(PyObject *self, PyObject *args, PyObject *kwds)
{
    SBK_UNUSED(kwds)
    if (!Shiboken::Object::isValid(self))
        return {};
    auto *cppSelf = static_cast<BaseChartWrapper *>(reinterpret_cast< ::BaseChart *>(Shiboken::Conversions::cppPointer(Shiboken::Module::get(SbkchartTypeStructs[SBK_BaseChart_IDX]), reinterpret_cast<SbkObject *>(self))));
    SBK_UNUSED(cppSelf)
    Shiboken::AutoDecRef errInfo{};
    Shiboken::PythonContextMarker pcm;
    int overloadId = -1;
    Shiboken::Conversions::PythonToCppConversion pythonToCpp[3];
    SBK_UNUSED(pythonToCpp)
    const Py_ssize_t numArgs = PyTuple_Size(args);
    SBK_UNUSED(numArgs)
    PyObject *pyArgs[] = {nullptr, nullptr, nullptr};

    // invalid argument lengths
    errInfo.reset(Shiboken::checkInvalidArgumentCount(numArgs, 1, 3));
    if (!errInfo.isNull())
        return Shiboken::returnWrongArguments(args, "addVerticalLine", errInfo, SbkchartTypeStructs[SBK_BaseChart_IDX]);

    if (PyArg_ParseTuple(args, "|OOO:addVerticalLine", &(pyArgs[0]), &(pyArgs[1]), &(pyArgs[2])) == 0)
        return {};


    // Overloaded function decisor
    // 0: BaseChart::addVerticalLine(double,std::array<float,4>=,uint=)
    if (numArgs >= 1
        && (pythonToCpp[0] = Shiboken::Conversions::pythonToCppConversion(Shiboken::Conversions::PrimitiveTypeConverter<double>(), (pyArgs[0])))) {
        if (numArgs == 1) {
            overloadId = 0; // addVerticalLine(double,std::array<float,4>,uint)
        } else if (numArgs >= 2
            && (pythonToCpp[1] = Shiboken::Conversions::pythonToCppConversion(SbkchartTypeConverters[SBK_chart_std_array_float_4_IDX], (pyArgs[1])))) {
            if (numArgs == 2) {
                overloadId = 0; // addVerticalLine(double,std::array<float,4>,uint)
            } else if (numArgs >= 3
                && (pythonToCpp[2] = Shiboken::Conversions::pythonToCppConversion(Shiboken::Conversions::PrimitiveTypeConverter<unsigned int>(), (pyArgs[2])))) {
                overloadId = 0; // addVerticalLine(double,std::array<float,4>,uint)
            }
        }
    }

    // Function signature not found.
    if (overloadId == -1)
        return Shiboken::returnWrongArguments(args, "addVerticalLine", errInfo, SbkchartTypeStructs[SBK_BaseChart_IDX]);

    // Call function/method
    {
        if (kwds && PyDict_Size(kwds) > 0) {
            static const Shiboken::ArgumentNameIndexMapping mapping[2] = {{"color", 1}, {"thickness", 2}};
            if (!Shiboken::parseKeywordArguments(kwds, mapping, 2, errInfo, pyArgs)
                || (pyArgs[1] != nullptr && !(pythonToCpp[1] = Shiboken::Conversions::pythonToCppConversion(SbkchartTypeConverters[SBK_chart_std_array_float_4_IDX], (pyArgs[1]))))
                || (pyArgs[2] != nullptr && !(pythonToCpp[2] = Shiboken::Conversions::pythonToCppConversion(Shiboken::Conversions::PrimitiveTypeConverter<unsigned int>(), (pyArgs[2]))))) {
                Py_INCREF(errInfo.object());
                return Shiboken::returnWrongArguments(args, "addVerticalLine", errInfo, SbkchartTypeStructs[SBK_BaseChart_IDX]);
            }
        }
        double cppArg0;
        pythonToCpp[0](pyArgs[0], &cppArg0);
        std::array<float,4> cppArg1({ 1, 1, 1, 1 });
        if (pythonToCpp[1])
            pythonToCpp[1](pyArgs[1], &cppArg1);
        unsigned int cppArg2 = 3;
        if (pythonToCpp[2])
            pythonToCpp[2](pyArgs[2], &cppArg2);

        if (Shiboken::Errors::occurred() == nullptr) {
            // addVerticalLine(double,std::array<float,4>,uint)
            cppSelf->addVerticalLine(cppArg0, cppArg1, cppArg2);
        }
    }

     return Sbk_ReturnFromPython_None();
}

static PyObject *Sbk_BaseChartFunc_addVerticalLineU(PyObject *self)
{
    if (!Shiboken::Object::isValid(self))
        return {};
    auto *cppSelf = static_cast<BaseChartWrapper *>(reinterpret_cast< ::BaseChart *>(Shiboken::Conversions::cppPointer(Shiboken::Module::get(SbkchartTypeStructs[SBK_BaseChart_IDX]), reinterpret_cast<SbkObject *>(self))));
    SBK_UNUSED(cppSelf)
    Shiboken::PythonContextMarker pcm;

    // Call function/method
    {

        // addVerticalLineU()
        cppSelf->addVerticalLineU();
    }

     return Sbk_ReturnFromPython_None();
}

static PyObject *Sbk_BaseChartFunc_animatePriceRange(PyObject *self)
{
    if (!Shiboken::Object::isValid(self))
        return {};
    auto *cppSelf = static_cast<BaseChartWrapper *>(reinterpret_cast< ::BaseChart *>(Shiboken::Conversions::cppPointer(Shiboken::Module::get(SbkchartTypeStructs[SBK_BaseChart_IDX]), reinterpret_cast<SbkObject *>(self))));
    SBK_UNUSED(cppSelf)
    Shiboken::PythonContextMarker pcm;

    // Call function/method
    {

        // animatePriceRange()
        static_cast<BaseChartWrapper *>(cppSelf)->BaseChartWrapper::animatePriceRange_protected();
    }

     return Sbk_ReturnFromPython_None();
}

static PyObject *Sbk_BaseChartFunc_calcLocalCandleLeftFromIdx(PyObject *self, PyObject *pyArg)
{
    if (!Shiboken::Object::isValid(self))
        return {};
    auto *cppSelf = static_cast<BaseChartWrapper *>(reinterpret_cast< ::BaseChart *>(Shiboken::Conversions::cppPointer(Shiboken::Module::get(SbkchartTypeStructs[SBK_BaseChart_IDX]), reinterpret_cast<SbkObject *>(self))));
    SBK_UNUSED(cppSelf)
    PyObject *pyResult{};
    Shiboken::AutoDecRef errInfo{};
    Shiboken::PythonContextMarker pcm;
    int overloadId = -1;
    Shiboken::Conversions::PythonToCppConversion pythonToCpp;
    SBK_UNUSED(pythonToCpp)

    // Overloaded function decisor
    // 0: BaseChart::calcLocalCandleLeftFromIdx(int)->float
    if ((pythonToCpp = Shiboken::Conversions::pythonToCppConversion(Shiboken::Conversions::PrimitiveTypeConverter<int>(), (pyArg)))) {
        overloadId = 0; // calcLocalCandleLeftFromIdx(int)
    }

    // Function signature not found.
    if (overloadId == -1)
        return Shiboken::returnWrongArguments(pyArg, "calcLocalCandleLeftFromIdx", errInfo, SbkchartTypeStructs[SBK_BaseChart_IDX]);

    // Call function/method
    {
        int cppArg0;
        pythonToCpp(pyArg, &cppArg0);

        if (Shiboken::Errors::occurred() == nullptr) {
            // calcLocalCandleLeftFromIdx(int)
            float cppResult = cppSelf->calcLocalCandleLeftFromIdx(cppArg0);
            pyResult = Shiboken::Conversions::copyToPython(Shiboken::Conversions::PrimitiveTypeConverter<float>(), &cppResult);
        }
    }

    return Sbk_ReturnFromPython_Result(pyResult);
}

static PyObject *Sbk_BaseChartFunc_calcNearestCandleCenterToX(PyObject *self)
{
    if (!Shiboken::Object::isValid(self))
        return {};
    auto *cppSelf = static_cast<BaseChartWrapper *>(reinterpret_cast< ::BaseChart *>(Shiboken::Conversions::cppPointer(Shiboken::Module::get(SbkchartTypeStructs[SBK_BaseChart_IDX]), reinterpret_cast<SbkObject *>(self))));
    SBK_UNUSED(cppSelf)
    PyObject *pyResult{};
    Shiboken::PythonContextMarker pcm;

    // Call function/method
    {

        // calcNearestCandleCenterToX()
        float cppResult = static_cast<BaseChartWrapper *>(cppSelf)->BaseChartWrapper::calcNearestCandleCenterToX_protected();
        pyResult = Shiboken::Conversions::copyToPython(Shiboken::Conversions::PrimitiveTypeConverter<float>(), &cppResult);
    }

    return Sbk_ReturnFromPython_Result(pyResult);
}

static PyObject *Sbk_BaseChartFunc_calcNearestCandleToX(PyObject *self)
{
    if (!Shiboken::Object::isValid(self))
        return {};
    auto *cppSelf = static_cast<BaseChartWrapper *>(reinterpret_cast< ::BaseChart *>(Shiboken::Conversions::cppPointer(Shiboken::Module::get(SbkchartTypeStructs[SBK_BaseChart_IDX]), reinterpret_cast<SbkObject *>(self))));
    SBK_UNUSED(cppSelf)
    PyObject *pyResult{};
    Shiboken::PythonContextMarker pcm;

    // Call function/method
    {

        // calcNearestCandleToX()
        float cppResult = static_cast<BaseChartWrapper *>(cppSelf)->BaseChartWrapper::calcNearestCandleToX_protected();
        pyResult = Shiboken::Conversions::copyToPython(Shiboken::Conversions::PrimitiveTypeConverter<float>(), &cppResult);
    }

    return Sbk_ReturnFromPython_Result(pyResult);
}

static PyObject *Sbk_BaseChartFunc_calculateHorizontalGridInterval(PyObject *self, PyObject *args)
{
    if (!Shiboken::Object::isValid(self))
        return {};
    auto *cppSelf = static_cast<BaseChartWrapper *>(reinterpret_cast< ::BaseChart *>(Shiboken::Conversions::cppPointer(Shiboken::Module::get(SbkchartTypeStructs[SBK_BaseChart_IDX]), reinterpret_cast<SbkObject *>(self))));
    SBK_UNUSED(cppSelf)
    PyObject *pyResult{};
    Shiboken::AutoDecRef errInfo{};
    Shiboken::PythonContextMarker pcm;
    int overloadId = -1;
    Shiboken::Conversions::PythonToCppConversion pythonToCpp[3];
    SBK_UNUSED(pythonToCpp)
    const Py_ssize_t numArgs = PyTuple_Size(args);
    SBK_UNUSED(numArgs)
    PyObject *pyArgs[] = {nullptr, nullptr, nullptr};

    // invalid argument lengths

    if (PyArg_UnpackTuple(args, "calculateHorizontalGridInterval", 3, 3, &(pyArgs[0]), &(pyArgs[1]), &(pyArgs[2])) == 0)
        return {};


    // Overloaded function decisor
    // 0: BaseChart::calculateHorizontalGridInterval(double,int,int)->double
    if (numArgs == 3
        && (pythonToCpp[0] = Shiboken::Conversions::pythonToCppConversion(Shiboken::Conversions::PrimitiveTypeConverter<double>(), (pyArgs[0])))
        && (pythonToCpp[1] = Shiboken::Conversions::pythonToCppConversion(Shiboken::Conversions::PrimitiveTypeConverter<int>(), (pyArgs[1])))
        && (pythonToCpp[2] = Shiboken::Conversions::pythonToCppConversion(Shiboken::Conversions::PrimitiveTypeConverter<int>(), (pyArgs[2])))) {
        overloadId = 0; // calculateHorizontalGridInterval(double,int,int)
    }

    // Function signature not found.
    if (overloadId == -1)
        return Shiboken::returnWrongArguments(args, "calculateHorizontalGridInterval", errInfo, SbkchartTypeStructs[SBK_BaseChart_IDX]);

    // Call function/method
    {
        double cppArg0;
        pythonToCpp[0](pyArgs[0], &cppArg0);
        int cppArg1;
        pythonToCpp[1](pyArgs[1], &cppArg1);
        int cppArg2;
        pythonToCpp[2](pyArgs[2], &cppArg2);

        if (Shiboken::Errors::occurred() == nullptr) {
            // calculateHorizontalGridInterval(double,int,int)
            double cppResult = static_cast<BaseChartWrapper *>(cppSelf)->BaseChartWrapper::calculateHorizontalGridInterval_protected(cppArg0, cppArg1, cppArg2);
            pyResult = Shiboken::Conversions::copyToPython(Shiboken::Conversions::PrimitiveTypeConverter<double>(), &cppResult);
        }
    }

    return Sbk_ReturnFromPython_Result(pyResult);
}

static PyObject *Sbk_BaseChartFunc_clearDrawing(PyObject *self, PyObject *pyArg)
{
    if (!Shiboken::Object::isValid(self))
        return {};
    auto *cppSelf = static_cast<BaseChartWrapper *>(reinterpret_cast< ::BaseChart *>(Shiboken::Conversions::cppPointer(Shiboken::Module::get(SbkchartTypeStructs[SBK_BaseChart_IDX]), reinterpret_cast<SbkObject *>(self))));
    SBK_UNUSED(cppSelf)
    Shiboken::AutoDecRef errInfo{};
    Shiboken::PythonContextMarker pcm;
    int overloadId = -1;
    Shiboken::Conversions::PythonToCppConversion pythonToCpp;
    SBK_UNUSED(pythonToCpp)

    // Overloaded function decisor
    // 0: BaseChart::clearDrawing(int)
    if ((pythonToCpp = Shiboken::Conversions::pythonToCppConversion(Shiboken::Conversions::PrimitiveTypeConverter<int>(), (pyArg)))) {
        overloadId = 0; // clearDrawing(int)
    }

    // Function signature not found.
    if (overloadId == -1)
        return Shiboken::returnWrongArguments(pyArg, "clearDrawing", errInfo, SbkchartTypeStructs[SBK_BaseChart_IDX]);

    // Call function/method
    {
        int cppArg0;
        pythonToCpp(pyArg, &cppArg0);

        if (Shiboken::Errors::occurred() == nullptr) {
            // clearDrawing(int)
            cppSelf->clearDrawing(cppArg0);
        }
    }

     return Sbk_ReturnFromPython_None();
}

static PyObject *Sbk_BaseChartFunc_clearDrawings(PyObject *self)
{
    if (!Shiboken::Object::isValid(self))
        return {};
    auto *cppSelf = static_cast<BaseChartWrapper *>(reinterpret_cast< ::BaseChart *>(Shiboken::Conversions::cppPointer(Shiboken::Module::get(SbkchartTypeStructs[SBK_BaseChart_IDX]), reinterpret_cast<SbkObject *>(self))));
    SBK_UNUSED(cppSelf)
    Shiboken::PythonContextMarker pcm;

    // Call function/method
    {

        // clearDrawings()
        cppSelf->clearDrawings();
    }

     return Sbk_ReturnFromPython_None();
}

static PyObject *Sbk_BaseChartFunc_drawCursorLines(PyObject *self)
{
    if (!Shiboken::Object::isValid(self))
        return {};
    auto *cppSelf = static_cast<BaseChartWrapper *>(reinterpret_cast< ::BaseChart *>(Shiboken::Conversions::cppPointer(Shiboken::Module::get(SbkchartTypeStructs[SBK_BaseChart_IDX]), reinterpret_cast<SbkObject *>(self))));
    SBK_UNUSED(cppSelf)
    Shiboken::PythonContextMarker pcm;

    // Call function/method
    {

        // drawCursorLines()
        static_cast<BaseChartWrapper *>(cppSelf)->BaseChartWrapper::drawCursorLines_protected();
    }

     return Sbk_ReturnFromPython_None();
}

static PyObject *Sbk_BaseChartFunc_drawGrids(PyObject *self)
{
    if (!Shiboken::Object::isValid(self))
        return {};
    auto *cppSelf = static_cast<BaseChartWrapper *>(reinterpret_cast< ::BaseChart *>(Shiboken::Conversions::cppPointer(Shiboken::Module::get(SbkchartTypeStructs[SBK_BaseChart_IDX]), reinterpret_cast<SbkObject *>(self))));
    SBK_UNUSED(cppSelf)
    Shiboken::PythonContextMarker pcm;

    // Call function/method
    {

        // drawGrids()
        static_cast<BaseChartWrapper *>(cppSelf)->BaseChartWrapper::drawGrids_protected();
    }

     return Sbk_ReturnFromPython_None();
}

static PyObject *Sbk_BaseChartFunc_drawHorizontalGrids(PyObject *self)
{
    if (!Shiboken::Object::isValid(self))
        return {};
    auto *cppSelf = static_cast<BaseChartWrapper *>(reinterpret_cast< ::BaseChart *>(Shiboken::Conversions::cppPointer(Shiboken::Module::get(SbkchartTypeStructs[SBK_BaseChart_IDX]), reinterpret_cast<SbkObject *>(self))));
    SBK_UNUSED(cppSelf)
    Shiboken::PythonContextMarker pcm;

    // Call function/method
    {

        // drawHorizontalGrids()
        static_cast<BaseChartWrapper *>(cppSelf)->BaseChartWrapper::drawHorizontalGrids_protected();
    }

     return Sbk_ReturnFromPython_None();
}

static PyObject *Sbk_BaseChartFunc_drawPrice(PyObject *self)
{
    if (!Shiboken::Object::isValid(self))
        return {};
    auto *cppSelf = static_cast<BaseChartWrapper *>(reinterpret_cast< ::BaseChart *>(Shiboken::Conversions::cppPointer(Shiboken::Module::get(SbkchartTypeStructs[SBK_BaseChart_IDX]), reinterpret_cast<SbkObject *>(self))));
    SBK_UNUSED(cppSelf)
    Shiboken::PythonContextMarker pcm;

    // Call function/method
    {

        // drawPrice()
        static_cast<BaseChartWrapper *>(cppSelf)->BaseChartWrapper::drawPrice_protected();
    }

     return Sbk_ReturnFromPython_None();
}

static PyObject *Sbk_BaseChartFunc_drawToolTip(PyObject *self)
{
    if (!Shiboken::Object::isValid(self))
        return {};
    auto *cppSelf = static_cast<BaseChartWrapper *>(reinterpret_cast< ::BaseChart *>(Shiboken::Conversions::cppPointer(Shiboken::Module::get(SbkchartTypeStructs[SBK_BaseChart_IDX]), reinterpret_cast<SbkObject *>(self))));
    SBK_UNUSED(cppSelf)
    Shiboken::PythonContextMarker pcm;

    // Call function/method
    {

        // drawToolTip()
        static_cast<BaseChartWrapper *>(cppSelf)->BaseChartWrapper::drawToolTip_protected();
    }

     return Sbk_ReturnFromPython_None();
}

static PyObject *Sbk_BaseChartFunc_drawVerticalGridsAligned(PyObject *self)
{
    if (!Shiboken::Object::isValid(self))
        return {};
    auto *cppSelf = static_cast<BaseChartWrapper *>(reinterpret_cast< ::BaseChart *>(Shiboken::Conversions::cppPointer(Shiboken::Module::get(SbkchartTypeStructs[SBK_BaseChart_IDX]), reinterpret_cast<SbkObject *>(self))));
    SBK_UNUSED(cppSelf)
    Shiboken::PythonContextMarker pcm;

    // Call function/method
    {

        // drawVerticalGridsAligned()
        static_cast<BaseChartWrapper *>(cppSelf)->BaseChartWrapper::drawVerticalGridsAligned_protected();
    }

     return Sbk_ReturnFromPython_None();
}

static PyObject *Sbk_BaseChartFunc_drawVerticalGridsNonAligned(PyObject *self)
{
    if (!Shiboken::Object::isValid(self))
        return {};
    auto *cppSelf = static_cast<BaseChartWrapper *>(reinterpret_cast< ::BaseChart *>(Shiboken::Conversions::cppPointer(Shiboken::Module::get(SbkchartTypeStructs[SBK_BaseChart_IDX]), reinterpret_cast<SbkObject *>(self))));
    SBK_UNUSED(cppSelf)
    Shiboken::PythonContextMarker pcm;

    // Call function/method
    {

        // drawVerticalGridsNonAligned()
        static_cast<BaseChartWrapper *>(cppSelf)->BaseChartWrapper::drawVerticalGridsNonAligned_protected();
    }

     return Sbk_ReturnFromPython_None();
}

static PyObject *Sbk_BaseChartFunc_getAlignmentOffset(PyObject *self, PyObject *args)
{
    if (!Shiboken::Object::isValid(self))
        return {};
    auto *cppSelf = static_cast<BaseChartWrapper *>(reinterpret_cast< ::BaseChart *>(Shiboken::Conversions::cppPointer(Shiboken::Module::get(SbkchartTypeStructs[SBK_BaseChart_IDX]), reinterpret_cast<SbkObject *>(self))));
    SBK_UNUSED(cppSelf)
    PyObject *pyResult{};
    Shiboken::AutoDecRef errInfo{};
    Shiboken::PythonContextMarker pcm;
    int overloadId = -1;
    Shiboken::Conversions::PythonToCppConversion pythonToCpp[2];
    SBK_UNUSED(pythonToCpp)
    const Py_ssize_t numArgs = PyTuple_Size(args);
    SBK_UNUSED(numArgs)
    PyObject *pyArgs[] = {nullptr, nullptr};

    // invalid argument lengths

    if (PyArg_UnpackTuple(args, "getAlignmentOffset", 2, 2, &(pyArgs[0]), &(pyArgs[1])) == 0)
        return {};


    // Overloaded function decisor
    // 0: BaseChart::getAlignmentOffset(qulonglong,int)->int
    if (numArgs == 2
        && (pythonToCpp[0] = Shiboken::Conversions::pythonToCppConversion(Shiboken::Conversions::PrimitiveTypeConverter<unsigned long long>(), (pyArgs[0])))
        && (pythonToCpp[1] = Shiboken::Conversions::pythonToCppConversion(Shiboken::Conversions::PrimitiveTypeConverter<int>(), (pyArgs[1])))) {
        overloadId = 0; // getAlignmentOffset(qulonglong,int)
    }

    // Function signature not found.
    if (overloadId == -1)
        return Shiboken::returnWrongArguments(args, "getAlignmentOffset", errInfo, SbkchartTypeStructs[SBK_BaseChart_IDX]);

    // Call function/method
    {
        unsigned long long cppArg0;
        pythonToCpp[0](pyArgs[0], &cppArg0);
        int cppArg1;
        pythonToCpp[1](pyArgs[1], &cppArg1);

        if (Shiboken::Errors::occurred() == nullptr) {
            // getAlignmentOffset(qulonglong,int)
            int cppResult = static_cast<BaseChartWrapper *>(cppSelf)->BaseChartWrapper::getAlignmentOffset_protected(cppArg0, cppArg1);
            pyResult = Shiboken::Conversions::copyToPython(Shiboken::Conversions::PrimitiveTypeConverter<int>(), &cppResult);
        }
    }

    return Sbk_ReturnFromPython_Result(pyResult);
}

static PyObject *Sbk_BaseChartFunc_getCandleTotWidth(PyObject *self)
{
    if (!Shiboken::Object::isValid(self))
        return {};
    auto *cppSelf = static_cast<BaseChartWrapper *>(reinterpret_cast< ::BaseChart *>(Shiboken::Conversions::cppPointer(Shiboken::Module::get(SbkchartTypeStructs[SBK_BaseChart_IDX]), reinterpret_cast<SbkObject *>(self))));
    SBK_UNUSED(cppSelf)
    PyObject *pyResult{};
    Shiboken::PythonContextMarker pcm;

    // Call function/method
    {

        // getCandleTotWidth()const
        const float cppResult = static_cast<BaseChartWrapper *>(cppSelf)->BaseChartWrapper::getCandleTotWidth_protected();
        pyResult = Shiboken::Conversions::copyToPython(Shiboken::Conversions::PrimitiveTypeConverter<float>(), &cppResult);
    }

    return Sbk_ReturnFromPython_Result(pyResult);
}

static PyObject *Sbk_BaseChartFunc_getCurrentlyVisibleRangeNoConstraints(PyObject *self)
{
    if (!Shiboken::Object::isValid(self))
        return {};
    auto *cppSelf = static_cast<BaseChartWrapper *>(reinterpret_cast< ::BaseChart *>(Shiboken::Conversions::cppPointer(Shiboken::Module::get(SbkchartTypeStructs[SBK_BaseChart_IDX]), reinterpret_cast<SbkObject *>(self))));
    SBK_UNUSED(cppSelf)
    PyObject *pyResult{};
    Shiboken::PythonContextMarker pcm;

    // Call function/method
    {

        // getCurrentlyVisibleRangeNoConstraints()
        std::pair<int,int> cppResult = static_cast<BaseChartWrapper *>(cppSelf)->BaseChartWrapper::getCurrentlyVisibleRangeNoConstraints_protected();
        pyResult = Shiboken::Conversions::copyToPython(SbkchartTypeConverters[SBK_chart_std_pair_int_int_IDX], &cppResult);
    }

    return Sbk_ReturnFromPython_Result(pyResult);
}

static PyObject *Sbk_BaseChartFunc_getDataLen(PyObject *self)
{
    if (!Shiboken::Object::isValid(self))
        return {};
    auto *cppSelf = static_cast<BaseChartWrapper *>(reinterpret_cast< ::BaseChart *>(Shiboken::Conversions::cppPointer(Shiboken::Module::get(SbkchartTypeStructs[SBK_BaseChart_IDX]), reinterpret_cast<SbkObject *>(self))));
    SBK_UNUSED(cppSelf)
    PyObject *pyResult{};
    Shiboken::PythonContextMarker pcm;

    // Call function/method
    {

        // getDataLen()const
        const unsigned int cppResult = static_cast<BaseChartWrapper *>(cppSelf)->BaseChartWrapper::getDataLen_protected();
        pyResult = Shiboken::Conversions::copyToPython(Shiboken::Conversions::PrimitiveTypeConverter<unsigned int>(), &cppResult);
    }

    return Sbk_ReturnFromPython_Result(pyResult);
}

static PyObject *Sbk_BaseChartFunc_getSelectedDrawingIndex(PyObject *self)
{
    if (!Shiboken::Object::isValid(self))
        return {};
    auto *cppSelf = static_cast<BaseChartWrapper *>(reinterpret_cast< ::BaseChart *>(Shiboken::Conversions::cppPointer(Shiboken::Module::get(SbkchartTypeStructs[SBK_BaseChart_IDX]), reinterpret_cast<SbkObject *>(self))));
    SBK_UNUSED(cppSelf)
    PyObject *pyResult{};
    Shiboken::PythonContextMarker pcm;

    // Call function/method
    {

        // getSelectedDrawingIndex()const
        int cppResult = const_cast<const BaseChartWrapper *>(cppSelf)->getSelectedDrawingIndex();
        pyResult = Shiboken::Conversions::copyToPython(Shiboken::Conversions::PrimitiveTypeConverter<int>(), &cppResult);
    }

    return Sbk_ReturnFromPython_Result(pyResult);
}

static PyObject *Sbk_BaseChartFunc_getTimeFromIdxNoConstraints(PyObject *self, PyObject *pyArg)
{
    if (!Shiboken::Object::isValid(self))
        return {};
    auto *cppSelf = static_cast<BaseChartWrapper *>(reinterpret_cast< ::BaseChart *>(Shiboken::Conversions::cppPointer(Shiboken::Module::get(SbkchartTypeStructs[SBK_BaseChart_IDX]), reinterpret_cast<SbkObject *>(self))));
    SBK_UNUSED(cppSelf)
    PyObject *pyResult{};
    Shiboken::AutoDecRef errInfo{};
    Shiboken::PythonContextMarker pcm;
    int overloadId = -1;
    Shiboken::Conversions::PythonToCppConversion pythonToCpp;
    SBK_UNUSED(pythonToCpp)

    // Overloaded function decisor
    // 0: BaseChart::getTimeFromIdxNoConstraints(int)->unsigned long long
    if ((pythonToCpp = Shiboken::Conversions::pythonToCppConversion(Shiboken::Conversions::PrimitiveTypeConverter<int>(), (pyArg)))) {
        overloadId = 0; // getTimeFromIdxNoConstraints(int)
    }

    // Function signature not found.
    if (overloadId == -1)
        return Shiboken::returnWrongArguments(pyArg, "getTimeFromIdxNoConstraints", errInfo, SbkchartTypeStructs[SBK_BaseChart_IDX]);

    // Call function/method
    {
        int cppArg0;
        pythonToCpp(pyArg, &cppArg0);

        if (Shiboken::Errors::occurred() == nullptr) {
            // getTimeFromIdxNoConstraints(int)
            unsigned long long cppResult = static_cast<BaseChartWrapper *>(cppSelf)->BaseChartWrapper::getTimeFromIdxNoConstraints_protected(cppArg0);
            pyResult = Shiboken::Conversions::copyToPython(Shiboken::Conversions::PrimitiveTypeConverter<unsigned long long>(), &cppResult);
        }
    }

    return Sbk_ReturnFromPython_Result(pyResult);
}

static PyObject *Sbk_BaseChartFunc_initializeGL(PyObject *self)
{
    if (!Shiboken::Object::isValid(self))
        return {};
    auto *cppSelf = static_cast<BaseChartWrapper *>(reinterpret_cast< ::BaseChart *>(Shiboken::Conversions::cppPointer(Shiboken::Module::get(SbkchartTypeStructs[SBK_BaseChart_IDX]), reinterpret_cast<SbkObject *>(self))));
    SBK_UNUSED(cppSelf)
    Shiboken::PythonContextMarker pcm;

    // Call function/method
    {

        // initializeGL()
        static_cast<BaseChartWrapper *>(cppSelf)->BaseChartWrapper::initializeGL_protected();
    }

     return Sbk_ReturnFromPython_None();
}

static PyObject *Sbk_BaseChartFunc_isModifyingDrawing(PyObject *self)
{
    if (!Shiboken::Object::isValid(self))
        return {};
    auto *cppSelf = static_cast<BaseChartWrapper *>(reinterpret_cast< ::BaseChart *>(Shiboken::Conversions::cppPointer(Shiboken::Module::get(SbkchartTypeStructs[SBK_BaseChart_IDX]), reinterpret_cast<SbkObject *>(self))));
    SBK_UNUSED(cppSelf)
    PyObject *pyResult{};
    Shiboken::PythonContextMarker pcm;

    // Call function/method
    {

        // isModifyingDrawing()const
        bool cppResult = static_cast<BaseChartWrapper *>(cppSelf)->BaseChartWrapper::isModifyingDrawing_protected();
        pyResult = Shiboken::Conversions::copyToPython(Shiboken::Conversions::PrimitiveTypeConverter<bool>(), &cppResult);
    }

    return Sbk_ReturnFromPython_Result(pyResult);
}

static PyObject *Sbk_BaseChartFunc_mouseMoveEvent(PyObject *self, PyObject *pyArg)
{
    if (!Shiboken::Object::isValid(self))
        return {};
    auto *cppSelf = static_cast<BaseChartWrapper *>(reinterpret_cast< ::BaseChart *>(Shiboken::Conversions::cppPointer(Shiboken::Module::get(SbkchartTypeStructs[SBK_BaseChart_IDX]), reinterpret_cast<SbkObject *>(self))));
    SBK_UNUSED(cppSelf)
    Shiboken::AutoDecRef errInfo{};
    Shiboken::PythonContextMarker pcm;
    int overloadId = -1;
    Shiboken::Conversions::PythonToCppConversion pythonToCpp;
    SBK_UNUSED(pythonToCpp)

    // Overloaded function decisor
    // 0: QWidget::mouseMoveEvent(QMouseEvent*)
    if ((pythonToCpp = Shiboken::Conversions::pythonToCppPointerConversion(Shiboken::Module::get(SbkPySide6_QtGuiTypeStructs[SBK_QMouseEvent_IDX]), (pyArg)))) {
        overloadId = 0; // mouseMoveEvent(QMouseEvent*)
    }

    // Function signature not found.
    if (overloadId == -1)
        return Shiboken::returnWrongArguments(pyArg, "mouseMoveEvent", errInfo, SbkchartTypeStructs[SBK_BaseChart_IDX]);

    // Call function/method
    {
        if (!Shiboken::Object::isValid(pyArg))
            return {};
        ::QMouseEvent *cppArg0;
        pythonToCpp(pyArg, &cppArg0);

        if (Shiboken::Errors::occurred() == nullptr) {
            // mouseMoveEvent(QMouseEvent*)
            static_cast<BaseChartWrapper *>(cppSelf)->BaseChartWrapper::mouseMoveEvent_protected(cppArg0);
        }
    }

     return Sbk_ReturnFromPython_None();
}

static PyObject *Sbk_BaseChartFunc_mousePressEvent(PyObject *self, PyObject *pyArg)
{
    if (!Shiboken::Object::isValid(self))
        return {};
    auto *cppSelf = static_cast<BaseChartWrapper *>(reinterpret_cast< ::BaseChart *>(Shiboken::Conversions::cppPointer(Shiboken::Module::get(SbkchartTypeStructs[SBK_BaseChart_IDX]), reinterpret_cast<SbkObject *>(self))));
    SBK_UNUSED(cppSelf)
    Shiboken::AutoDecRef errInfo{};
    Shiboken::PythonContextMarker pcm;
    int overloadId = -1;
    Shiboken::Conversions::PythonToCppConversion pythonToCpp;
    SBK_UNUSED(pythonToCpp)

    // Overloaded function decisor
    // 0: QWidget::mousePressEvent(QMouseEvent*)
    if ((pythonToCpp = Shiboken::Conversions::pythonToCppPointerConversion(Shiboken::Module::get(SbkPySide6_QtGuiTypeStructs[SBK_QMouseEvent_IDX]), (pyArg)))) {
        overloadId = 0; // mousePressEvent(QMouseEvent*)
    }

    // Function signature not found.
    if (overloadId == -1)
        return Shiboken::returnWrongArguments(pyArg, "mousePressEvent", errInfo, SbkchartTypeStructs[SBK_BaseChart_IDX]);

    // Call function/method
    {
        if (!Shiboken::Object::isValid(pyArg))
            return {};
        ::QMouseEvent *cppArg0;
        pythonToCpp(pyArg, &cppArg0);

        if (Shiboken::Errors::occurred() == nullptr) {
            // mousePressEvent(QMouseEvent*)
            static_cast<BaseChartWrapper *>(cppSelf)->BaseChartWrapper::mousePressEvent_protected(cppArg0);
        }
    }

     return Sbk_ReturnFromPython_None();
}

static PyObject *Sbk_BaseChartFunc_mouseReleaseEvent(PyObject *self, PyObject *pyArg)
{
    if (!Shiboken::Object::isValid(self))
        return {};
    auto *cppSelf = static_cast<BaseChartWrapper *>(reinterpret_cast< ::BaseChart *>(Shiboken::Conversions::cppPointer(Shiboken::Module::get(SbkchartTypeStructs[SBK_BaseChart_IDX]), reinterpret_cast<SbkObject *>(self))));
    SBK_UNUSED(cppSelf)
    Shiboken::AutoDecRef errInfo{};
    Shiboken::PythonContextMarker pcm;
    int overloadId = -1;
    Shiboken::Conversions::PythonToCppConversion pythonToCpp;
    SBK_UNUSED(pythonToCpp)

    // Overloaded function decisor
    // 0: QWidget::mouseReleaseEvent(QMouseEvent*)
    if ((pythonToCpp = Shiboken::Conversions::pythonToCppPointerConversion(Shiboken::Module::get(SbkPySide6_QtGuiTypeStructs[SBK_QMouseEvent_IDX]), (pyArg)))) {
        overloadId = 0; // mouseReleaseEvent(QMouseEvent*)
    }

    // Function signature not found.
    if (overloadId == -1)
        return Shiboken::returnWrongArguments(pyArg, "mouseReleaseEvent", errInfo, SbkchartTypeStructs[SBK_BaseChart_IDX]);

    // Call function/method
    {
        if (!Shiboken::Object::isValid(pyArg))
            return {};
        ::QMouseEvent *cppArg0;
        pythonToCpp(pyArg, &cppArg0);

        if (Shiboken::Errors::occurred() == nullptr) {
            // mouseReleaseEvent(QMouseEvent*)
            static_cast<BaseChartWrapper *>(cppSelf)->BaseChartWrapper::mouseReleaseEvent_protected(cppArg0);
        }
    }

     return Sbk_ReturnFromPython_None();
}

static PyObject *Sbk_BaseChartFunc_paintGL(PyObject *self)
{
    if (!Shiboken::Object::isValid(self))
        return {};
    auto *cppSelf = static_cast<BaseChartWrapper *>(reinterpret_cast< ::BaseChart *>(Shiboken::Conversions::cppPointer(Shiboken::Module::get(SbkchartTypeStructs[SBK_BaseChart_IDX]), reinterpret_cast<SbkObject *>(self))));
    SBK_UNUSED(cppSelf)
    Shiboken::PythonContextMarker pcm;

    // Call function/method
    {

        // paintGL()
        static_cast<BaseChartWrapper *>(cppSelf)->BaseChartWrapper::paintGL_protected();
    }

     return Sbk_ReturnFromPython_None();
}

static PyObject *Sbk_BaseChartFunc_priceToY(PyObject *self, PyObject *args)
{
    if (!Shiboken::Object::isValid(self))
        return {};
    auto *cppSelf = static_cast<BaseChartWrapper *>(reinterpret_cast< ::BaseChart *>(Shiboken::Conversions::cppPointer(Shiboken::Module::get(SbkchartTypeStructs[SBK_BaseChart_IDX]), reinterpret_cast<SbkObject *>(self))));
    SBK_UNUSED(cppSelf)
    PyObject *pyResult{};
    Shiboken::AutoDecRef errInfo{};
    Shiboken::PythonContextMarker pcm;
    int overloadId = -1;
    Shiboken::Conversions::PythonToCppConversion pythonToCpp[4];
    SBK_UNUSED(pythonToCpp)
    const Py_ssize_t numArgs = PyTuple_Size(args);
    SBK_UNUSED(numArgs)
    PyObject *pyArgs[] = {nullptr, nullptr, nullptr, nullptr};

    // invalid argument lengths

    if (PyArg_UnpackTuple(args, "priceToY", 4, 4, &(pyArgs[0]), &(pyArgs[1]), &(pyArgs[2]), &(pyArgs[3])) == 0)
        return {};


    // Overloaded function decisor
    // 0: BaseChart::priceToY(double,int,double,double)->float
    if (numArgs == 4
        && (pythonToCpp[0] = Shiboken::Conversions::pythonToCppConversion(Shiboken::Conversions::PrimitiveTypeConverter<double>(), (pyArgs[0])))
        && (pythonToCpp[1] = Shiboken::Conversions::pythonToCppConversion(Shiboken::Conversions::PrimitiveTypeConverter<int>(), (pyArgs[1])))
        && (pythonToCpp[2] = Shiboken::Conversions::pythonToCppConversion(Shiboken::Conversions::PrimitiveTypeConverter<double>(), (pyArgs[2])))
        && (pythonToCpp[3] = Shiboken::Conversions::pythonToCppConversion(Shiboken::Conversions::PrimitiveTypeConverter<double>(), (pyArgs[3])))) {
        overloadId = 0; // priceToY(double,int,double,double)
    }

    // Function signature not found.
    if (overloadId == -1)
        return Shiboken::returnWrongArguments(args, "priceToY", errInfo, SbkchartTypeStructs[SBK_BaseChart_IDX]);

    // Call function/method
    {
        double cppArg0;
        pythonToCpp[0](pyArgs[0], &cppArg0);
        int cppArg1;
        pythonToCpp[1](pyArgs[1], &cppArg1);
        double cppArg2;
        pythonToCpp[2](pyArgs[2], &cppArg2);
        double cppArg3;
        pythonToCpp[3](pyArgs[3], &cppArg3);

        if (Shiboken::Errors::occurred() == nullptr) {
            // priceToY(double,int,double,double)
            float cppResult = cppSelf->priceToY(cppArg0, cppArg1, cppArg2, cppArg3);
            pyResult = Shiboken::Conversions::copyToPython(Shiboken::Conversions::PrimitiveTypeConverter<float>(), &cppResult);
        }
    }

    return Sbk_ReturnFromPython_Result(pyResult);
}

static PyObject *Sbk_BaseChartFunc_readJsonFromFile(PyObject *self, PyObject *pyArg)
{
    SBK_UNUSED(self)
    PyObject *pyResult{};
    Shiboken::AutoDecRef errInfo{};
    Shiboken::PythonContextMarker pcm;
    int overloadId = -1;
    Shiboken::Conversions::PythonToCppConversion pythonToCpp;
    SBK_UNUSED(pythonToCpp)

    // Overloaded function decisor
    // 0: static BaseChart::readJsonFromFile(std::string)->std::vector<Candle>
    if ((pythonToCpp = Shiboken::Conversions::pythonToCppConversion(Shiboken::Conversions::PrimitiveTypeConverter<std::string>(), (pyArg)))) {
        overloadId = 0; // readJsonFromFile(std::string)
    }

    // Function signature not found.
    if (overloadId == -1)
        return Shiboken::returnWrongArguments(pyArg, "readJsonFromFile", errInfo, SbkchartTypeStructs[SBK_BaseChart_IDX]);

    // Call function/method
    {
        std::string cppArg0;
        pythonToCpp(pyArg, &cppArg0);

        if (Shiboken::Errors::occurred() == nullptr) {
            // readJsonFromFile(std::string)
            std::vector<Candle> cppResult = ::BaseChart::readJsonFromFile(cppArg0);
            pyResult = Shiboken::Conversions::copyToPython(SbkchartTypeConverters[SBK_chart_std_vector_Candle_IDX], &cppResult);
        }
    }

    return Sbk_ReturnFromPython_Result(pyResult);
}

static PyObject *Sbk_BaseChartFunc_readTimeframeFromJson(PyObject *self, PyObject *pyArg)
{
    SBK_UNUSED(self)
    PyObject *pyResult{};
    Shiboken::AutoDecRef errInfo{};
    Shiboken::PythonContextMarker pcm;
    int overloadId = -1;
    Shiboken::Conversions::PythonToCppConversion pythonToCpp;
    SBK_UNUSED(pythonToCpp)

    // Overloaded function decisor
    // 0: static BaseChart::readTimeframeFromJson(std::string)->int
    if ((pythonToCpp = Shiboken::Conversions::pythonToCppConversion(Shiboken::Conversions::PrimitiveTypeConverter<std::string>(), (pyArg)))) {
        overloadId = 0; // readTimeframeFromJson(std::string)
    }

    // Function signature not found.
    if (overloadId == -1)
        return Shiboken::returnWrongArguments(pyArg, "readTimeframeFromJson", errInfo, SbkchartTypeStructs[SBK_BaseChart_IDX]);

    // Call function/method
    {
        std::string cppArg0;
        pythonToCpp(pyArg, &cppArg0);

        if (Shiboken::Errors::occurred() == nullptr) {
            // readTimeframeFromJson(std::string)
            int cppResult = ::BaseChart::readTimeframeFromJson(cppArg0);
            pyResult = Shiboken::Conversions::copyToPython(Shiboken::Conversions::PrimitiveTypeConverter<int>(), &cppResult);
        }
    }

    return Sbk_ReturnFromPython_Result(pyResult);
}

static PyObject *Sbk_BaseChartFunc_resizeGL(PyObject *self, PyObject *args)
{
    if (!Shiboken::Object::isValid(self))
        return {};
    auto *cppSelf = static_cast<BaseChartWrapper *>(reinterpret_cast< ::BaseChart *>(Shiboken::Conversions::cppPointer(Shiboken::Module::get(SbkchartTypeStructs[SBK_BaseChart_IDX]), reinterpret_cast<SbkObject *>(self))));
    SBK_UNUSED(cppSelf)
    Shiboken::AutoDecRef errInfo{};
    Shiboken::PythonContextMarker pcm;
    int overloadId = -1;
    Shiboken::Conversions::PythonToCppConversion pythonToCpp[2];
    SBK_UNUSED(pythonToCpp)
    const Py_ssize_t numArgs = PyTuple_Size(args);
    SBK_UNUSED(numArgs)
    PyObject *pyArgs[] = {nullptr, nullptr};

    // invalid argument lengths

    if (PyArg_UnpackTuple(args, "resizeGL", 2, 2, &(pyArgs[0]), &(pyArgs[1])) == 0)
        return {};


    // Overloaded function decisor
    // 0: QOpenGLWidget::resizeGL(int,int)
    if (numArgs == 2
        && (pythonToCpp[0] = Shiboken::Conversions::pythonToCppConversion(Shiboken::Conversions::PrimitiveTypeConverter<int>(), (pyArgs[0])))
        && (pythonToCpp[1] = Shiboken::Conversions::pythonToCppConversion(Shiboken::Conversions::PrimitiveTypeConverter<int>(), (pyArgs[1])))) {
        overloadId = 0; // resizeGL(int,int)
    }

    // Function signature not found.
    if (overloadId == -1)
        return Shiboken::returnWrongArguments(args, "resizeGL", errInfo, SbkchartTypeStructs[SBK_BaseChart_IDX]);

    // Call function/method
    {
        int cppArg0;
        pythonToCpp[0](pyArgs[0], &cppArg0);
        int cppArg1;
        pythonToCpp[1](pyArgs[1], &cppArg1);

        if (Shiboken::Errors::occurred() == nullptr) {
            // resizeGL(int,int)
            static_cast<BaseChartWrapper *>(cppSelf)->BaseChartWrapper::resizeGL_protected(cppArg0, cppArg1);
        }
    }

     return Sbk_ReturnFromPython_None();
}

static PyObject *Sbk_BaseChartFunc_setAccMax(PyObject *self, PyObject *pyArg)
{
    if (!Shiboken::Object::isValid(self))
        return {};
    auto *cppSelf = static_cast<BaseChartWrapper *>(reinterpret_cast< ::BaseChart *>(Shiboken::Conversions::cppPointer(Shiboken::Module::get(SbkchartTypeStructs[SBK_BaseChart_IDX]), reinterpret_cast<SbkObject *>(self))));
    SBK_UNUSED(cppSelf)
    Shiboken::AutoDecRef errInfo{};
    Shiboken::PythonContextMarker pcm;
    int overloadId = -1;
    Shiboken::Conversions::PythonToCppConversion pythonToCpp;
    SBK_UNUSED(pythonToCpp)

    // Overloaded function decisor
    // 0: BaseChart::setAccMax(float)
    if ((pythonToCpp = Shiboken::Conversions::pythonToCppConversion(Shiboken::Conversions::PrimitiveTypeConverter<float>(), (pyArg)))) {
        overloadId = 0; // setAccMax(float)
    }

    // Function signature not found.
    if (overloadId == -1)
        return Shiboken::returnWrongArguments(pyArg, "setAccMax", errInfo, SbkchartTypeStructs[SBK_BaseChart_IDX]);

    // Call function/method
    {
        float cppArg0;
        pythonToCpp(pyArg, &cppArg0);

        if (Shiboken::Errors::occurred() == nullptr) {
            // setAccMax(float)
            cppSelf->setAccMax(cppArg0);
        }
    }

     return Sbk_ReturnFromPython_None();
}

static PyObject *Sbk_BaseChartFunc_setAccStep(PyObject *self, PyObject *pyArg)
{
    if (!Shiboken::Object::isValid(self))
        return {};
    auto *cppSelf = static_cast<BaseChartWrapper *>(reinterpret_cast< ::BaseChart *>(Shiboken::Conversions::cppPointer(Shiboken::Module::get(SbkchartTypeStructs[SBK_BaseChart_IDX]), reinterpret_cast<SbkObject *>(self))));
    SBK_UNUSED(cppSelf)
    Shiboken::AutoDecRef errInfo{};
    Shiboken::PythonContextMarker pcm;
    int overloadId = -1;
    Shiboken::Conversions::PythonToCppConversion pythonToCpp;
    SBK_UNUSED(pythonToCpp)

    // Overloaded function decisor
    // 0: BaseChart::setAccStep(float)
    if ((pythonToCpp = Shiboken::Conversions::pythonToCppConversion(Shiboken::Conversions::PrimitiveTypeConverter<float>(), (pyArg)))) {
        overloadId = 0; // setAccStep(float)
    }

    // Function signature not found.
    if (overloadId == -1)
        return Shiboken::returnWrongArguments(pyArg, "setAccStep", errInfo, SbkchartTypeStructs[SBK_BaseChart_IDX]);

    // Call function/method
    {
        float cppArg0;
        pythonToCpp(pyArg, &cppArg0);

        if (Shiboken::Errors::occurred() == nullptr) {
            // setAccStep(float)
            cppSelf->setAccStep(cppArg0);
        }
    }

     return Sbk_ReturnFromPython_None();
}

static PyObject *Sbk_BaseChartFunc_setCurrentState(PyObject *self)
{
    if (!Shiboken::Object::isValid(self))
        return {};
    auto *cppSelf = static_cast<BaseChartWrapper *>(reinterpret_cast< ::BaseChart *>(Shiboken::Conversions::cppPointer(Shiboken::Module::get(SbkchartTypeStructs[SBK_BaseChart_IDX]), reinterpret_cast<SbkObject *>(self))));
    SBK_UNUSED(cppSelf)
    Shiboken::PythonContextMarker pcm;

    // Call function/method
    {

        // setCurrentState()
        static_cast<BaseChartWrapper *>(cppSelf)->BaseChartWrapper::setCurrentState_protected();
    }

     return Sbk_ReturnFromPython_None();
}

static PyObject *Sbk_BaseChartFunc_setPeriod(PyObject *self, PyObject *pyArg)
{
    if (!Shiboken::Object::isValid(self))
        return {};
    auto *cppSelf = static_cast<BaseChartWrapper *>(reinterpret_cast< ::BaseChart *>(Shiboken::Conversions::cppPointer(Shiboken::Module::get(SbkchartTypeStructs[SBK_BaseChart_IDX]), reinterpret_cast<SbkObject *>(self))));
    SBK_UNUSED(cppSelf)
    Shiboken::AutoDecRef errInfo{};
    Shiboken::PythonContextMarker pcm;
    int overloadId = -1;
    Shiboken::Conversions::PythonToCppConversion pythonToCpp;
    SBK_UNUSED(pythonToCpp)

    // Overloaded function decisor
    // 0: BaseChart::setPeriod(int)
    if ((pythonToCpp = Shiboken::Conversions::pythonToCppConversion(Shiboken::Conversions::PrimitiveTypeConverter<int>(), (pyArg)))) {
        overloadId = 0; // setPeriod(int)
    }

    // Function signature not found.
    if (overloadId == -1)
        return Shiboken::returnWrongArguments(pyArg, "setPeriod", errInfo, SbkchartTypeStructs[SBK_BaseChart_IDX]);

    // Call function/method
    {
        int cppArg0;
        pythonToCpp(pyArg, &cppArg0);

        if (Shiboken::Errors::occurred() == nullptr) {
            // setPeriod(int)
            cppSelf->setPeriod(cppArg0);
        }
    }

     return Sbk_ReturnFromPython_None();
}

static PyObject *Sbk_BaseChartFunc_setupPriceRangeAnimation(PyObject *self)
{
    if (!Shiboken::Object::isValid(self))
        return {};
    auto *cppSelf = static_cast<BaseChartWrapper *>(reinterpret_cast< ::BaseChart *>(Shiboken::Conversions::cppPointer(Shiboken::Module::get(SbkchartTypeStructs[SBK_BaseChart_IDX]), reinterpret_cast<SbkObject *>(self))));
    SBK_UNUSED(cppSelf)
    Shiboken::PythonContextMarker pcm;

    // Call function/method
    {

        // setupPriceRangeAnimation()
        static_cast<BaseChartWrapper *>(cppSelf)->BaseChartWrapper::setupPriceRangeAnimation_protected();
    }

     return Sbk_ReturnFromPython_None();
}

static PyObject *Sbk_BaseChartFunc_timestampToX(PyObject *self, PyObject *pyArg)
{
    if (!Shiboken::Object::isValid(self))
        return {};
    auto *cppSelf = static_cast<BaseChartWrapper *>(reinterpret_cast< ::BaseChart *>(Shiboken::Conversions::cppPointer(Shiboken::Module::get(SbkchartTypeStructs[SBK_BaseChart_IDX]), reinterpret_cast<SbkObject *>(self))));
    SBK_UNUSED(cppSelf)
    PyObject *pyResult{};
    Shiboken::AutoDecRef errInfo{};
    Shiboken::PythonContextMarker pcm;
    int overloadId = -1;
    Shiboken::Conversions::PythonToCppConversion pythonToCpp;
    SBK_UNUSED(pythonToCpp)

    // Overloaded function decisor
    // 0: BaseChart::timestampToX(qulonglong)->double
    if ((pythonToCpp = Shiboken::Conversions::pythonToCppConversion(Shiboken::Conversions::PrimitiveTypeConverter<unsigned long long>(), (pyArg)))) {
        overloadId = 0; // timestampToX(qulonglong)
    }

    // Function signature not found.
    if (overloadId == -1)
        return Shiboken::returnWrongArguments(pyArg, "timestampToX", errInfo, SbkchartTypeStructs[SBK_BaseChart_IDX]);

    // Call function/method
    {
        unsigned long long cppArg0;
        pythonToCpp(pyArg, &cppArg0);

        if (Shiboken::Errors::occurred() == nullptr) {
            // timestampToX(qulonglong)
            double cppResult = cppSelf->timestampToX(cppArg0);
            pyResult = Shiboken::Conversions::copyToPython(Shiboken::Conversions::PrimitiveTypeConverter<double>(), &cppResult);
        }
    }

    return Sbk_ReturnFromPython_Result(pyResult);
}

static PyObject *Sbk_BaseChartFunc_updateVisibleCandles(PyObject *self)
{
    if (!Shiboken::Object::isValid(self))
        return {};
    auto *cppSelf = static_cast<BaseChartWrapper *>(reinterpret_cast< ::BaseChart *>(Shiboken::Conversions::cppPointer(Shiboken::Module::get(SbkchartTypeStructs[SBK_BaseChart_IDX]), reinterpret_cast<SbkObject *>(self))));
    SBK_UNUSED(cppSelf)
    Shiboken::PythonContextMarker pcm;

    // Call function/method
    {

        // updateVisibleCandles()
        static_cast<BaseChartWrapper *>(cppSelf)->BaseChartWrapper::updateVisibleCandles_protected();
    }

     return Sbk_ReturnFromPython_None();
}

static PyObject *Sbk_BaseChartFunc_xToTimestamp(PyObject *self, PyObject *pyArg)
{
    if (!Shiboken::Object::isValid(self))
        return {};
    auto *cppSelf = static_cast<BaseChartWrapper *>(reinterpret_cast< ::BaseChart *>(Shiboken::Conversions::cppPointer(Shiboken::Module::get(SbkchartTypeStructs[SBK_BaseChart_IDX]), reinterpret_cast<SbkObject *>(self))));
    SBK_UNUSED(cppSelf)
    PyObject *pyResult{};
    Shiboken::AutoDecRef errInfo{};
    Shiboken::PythonContextMarker pcm;
    int overloadId = -1;
    Shiboken::Conversions::PythonToCppConversion pythonToCpp;
    SBK_UNUSED(pythonToCpp)

    // Overloaded function decisor
    // 0: BaseChart::xToTimestamp(float)->double
    if ((pythonToCpp = Shiboken::Conversions::pythonToCppConversion(Shiboken::Conversions::PrimitiveTypeConverter<float>(), (pyArg)))) {
        overloadId = 0; // xToTimestamp(float)
    }

    // Function signature not found.
    if (overloadId == -1)
        return Shiboken::returnWrongArguments(pyArg, "xToTimestamp", errInfo, SbkchartTypeStructs[SBK_BaseChart_IDX]);

    // Call function/method
    {
        float cppArg0;
        pythonToCpp(pyArg, &cppArg0);

        if (Shiboken::Errors::occurred() == nullptr) {
            // xToTimestamp(float)
            double cppResult = cppSelf->xToTimestamp(cppArg0);
            pyResult = Shiboken::Conversions::copyToPython(Shiboken::Conversions::PrimitiveTypeConverter<double>(), &cppResult);
        }
    }

    return Sbk_ReturnFromPython_Result(pyResult);
}

static PyObject *Sbk_BaseChartFunc_yToPrice(PyObject *self, PyObject *args)
{
    if (!Shiboken::Object::isValid(self))
        return {};
    auto *cppSelf = static_cast<BaseChartWrapper *>(reinterpret_cast< ::BaseChart *>(Shiboken::Conversions::cppPointer(Shiboken::Module::get(SbkchartTypeStructs[SBK_BaseChart_IDX]), reinterpret_cast<SbkObject *>(self))));
    SBK_UNUSED(cppSelf)
    PyObject *pyResult{};
    Shiboken::AutoDecRef errInfo{};
    Shiboken::PythonContextMarker pcm;
    int overloadId = -1;
    Shiboken::Conversions::PythonToCppConversion pythonToCpp[4];
    SBK_UNUSED(pythonToCpp)
    const Py_ssize_t numArgs = PyTuple_Size(args);
    SBK_UNUSED(numArgs)
    PyObject *pyArgs[] = {nullptr, nullptr, nullptr, nullptr};

    // invalid argument lengths

    if (PyArg_UnpackTuple(args, "yToPrice", 4, 4, &(pyArgs[0]), &(pyArgs[1]), &(pyArgs[2]), &(pyArgs[3])) == 0)
        return {};


    // Overloaded function decisor
    // 0: BaseChart::yToPrice(float,int,double,double)->double
    if (numArgs == 4
        && (pythonToCpp[0] = Shiboken::Conversions::pythonToCppConversion(Shiboken::Conversions::PrimitiveTypeConverter<float>(), (pyArgs[0])))
        && (pythonToCpp[1] = Shiboken::Conversions::pythonToCppConversion(Shiboken::Conversions::PrimitiveTypeConverter<int>(), (pyArgs[1])))
        && (pythonToCpp[2] = Shiboken::Conversions::pythonToCppConversion(Shiboken::Conversions::PrimitiveTypeConverter<double>(), (pyArgs[2])))
        && (pythonToCpp[3] = Shiboken::Conversions::pythonToCppConversion(Shiboken::Conversions::PrimitiveTypeConverter<double>(), (pyArgs[3])))) {
        overloadId = 0; // yToPrice(float,int,double,double)
    }

    // Function signature not found.
    if (overloadId == -1)
        return Shiboken::returnWrongArguments(args, "yToPrice", errInfo, SbkchartTypeStructs[SBK_BaseChart_IDX]);

    // Call function/method
    {
        float cppArg0;
        pythonToCpp[0](pyArgs[0], &cppArg0);
        int cppArg1;
        pythonToCpp[1](pyArgs[1], &cppArg1);
        double cppArg2;
        pythonToCpp[2](pyArgs[2], &cppArg2);
        double cppArg3;
        pythonToCpp[3](pyArgs[3], &cppArg3);

        if (Shiboken::Errors::occurred() == nullptr) {
            // yToPrice(float,int,double,double)
            double cppResult = cppSelf->yToPrice(cppArg0, cppArg1, cppArg2, cppArg3);
            pyResult = Shiboken::Conversions::copyToPython(Shiboken::Conversions::PrimitiveTypeConverter<double>(), &cppResult);
        }
    }

    return Sbk_ReturnFromPython_Result(pyResult);
}


static const char *Sbk_BaseChart_PropertyStrings[] = {
    nullptr // Sentinel
};

static PyMethodDef Sbk_BaseChart_methods[] = {
    {"addExtendedRay", reinterpret_cast<PyCFunction>(Sbk_BaseChartFunc_addExtendedRay), METH_VARARGS|METH_KEYWORDS, nullptr},
    {"addExtendedRayU", reinterpret_cast<PyCFunction>(Sbk_BaseChartFunc_addExtendedRayU), METH_NOARGS, nullptr},
    {"addHorizontalLine", reinterpret_cast<PyCFunction>(Sbk_BaseChartFunc_addHorizontalLine), METH_VARARGS|METH_KEYWORDS, nullptr},
    {"addHorizontalLineU", reinterpret_cast<PyCFunction>(Sbk_BaseChartFunc_addHorizontalLineU), METH_NOARGS, nullptr},
    {"addRectangle", reinterpret_cast<PyCFunction>(Sbk_BaseChartFunc_addRectangle), METH_VARARGS|METH_KEYWORDS, nullptr},
    {"addRectangleU", reinterpret_cast<PyCFunction>(Sbk_BaseChartFunc_addRectangleU), METH_NOARGS, nullptr},
    {"addTrendLine", reinterpret_cast<PyCFunction>(Sbk_BaseChartFunc_addTrendLine), METH_VARARGS|METH_KEYWORDS, nullptr},
    {"addTrendLineU", reinterpret_cast<PyCFunction>(Sbk_BaseChartFunc_addTrendLineU), METH_NOARGS, nullptr},
    {"addVerticalLine", reinterpret_cast<PyCFunction>(Sbk_BaseChartFunc_addVerticalLine), METH_VARARGS|METH_KEYWORDS, nullptr},
    {"addVerticalLineU", reinterpret_cast<PyCFunction>(Sbk_BaseChartFunc_addVerticalLineU), METH_NOARGS, nullptr},
    {"animatePriceRange", reinterpret_cast<PyCFunction>(Sbk_BaseChartFunc_animatePriceRange), METH_NOARGS, nullptr},
    {"calcLocalCandleLeftFromIdx", reinterpret_cast<PyCFunction>(Sbk_BaseChartFunc_calcLocalCandleLeftFromIdx), METH_O, nullptr},
    {"calcNearestCandleCenterToX", reinterpret_cast<PyCFunction>(Sbk_BaseChartFunc_calcNearestCandleCenterToX), METH_NOARGS, nullptr},
    {"calcNearestCandleToX", reinterpret_cast<PyCFunction>(Sbk_BaseChartFunc_calcNearestCandleToX), METH_NOARGS, nullptr},
    {"calculateHorizontalGridInterval", reinterpret_cast<PyCFunction>(Sbk_BaseChartFunc_calculateHorizontalGridInterval), METH_VARARGS, nullptr},
    {"clearDrawing", reinterpret_cast<PyCFunction>(Sbk_BaseChartFunc_clearDrawing), METH_O, nullptr},
    {"clearDrawings", reinterpret_cast<PyCFunction>(Sbk_BaseChartFunc_clearDrawings), METH_NOARGS, nullptr},
    {"drawCursorLines", reinterpret_cast<PyCFunction>(Sbk_BaseChartFunc_drawCursorLines), METH_NOARGS, nullptr},
    {"drawGrids", reinterpret_cast<PyCFunction>(Sbk_BaseChartFunc_drawGrids), METH_NOARGS, nullptr},
    {"drawHorizontalGrids", reinterpret_cast<PyCFunction>(Sbk_BaseChartFunc_drawHorizontalGrids), METH_NOARGS, nullptr},
    {"drawPrice", reinterpret_cast<PyCFunction>(Sbk_BaseChartFunc_drawPrice), METH_NOARGS, nullptr},
    {"drawToolTip", reinterpret_cast<PyCFunction>(Sbk_BaseChartFunc_drawToolTip), METH_NOARGS, nullptr},
    {"drawVerticalGridsAligned", reinterpret_cast<PyCFunction>(Sbk_BaseChartFunc_drawVerticalGridsAligned), METH_NOARGS, nullptr},
    {"drawVerticalGridsNonAligned", reinterpret_cast<PyCFunction>(Sbk_BaseChartFunc_drawVerticalGridsNonAligned), METH_NOARGS, nullptr},
    {"getAlignmentOffset", reinterpret_cast<PyCFunction>(Sbk_BaseChartFunc_getAlignmentOffset), METH_VARARGS, nullptr},
    {"getCandleTotWidth", reinterpret_cast<PyCFunction>(Sbk_BaseChartFunc_getCandleTotWidth), METH_NOARGS, nullptr},
    {"getCurrentlyVisibleRangeNoConstraints", reinterpret_cast<PyCFunction>(Sbk_BaseChartFunc_getCurrentlyVisibleRangeNoConstraints), METH_NOARGS, nullptr},
    {"getDataLen", reinterpret_cast<PyCFunction>(Sbk_BaseChartFunc_getDataLen), METH_NOARGS, nullptr},
    {"getSelectedDrawingIndex", reinterpret_cast<PyCFunction>(Sbk_BaseChartFunc_getSelectedDrawingIndex), METH_NOARGS, nullptr},
    {"getTimeFromIdxNoConstraints", reinterpret_cast<PyCFunction>(Sbk_BaseChartFunc_getTimeFromIdxNoConstraints), METH_O, nullptr},
    {"initializeGL", reinterpret_cast<PyCFunction>(Sbk_BaseChartFunc_initializeGL), METH_NOARGS, nullptr},
    {"isModifyingDrawing", reinterpret_cast<PyCFunction>(Sbk_BaseChartFunc_isModifyingDrawing), METH_NOARGS, nullptr},
    {"mouseMoveEvent", reinterpret_cast<PyCFunction>(Sbk_BaseChartFunc_mouseMoveEvent), METH_O, nullptr},
    {"mousePressEvent", reinterpret_cast<PyCFunction>(Sbk_BaseChartFunc_mousePressEvent), METH_O, nullptr},
    {"mouseReleaseEvent", reinterpret_cast<PyCFunction>(Sbk_BaseChartFunc_mouseReleaseEvent), METH_O, nullptr},
    {"paintGL", reinterpret_cast<PyCFunction>(Sbk_BaseChartFunc_paintGL), METH_NOARGS, nullptr},
    {"priceToY", reinterpret_cast<PyCFunction>(Sbk_BaseChartFunc_priceToY), METH_VARARGS, nullptr},
    {"readJsonFromFile", reinterpret_cast<PyCFunction>(Sbk_BaseChartFunc_readJsonFromFile), METH_O|METH_STATIC, nullptr},
    {"readTimeframeFromJson", reinterpret_cast<PyCFunction>(Sbk_BaseChartFunc_readTimeframeFromJson), METH_O|METH_STATIC, nullptr},
    {"resizeGL", reinterpret_cast<PyCFunction>(Sbk_BaseChartFunc_resizeGL), METH_VARARGS, nullptr},
    {"setAccMax", reinterpret_cast<PyCFunction>(Sbk_BaseChartFunc_setAccMax), METH_O, nullptr},
    {"setAccStep", reinterpret_cast<PyCFunction>(Sbk_BaseChartFunc_setAccStep), METH_O, nullptr},
    {"setCurrentState", reinterpret_cast<PyCFunction>(Sbk_BaseChartFunc_setCurrentState), METH_NOARGS, nullptr},
    {"setPeriod", reinterpret_cast<PyCFunction>(Sbk_BaseChartFunc_setPeriod), METH_O, nullptr},
    {"setupPriceRangeAnimation", reinterpret_cast<PyCFunction>(Sbk_BaseChartFunc_setupPriceRangeAnimation), METH_NOARGS, nullptr},
    {"timestampToX", reinterpret_cast<PyCFunction>(Sbk_BaseChartFunc_timestampToX), METH_O, nullptr},
    {"updateVisibleCandles", reinterpret_cast<PyCFunction>(Sbk_BaseChartFunc_updateVisibleCandles), METH_NOARGS, nullptr},
    {"xToTimestamp", reinterpret_cast<PyCFunction>(Sbk_BaseChartFunc_xToTimestamp), METH_O, nullptr},
    {"yToPrice", reinterpret_cast<PyCFunction>(Sbk_BaseChartFunc_yToPrice), METH_VARARGS, nullptr},
    {nullptr, nullptr, 0, nullptr} // Sentinel
};

static int Sbk_BaseChart_setattro(PyObject *self, PyObject *name, PyObject *value)
{
    PySide::Feature::Select(self);
    if (value != nullptr && PyCallable_Check(value) != 0) {
        auto plain_inst = reinterpret_cast< ::BaseChart *>(Shiboken::Conversions::cppPointer(Shiboken::Module::get(SbkchartTypeStructs[SBK_BaseChart_IDX]), reinterpret_cast<SbkObject *>(self)));
        auto *inst = dynamic_cast<BaseChartWrapper *>(plain_inst);
        if (inst != nullptr)
            inst->resetPyMethodCache();
    }
    Shiboken::AutoDecRef pp(reinterpret_cast<PyObject *>(PySide::Property::getObject(self, name)));
    if (!pp.isNull())
        return PySide::Property::setValue(reinterpret_cast<PySideProperty *>(pp.object()), self, value);
    return PyObject_GenericSetAttr(self, name, value);
}

static PyObject *Sbk_BaseChart_get_timeframe(PyObject *self, void * /* closure */)
{
    if (!Shiboken::Object::isValid(self))
        return {};
    auto *cppSelf = static_cast<BaseChartWrapper *>(reinterpret_cast< ::BaseChart *>(Shiboken::Conversions::cppPointer(Shiboken::Module::get(SbkchartTypeStructs[SBK_BaseChart_IDX]), reinterpret_cast<SbkObject *>(self))));
    SBK_UNUSED(cppSelf)
    int cppOut_local = cppSelf->timeframe;
    PyObject *pyOut = {};
    pyOut = Shiboken::Conversions::copyToPython(Shiboken::Conversions::PrimitiveTypeConverter<int>(), &cppOut_local);
    return pyOut;
}
static int Sbk_BaseChart_set_timeframe(PyObject *self, PyObject *pyIn, void * /* closure */)
{
    if (!Shiboken::Object::isValid(self))
        return 0;
    auto *cppSelf = static_cast<BaseChartWrapper *>(reinterpret_cast< ::BaseChart *>(Shiboken::Conversions::cppPointer(Shiboken::Module::get(SbkchartTypeStructs[SBK_BaseChart_IDX]), reinterpret_cast<SbkObject *>(self))));
    SBK_UNUSED(cppSelf)
    if (pyIn == nullptr) {
        Shiboken::Errors::setInvalidTypeDeletion("timeframe");
        return -1;
    }
    Shiboken::Conversions::PythonToCppConversion pythonToCpp;
    if (!(pythonToCpp = Shiboken::Conversions::pythonToCppConversion(Shiboken::Conversions::PrimitiveTypeConverter<int>(), (pyIn)))) {
        Shiboken::Errors::setSetterTypeError("timeframe", "int");
        return -1;
    }

    auto cppOut_local = cppSelf->timeframe;
    pythonToCpp(pyIn, &cppOut_local);
    cppSelf->timeframe = cppOut_local;

    return 0;
}

static PyObject *Sbk_BaseChart_get_bottomRectHeight(PyObject *self, void * /* closure */)
{
    if (!Shiboken::Object::isValid(self))
        return {};
    auto *cppSelf = static_cast<BaseChartWrapper *>(reinterpret_cast< ::BaseChart *>(Shiboken::Conversions::cppPointer(Shiboken::Module::get(SbkchartTypeStructs[SBK_BaseChart_IDX]), reinterpret_cast<SbkObject *>(self))));
    SBK_UNUSED(cppSelf)
    int cppOut_local = cppSelf->bottomRectHeight;
    PyObject *pyOut = {};
    pyOut = Shiboken::Conversions::copyToPython(Shiboken::Conversions::PrimitiveTypeConverter<int>(), &cppOut_local);
    return pyOut;
}
static int Sbk_BaseChart_set_bottomRectHeight(PyObject *self, PyObject *pyIn, void * /* closure */)
{
    if (!Shiboken::Object::isValid(self))
        return 0;
    auto *cppSelf = static_cast<BaseChartWrapper *>(reinterpret_cast< ::BaseChart *>(Shiboken::Conversions::cppPointer(Shiboken::Module::get(SbkchartTypeStructs[SBK_BaseChart_IDX]), reinterpret_cast<SbkObject *>(self))));
    SBK_UNUSED(cppSelf)
    if (pyIn == nullptr) {
        Shiboken::Errors::setInvalidTypeDeletion("bottomRectHeight");
        return -1;
    }
    Shiboken::Conversions::PythonToCppConversion pythonToCpp;
    if (!(pythonToCpp = Shiboken::Conversions::pythonToCppConversion(Shiboken::Conversions::PrimitiveTypeConverter<int>(), (pyIn)))) {
        Shiboken::Errors::setSetterTypeError("bottomRectHeight", "int");
        return -1;
    }

    auto cppOut_local = cppSelf->bottomRectHeight;
    pythonToCpp(pyIn, &cppOut_local);
    cppSelf->bottomRectHeight = cppOut_local;

    return 0;
}

static PyObject *Sbk_BaseChart_get_paddingTop(PyObject *self, void * /* closure */)
{
    if (!Shiboken::Object::isValid(self))
        return {};
    auto *cppSelf = static_cast<BaseChartWrapper *>(reinterpret_cast< ::BaseChart *>(Shiboken::Conversions::cppPointer(Shiboken::Module::get(SbkchartTypeStructs[SBK_BaseChart_IDX]), reinterpret_cast<SbkObject *>(self))));
    SBK_UNUSED(cppSelf)
    int cppOut_local = cppSelf->paddingTop;
    PyObject *pyOut = {};
    pyOut = Shiboken::Conversions::copyToPython(Shiboken::Conversions::PrimitiveTypeConverter<int>(), &cppOut_local);
    return pyOut;
}
static int Sbk_BaseChart_set_paddingTop(PyObject *self, PyObject *pyIn, void * /* closure */)
{
    if (!Shiboken::Object::isValid(self))
        return 0;
    auto *cppSelf = static_cast<BaseChartWrapper *>(reinterpret_cast< ::BaseChart *>(Shiboken::Conversions::cppPointer(Shiboken::Module::get(SbkchartTypeStructs[SBK_BaseChart_IDX]), reinterpret_cast<SbkObject *>(self))));
    SBK_UNUSED(cppSelf)
    if (pyIn == nullptr) {
        Shiboken::Errors::setInvalidTypeDeletion("paddingTop");
        return -1;
    }
    Shiboken::Conversions::PythonToCppConversion pythonToCpp;
    if (!(pythonToCpp = Shiboken::Conversions::pythonToCppConversion(Shiboken::Conversions::PrimitiveTypeConverter<int>(), (pyIn)))) {
        Shiboken::Errors::setSetterTypeError("paddingTop", "int");
        return -1;
    }

    auto cppOut_local = cppSelf->paddingTop;
    pythonToCpp(pyIn, &cppOut_local);
    cppSelf->paddingTop = cppOut_local;

    return 0;
}

static PyObject *Sbk_BaseChart_get_paddingBottom(PyObject *self, void * /* closure */)
{
    if (!Shiboken::Object::isValid(self))
        return {};
    auto *cppSelf = static_cast<BaseChartWrapper *>(reinterpret_cast< ::BaseChart *>(Shiboken::Conversions::cppPointer(Shiboken::Module::get(SbkchartTypeStructs[SBK_BaseChart_IDX]), reinterpret_cast<SbkObject *>(self))));
    SBK_UNUSED(cppSelf)
    int cppOut_local = cppSelf->paddingBottom;
    PyObject *pyOut = {};
    pyOut = Shiboken::Conversions::copyToPython(Shiboken::Conversions::PrimitiveTypeConverter<int>(), &cppOut_local);
    return pyOut;
}
static int Sbk_BaseChart_set_paddingBottom(PyObject *self, PyObject *pyIn, void * /* closure */)
{
    if (!Shiboken::Object::isValid(self))
        return 0;
    auto *cppSelf = static_cast<BaseChartWrapper *>(reinterpret_cast< ::BaseChart *>(Shiboken::Conversions::cppPointer(Shiboken::Module::get(SbkchartTypeStructs[SBK_BaseChart_IDX]), reinterpret_cast<SbkObject *>(self))));
    SBK_UNUSED(cppSelf)
    if (pyIn == nullptr) {
        Shiboken::Errors::setInvalidTypeDeletion("paddingBottom");
        return -1;
    }
    Shiboken::Conversions::PythonToCppConversion pythonToCpp;
    if (!(pythonToCpp = Shiboken::Conversions::pythonToCppConversion(Shiboken::Conversions::PrimitiveTypeConverter<int>(), (pyIn)))) {
        Shiboken::Errors::setSetterTypeError("paddingBottom", "int");
        return -1;
    }

    auto cppOut_local = cppSelf->paddingBottom;
    pythonToCpp(pyIn, &cppOut_local);
    cppSelf->paddingBottom = cppOut_local;

    return 0;
}

static PyObject *Sbk_BaseChart_get_candleWidth(PyObject *self, void * /* closure */)
{
    if (!Shiboken::Object::isValid(self))
        return {};
    auto *cppSelf = static_cast<BaseChartWrapper *>(reinterpret_cast< ::BaseChart *>(Shiboken::Conversions::cppPointer(Shiboken::Module::get(SbkchartTypeStructs[SBK_BaseChart_IDX]), reinterpret_cast<SbkObject *>(self))));
    SBK_UNUSED(cppSelf)
    PyObject *pyOut = {};
    pyOut = Shiboken::Conversions::copyToPython(Shiboken::Conversions::PrimitiveTypeConverter<float>(), &cppSelf->candleWidth);
    return pyOut;
}
static int Sbk_BaseChart_set_candleWidth(PyObject *self, PyObject *pyIn, void * /* closure */)
{
    if (!Shiboken::Object::isValid(self))
        return 0;
    auto *cppSelf = static_cast<BaseChartWrapper *>(reinterpret_cast< ::BaseChart *>(Shiboken::Conversions::cppPointer(Shiboken::Module::get(SbkchartTypeStructs[SBK_BaseChart_IDX]), reinterpret_cast<SbkObject *>(self))));
    SBK_UNUSED(cppSelf)
    if (pyIn == nullptr) {
        Shiboken::Errors::setInvalidTypeDeletion("candleWidth");
        return -1;
    }
    Shiboken::Conversions::PythonToCppConversion pythonToCpp;
    if (!(pythonToCpp = Shiboken::Conversions::pythonToCppConversion(Shiboken::Conversions::PrimitiveTypeConverter<float>(), (pyIn)))) {
        Shiboken::Errors::setSetterTypeError("candleWidth", "float");
        return -1;
    }

    auto &cppOut_ptr = cppSelf->candleWidth;
    pythonToCpp(pyIn, &cppOut_ptr);

    return 0;
}

static PyObject *Sbk_BaseChart_get_gap(PyObject *self, void * /* closure */)
{
    if (!Shiboken::Object::isValid(self))
        return {};
    auto *cppSelf = static_cast<BaseChartWrapper *>(reinterpret_cast< ::BaseChart *>(Shiboken::Conversions::cppPointer(Shiboken::Module::get(SbkchartTypeStructs[SBK_BaseChart_IDX]), reinterpret_cast<SbkObject *>(self))));
    SBK_UNUSED(cppSelf)
    PyObject *pyOut = {};
    pyOut = Shiboken::Conversions::copyToPython(Shiboken::Conversions::PrimitiveTypeConverter<float>(), &cppSelf->gap);
    return pyOut;
}
static int Sbk_BaseChart_set_gap(PyObject *self, PyObject *pyIn, void * /* closure */)
{
    if (!Shiboken::Object::isValid(self))
        return 0;
    auto *cppSelf = static_cast<BaseChartWrapper *>(reinterpret_cast< ::BaseChart *>(Shiboken::Conversions::cppPointer(Shiboken::Module::get(SbkchartTypeStructs[SBK_BaseChart_IDX]), reinterpret_cast<SbkObject *>(self))));
    SBK_UNUSED(cppSelf)
    if (pyIn == nullptr) {
        Shiboken::Errors::setInvalidTypeDeletion("gap");
        return -1;
    }
    Shiboken::Conversions::PythonToCppConversion pythonToCpp;
    if (!(pythonToCpp = Shiboken::Conversions::pythonToCppConversion(Shiboken::Conversions::PrimitiveTypeConverter<float>(), (pyIn)))) {
        Shiboken::Errors::setSetterTypeError("gap", "float");
        return -1;
    }

    auto &cppOut_ptr = cppSelf->gap;
    pythonToCpp(pyIn, &cppOut_ptr);

    return 0;
}

static PyObject *Sbk_BaseChart_get_data(PyObject *self, void * /* closure */)
{
    if (!Shiboken::Object::isValid(self))
        return {};
    auto *cppSelf = static_cast<BaseChartWrapper *>(reinterpret_cast< ::BaseChart *>(Shiboken::Conversions::cppPointer(Shiboken::Module::get(SbkchartTypeStructs[SBK_BaseChart_IDX]), reinterpret_cast<SbkObject *>(self))));
    SBK_UNUSED(cppSelf)
    PyObject *pyOut = {};
    pyOut = Shiboken::Conversions::copyToPython(SbkchartTypeConverters[SBK_chart_std_vector_Candle_IDX], &cppSelf->data);
    return pyOut;
}
static int Sbk_BaseChart_set_data(PyObject *self, PyObject *pyIn, void * /* closure */)
{
    if (!Shiboken::Object::isValid(self))
        return 0;
    auto *cppSelf = static_cast<BaseChartWrapper *>(reinterpret_cast< ::BaseChart *>(Shiboken::Conversions::cppPointer(Shiboken::Module::get(SbkchartTypeStructs[SBK_BaseChart_IDX]), reinterpret_cast<SbkObject *>(self))));
    SBK_UNUSED(cppSelf)
    if (pyIn == nullptr) {
        Shiboken::Errors::setInvalidTypeDeletion("data");
        return -1;
    }
    Shiboken::Conversions::PythonToCppConversion pythonToCpp;
    if (!(pythonToCpp = Shiboken::Conversions::pythonToCppConversion(SbkchartTypeConverters[SBK_chart_std_vector_Candle_IDX], (pyIn)))) {
        Shiboken::Errors::setSetterTypeError("data", "std::vector");
        return -1;
    }

    auto &cppOut_ptr = cppSelf->data;
    pythonToCpp(pyIn, &cppOut_ptr);

    return 0;
}

static PyObject *Sbk_BaseChart_get_alignmentOffset(PyObject *self, void * /* closure */)
{
    if (!Shiboken::Object::isValid(self))
        return {};
    auto *cppSelf = static_cast<BaseChartWrapper *>(reinterpret_cast< ::BaseChart *>(Shiboken::Conversions::cppPointer(Shiboken::Module::get(SbkchartTypeStructs[SBK_BaseChart_IDX]), reinterpret_cast<SbkObject *>(self))));
    SBK_UNUSED(cppSelf)
    int cppOut_local = cppSelf->alignmentOffset;
    PyObject *pyOut = {};
    pyOut = Shiboken::Conversions::copyToPython(Shiboken::Conversions::PrimitiveTypeConverter<int>(), &cppOut_local);
    return pyOut;
}
static int Sbk_BaseChart_set_alignmentOffset(PyObject *self, PyObject *pyIn, void * /* closure */)
{
    if (!Shiboken::Object::isValid(self))
        return 0;
    auto *cppSelf = static_cast<BaseChartWrapper *>(reinterpret_cast< ::BaseChart *>(Shiboken::Conversions::cppPointer(Shiboken::Module::get(SbkchartTypeStructs[SBK_BaseChart_IDX]), reinterpret_cast<SbkObject *>(self))));
    SBK_UNUSED(cppSelf)
    if (pyIn == nullptr) {
        Shiboken::Errors::setInvalidTypeDeletion("alignmentOffset");
        return -1;
    }
    Shiboken::Conversions::PythonToCppConversion pythonToCpp;
    if (!(pythonToCpp = Shiboken::Conversions::pythonToCppConversion(Shiboken::Conversions::PrimitiveTypeConverter<int>(), (pyIn)))) {
        Shiboken::Errors::setSetterTypeError("alignmentOffset", "int");
        return -1;
    }

    auto cppOut_local = cppSelf->alignmentOffset;
    pythonToCpp(pyIn, &cppOut_local);
    cppSelf->alignmentOffset = cppOut_local;

    return 0;
}


static PyObject *Sbk_BaseChart_get_currentState(PyObject *self, void * /* closure */)
{
    if (!Shiboken::Object::isValid(self))
        return {};
    auto *cppSelf = static_cast<BaseChartWrapper *>(reinterpret_cast< ::BaseChart *>(Shiboken::Conversions::cppPointer(Shiboken::Module::get(SbkchartTypeStructs[SBK_BaseChart_IDX]), reinterpret_cast<SbkObject *>(self))));
    SBK_UNUSED(cppSelf)
    PyObject *pyOut = {};
    pyOut = Shiboken::Conversions::copyToPython(PepType_SETP(reinterpret_cast<SbkEnumType *>(Shiboken::Module::get(SbkPySide6_QtWidgetsTypeStructs[SBK_QFlags_QStyle_StateFlag_IDX])))->flagsConverter, &cppSelf->currentState);
    return pyOut;
}
static int Sbk_BaseChart_set_currentState(PyObject *self, PyObject *pyIn, void * /* closure */)
{
    if (!Shiboken::Object::isValid(self))
        return 0;
    auto *cppSelf = static_cast<BaseChartWrapper *>(reinterpret_cast< ::BaseChart *>(Shiboken::Conversions::cppPointer(Shiboken::Module::get(SbkchartTypeStructs[SBK_BaseChart_IDX]), reinterpret_cast<SbkObject *>(self))));
    SBK_UNUSED(cppSelf)
    if (pyIn == nullptr) {
        Shiboken::Errors::setInvalidTypeDeletion("currentState");
        return -1;
    }
    Shiboken::Conversions::PythonToCppConversion pythonToCpp;
    if (!(pythonToCpp = Shiboken::Conversions::pythonToCppConversion(PepType_SETP(reinterpret_cast<SbkEnumType *>(Shiboken::Module::get(SbkPySide6_QtWidgetsTypeStructs[SBK_QFlags_QStyle_StateFlag_IDX])))->flagsConverter, (pyIn)))) {
        Shiboken::Errors::setSetterTypeError("currentState", "State");
        return -1;
    }

    auto cppOut_local = cppSelf->currentState;
    pythonToCpp(pyIn, &cppOut_local);
    cppSelf->currentState = cppOut_local;

    return 0;
}

static PyObject *Sbk_BaseChart_get_priceRangeAnimationTimer(PyObject *self, void * /* closure */)
{
    if (!Shiboken::Object::isValid(self))
        return {};
    auto *cppSelf = static_cast<BaseChartWrapper *>(reinterpret_cast< ::BaseChart *>(Shiboken::Conversions::cppPointer(Shiboken::Module::get(SbkchartTypeStructs[SBK_BaseChart_IDX]), reinterpret_cast<SbkObject *>(self))));
    SBK_UNUSED(cppSelf)
    PyObject *pyOut = {};
    pyOut = Shiboken::Conversions::pointerToPython(Shiboken::Module::get(SbkPySide6_QtCoreTypeStructs[SBK_QTimer_IDX]), cppSelf->priceRangeAnimationTimer);
    return pyOut;
}
static int Sbk_BaseChart_set_priceRangeAnimationTimer(PyObject *self, PyObject *pyIn, void * /* closure */)
{
    if (!Shiboken::Object::isValid(self))
        return 0;
    auto *cppSelf = static_cast<BaseChartWrapper *>(reinterpret_cast< ::BaseChart *>(Shiboken::Conversions::cppPointer(Shiboken::Module::get(SbkchartTypeStructs[SBK_BaseChart_IDX]), reinterpret_cast<SbkObject *>(self))));
    SBK_UNUSED(cppSelf)
    if (pyIn == nullptr) {
        Shiboken::Errors::setInvalidTypeDeletion("priceRangeAnimationTimer");
        return -1;
    }
    Shiboken::Conversions::PythonToCppConversion pythonToCpp;
    if (!(pythonToCpp = Shiboken::Conversions::pythonToCppPointerConversion(Shiboken::Module::get(SbkPySide6_QtCoreTypeStructs[SBK_QTimer_IDX]), (pyIn)))) {
        Shiboken::Errors::setSetterTypeError("priceRangeAnimationTimer", "QTimer");
        return -1;
    }

    auto *&cppOut_ptr = cppSelf->priceRangeAnimationTimer;
    pythonToCpp(pyIn, &cppOut_ptr);

    Shiboken::Object::keepReference(reinterpret_cast<SbkObject *>(self), "priceRangeAnimationTimer", pyIn);
    return 0;
}

static PyObject *Sbk_BaseChart_get_priceRangeAnimationRunning(PyObject *self, void * /* closure */)
{
    if (!Shiboken::Object::isValid(self))
        return {};
    auto *cppSelf = static_cast<BaseChartWrapper *>(reinterpret_cast< ::BaseChart *>(Shiboken::Conversions::cppPointer(Shiboken::Module::get(SbkchartTypeStructs[SBK_BaseChart_IDX]), reinterpret_cast<SbkObject *>(self))));
    SBK_UNUSED(cppSelf)
    bool cppOut_local = cppSelf->priceRangeAnimationRunning;
    PyObject *pyOut = {};
    pyOut = Shiboken::Conversions::copyToPython(Shiboken::Conversions::PrimitiveTypeConverter<bool>(), &cppOut_local);
    return pyOut;
}
static int Sbk_BaseChart_set_priceRangeAnimationRunning(PyObject *self, PyObject *pyIn, void * /* closure */)
{
    if (!Shiboken::Object::isValid(self))
        return 0;
    auto *cppSelf = static_cast<BaseChartWrapper *>(reinterpret_cast< ::BaseChart *>(Shiboken::Conversions::cppPointer(Shiboken::Module::get(SbkchartTypeStructs[SBK_BaseChart_IDX]), reinterpret_cast<SbkObject *>(self))));
    SBK_UNUSED(cppSelf)
    if (pyIn == nullptr) {
        Shiboken::Errors::setInvalidTypeDeletion("priceRangeAnimationRunning");
        return -1;
    }
    Shiboken::Conversions::PythonToCppConversion pythonToCpp;
    if (!(pythonToCpp = Shiboken::Conversions::pythonToCppConversion(Shiboken::Conversions::PrimitiveTypeConverter<bool>(), (pyIn)))) {
        Shiboken::Errors::setSetterTypeError("priceRangeAnimationRunning", "bool");
        return -1;
    }

    auto cppOut_local = cppSelf->priceRangeAnimationRunning;
    pythonToCpp(pyIn, &cppOut_local);
    cppSelf->priceRangeAnimationRunning = cppOut_local;

    return 0;
}

static PyObject *Sbk_BaseChart_get_currentPriceMin(PyObject *self, void * /* closure */)
{
    if (!Shiboken::Object::isValid(self))
        return {};
    auto *cppSelf = static_cast<BaseChartWrapper *>(reinterpret_cast< ::BaseChart *>(Shiboken::Conversions::cppPointer(Shiboken::Module::get(SbkchartTypeStructs[SBK_BaseChart_IDX]), reinterpret_cast<SbkObject *>(self))));
    SBK_UNUSED(cppSelf)
    PyObject *pyOut = {};
    pyOut = Shiboken::Conversions::copyToPython(Shiboken::Conversions::PrimitiveTypeConverter<double>(), &cppSelf->currentPriceMin);
    return pyOut;
}
static int Sbk_BaseChart_set_currentPriceMin(PyObject *self, PyObject *pyIn, void * /* closure */)
{
    if (!Shiboken::Object::isValid(self))
        return 0;
    auto *cppSelf = static_cast<BaseChartWrapper *>(reinterpret_cast< ::BaseChart *>(Shiboken::Conversions::cppPointer(Shiboken::Module::get(SbkchartTypeStructs[SBK_BaseChart_IDX]), reinterpret_cast<SbkObject *>(self))));
    SBK_UNUSED(cppSelf)
    if (pyIn == nullptr) {
        Shiboken::Errors::setInvalidTypeDeletion("currentPriceMin");
        return -1;
    }
    Shiboken::Conversions::PythonToCppConversion pythonToCpp;
    if (!(pythonToCpp = Shiboken::Conversions::pythonToCppConversion(Shiboken::Conversions::PrimitiveTypeConverter<double>(), (pyIn)))) {
        Shiboken::Errors::setSetterTypeError("currentPriceMin", "double");
        return -1;
    }

    auto &cppOut_ptr = cppSelf->currentPriceMin;
    pythonToCpp(pyIn, &cppOut_ptr);

    return 0;
}

static PyObject *Sbk_BaseChart_get_currentPriceMax(PyObject *self, void * /* closure */)
{
    if (!Shiboken::Object::isValid(self))
        return {};
    auto *cppSelf = static_cast<BaseChartWrapper *>(reinterpret_cast< ::BaseChart *>(Shiboken::Conversions::cppPointer(Shiboken::Module::get(SbkchartTypeStructs[SBK_BaseChart_IDX]), reinterpret_cast<SbkObject *>(self))));
    SBK_UNUSED(cppSelf)
    PyObject *pyOut = {};
    pyOut = Shiboken::Conversions::copyToPython(Shiboken::Conversions::PrimitiveTypeConverter<double>(), &cppSelf->currentPriceMax);
    return pyOut;
}
static int Sbk_BaseChart_set_currentPriceMax(PyObject *self, PyObject *pyIn, void * /* closure */)
{
    if (!Shiboken::Object::isValid(self))
        return 0;
    auto *cppSelf = static_cast<BaseChartWrapper *>(reinterpret_cast< ::BaseChart *>(Shiboken::Conversions::cppPointer(Shiboken::Module::get(SbkchartTypeStructs[SBK_BaseChart_IDX]), reinterpret_cast<SbkObject *>(self))));
    SBK_UNUSED(cppSelf)
    if (pyIn == nullptr) {
        Shiboken::Errors::setInvalidTypeDeletion("currentPriceMax");
        return -1;
    }
    Shiboken::Conversions::PythonToCppConversion pythonToCpp;
    if (!(pythonToCpp = Shiboken::Conversions::pythonToCppConversion(Shiboken::Conversions::PrimitiveTypeConverter<double>(), (pyIn)))) {
        Shiboken::Errors::setSetterTypeError("currentPriceMax", "double");
        return -1;
    }

    auto &cppOut_ptr = cppSelf->currentPriceMax;
    pythonToCpp(pyIn, &cppOut_ptr);

    return 0;
}

static PyObject *Sbk_BaseChart_get_targetPriceMin(PyObject *self, void * /* closure */)
{
    if (!Shiboken::Object::isValid(self))
        return {};
    auto *cppSelf = static_cast<BaseChartWrapper *>(reinterpret_cast< ::BaseChart *>(Shiboken::Conversions::cppPointer(Shiboken::Module::get(SbkchartTypeStructs[SBK_BaseChart_IDX]), reinterpret_cast<SbkObject *>(self))));
    SBK_UNUSED(cppSelf)
    PyObject *pyOut = {};
    pyOut = Shiboken::Conversions::copyToPython(Shiboken::Conversions::PrimitiveTypeConverter<double>(), &cppSelf->targetPriceMin);
    return pyOut;
}
static int Sbk_BaseChart_set_targetPriceMin(PyObject *self, PyObject *pyIn, void * /* closure */)
{
    if (!Shiboken::Object::isValid(self))
        return 0;
    auto *cppSelf = static_cast<BaseChartWrapper *>(reinterpret_cast< ::BaseChart *>(Shiboken::Conversions::cppPointer(Shiboken::Module::get(SbkchartTypeStructs[SBK_BaseChart_IDX]), reinterpret_cast<SbkObject *>(self))));
    SBK_UNUSED(cppSelf)
    if (pyIn == nullptr) {
        Shiboken::Errors::setInvalidTypeDeletion("targetPriceMin");
        return -1;
    }
    Shiboken::Conversions::PythonToCppConversion pythonToCpp;
    if (!(pythonToCpp = Shiboken::Conversions::pythonToCppConversion(Shiboken::Conversions::PrimitiveTypeConverter<double>(), (pyIn)))) {
        Shiboken::Errors::setSetterTypeError("targetPriceMin", "double");
        return -1;
    }

    auto &cppOut_ptr = cppSelf->targetPriceMin;
    pythonToCpp(pyIn, &cppOut_ptr);

    return 0;
}

static PyObject *Sbk_BaseChart_get_targetPriceMax(PyObject *self, void * /* closure */)
{
    if (!Shiboken::Object::isValid(self))
        return {};
    auto *cppSelf = static_cast<BaseChartWrapper *>(reinterpret_cast< ::BaseChart *>(Shiboken::Conversions::cppPointer(Shiboken::Module::get(SbkchartTypeStructs[SBK_BaseChart_IDX]), reinterpret_cast<SbkObject *>(self))));
    SBK_UNUSED(cppSelf)
    PyObject *pyOut = {};
    pyOut = Shiboken::Conversions::copyToPython(Shiboken::Conversions::PrimitiveTypeConverter<double>(), &cppSelf->targetPriceMax);
    return pyOut;
}
static int Sbk_BaseChart_set_targetPriceMax(PyObject *self, PyObject *pyIn, void * /* closure */)
{
    if (!Shiboken::Object::isValid(self))
        return 0;
    auto *cppSelf = static_cast<BaseChartWrapper *>(reinterpret_cast< ::BaseChart *>(Shiboken::Conversions::cppPointer(Shiboken::Module::get(SbkchartTypeStructs[SBK_BaseChart_IDX]), reinterpret_cast<SbkObject *>(self))));
    SBK_UNUSED(cppSelf)
    if (pyIn == nullptr) {
        Shiboken::Errors::setInvalidTypeDeletion("targetPriceMax");
        return -1;
    }
    Shiboken::Conversions::PythonToCppConversion pythonToCpp;
    if (!(pythonToCpp = Shiboken::Conversions::pythonToCppConversion(Shiboken::Conversions::PrimitiveTypeConverter<double>(), (pyIn)))) {
        Shiboken::Errors::setSetterTypeError("targetPriceMax", "double");
        return -1;
    }

    auto &cppOut_ptr = cppSelf->targetPriceMax;
    pythonToCpp(pyIn, &cppOut_ptr);

    return 0;
}

static PyObject *Sbk_BaseChart_get_animationSpeed(PyObject *self, void * /* closure */)
{
    if (!Shiboken::Object::isValid(self))
        return {};
    auto *cppSelf = static_cast<BaseChartWrapper *>(reinterpret_cast< ::BaseChart *>(Shiboken::Conversions::cppPointer(Shiboken::Module::get(SbkchartTypeStructs[SBK_BaseChart_IDX]), reinterpret_cast<SbkObject *>(self))));
    SBK_UNUSED(cppSelf)
    PyObject *pyOut = {};
    pyOut = Shiboken::Conversions::copyToPython(Shiboken::Conversions::PrimitiveTypeConverter<float>(), &cppSelf->animationSpeed);
    return pyOut;
}
static int Sbk_BaseChart_set_animationSpeed(PyObject *self, PyObject *pyIn, void * /* closure */)
{
    if (!Shiboken::Object::isValid(self))
        return 0;
    auto *cppSelf = static_cast<BaseChartWrapper *>(reinterpret_cast< ::BaseChart *>(Shiboken::Conversions::cppPointer(Shiboken::Module::get(SbkchartTypeStructs[SBK_BaseChart_IDX]), reinterpret_cast<SbkObject *>(self))));
    SBK_UNUSED(cppSelf)
    if (pyIn == nullptr) {
        Shiboken::Errors::setInvalidTypeDeletion("animationSpeed");
        return -1;
    }
    Shiboken::Conversions::PythonToCppConversion pythonToCpp;
    if (!(pythonToCpp = Shiboken::Conversions::pythonToCppConversion(Shiboken::Conversions::PrimitiveTypeConverter<float>(), (pyIn)))) {
        Shiboken::Errors::setSetterTypeError("animationSpeed", "float");
        return -1;
    }

    auto &cppOut_ptr = cppSelf->animationSpeed;
    pythonToCpp(pyIn, &cppOut_ptr);

    return 0;
}

static PyObject *Sbk_BaseChart_get_lastPriceInterval(PyObject *self, void * /* closure */)
{
    if (!Shiboken::Object::isValid(self))
        return {};
    auto *cppSelf = static_cast<BaseChartWrapper *>(reinterpret_cast< ::BaseChart *>(Shiboken::Conversions::cppPointer(Shiboken::Module::get(SbkchartTypeStructs[SBK_BaseChart_IDX]), reinterpret_cast<SbkObject *>(self))));
    SBK_UNUSED(cppSelf)
    PyObject *pyOut = {};
    pyOut = Shiboken::Conversions::copyToPython(Shiboken::Conversions::PrimitiveTypeConverter<double>(), &cppSelf->lastPriceInterval);
    return pyOut;
}
static int Sbk_BaseChart_set_lastPriceInterval(PyObject *self, PyObject *pyIn, void * /* closure */)
{
    if (!Shiboken::Object::isValid(self))
        return 0;
    auto *cppSelf = static_cast<BaseChartWrapper *>(reinterpret_cast< ::BaseChart *>(Shiboken::Conversions::cppPointer(Shiboken::Module::get(SbkchartTypeStructs[SBK_BaseChart_IDX]), reinterpret_cast<SbkObject *>(self))));
    SBK_UNUSED(cppSelf)
    if (pyIn == nullptr) {
        Shiboken::Errors::setInvalidTypeDeletion("lastPriceInterval");
        return -1;
    }
    Shiboken::Conversions::PythonToCppConversion pythonToCpp;
    if (!(pythonToCpp = Shiboken::Conversions::pythonToCppConversion(Shiboken::Conversions::PrimitiveTypeConverter<double>(), (pyIn)))) {
        Shiboken::Errors::setSetterTypeError("lastPriceInterval", "double");
        return -1;
    }

    auto &cppOut_ptr = cppSelf->lastPriceInterval;
    pythonToCpp(pyIn, &cppOut_ptr);

    return 0;
}

static PyObject *Sbk_BaseChart_get_minHorizonalGrids(PyObject *self, void * /* closure */)
{
    if (!Shiboken::Object::isValid(self))
        return {};
    auto *cppSelf = static_cast<BaseChartWrapper *>(reinterpret_cast< ::BaseChart *>(Shiboken::Conversions::cppPointer(Shiboken::Module::get(SbkchartTypeStructs[SBK_BaseChart_IDX]), reinterpret_cast<SbkObject *>(self))));
    SBK_UNUSED(cppSelf)
    int cppOut_local = cppSelf->minHorizonalGrids;
    PyObject *pyOut = {};
    pyOut = Shiboken::Conversions::copyToPython(Shiboken::Conversions::PrimitiveTypeConverter<int>(), &cppOut_local);
    return pyOut;
}
static int Sbk_BaseChart_set_minHorizonalGrids(PyObject *self, PyObject *pyIn, void * /* closure */)
{
    if (!Shiboken::Object::isValid(self))
        return 0;
    auto *cppSelf = static_cast<BaseChartWrapper *>(reinterpret_cast< ::BaseChart *>(Shiboken::Conversions::cppPointer(Shiboken::Module::get(SbkchartTypeStructs[SBK_BaseChart_IDX]), reinterpret_cast<SbkObject *>(self))));
    SBK_UNUSED(cppSelf)
    if (pyIn == nullptr) {
        Shiboken::Errors::setInvalidTypeDeletion("minHorizonalGrids");
        return -1;
    }
    Shiboken::Conversions::PythonToCppConversion pythonToCpp;
    if (!(pythonToCpp = Shiboken::Conversions::pythonToCppConversion(Shiboken::Conversions::PrimitiveTypeConverter<int>(), (pyIn)))) {
        Shiboken::Errors::setSetterTypeError("minHorizonalGrids", "int");
        return -1;
    }

    auto cppOut_local = cppSelf->minHorizonalGrids;
    pythonToCpp(pyIn, &cppOut_local);
    cppSelf->minHorizonalGrids = cppOut_local;

    return 0;
}

static PyObject *Sbk_BaseChart_get_maxHorizonalGrids(PyObject *self, void * /* closure */)
{
    if (!Shiboken::Object::isValid(self))
        return {};
    auto *cppSelf = static_cast<BaseChartWrapper *>(reinterpret_cast< ::BaseChart *>(Shiboken::Conversions::cppPointer(Shiboken::Module::get(SbkchartTypeStructs[SBK_BaseChart_IDX]), reinterpret_cast<SbkObject *>(self))));
    SBK_UNUSED(cppSelf)
    int cppOut_local = cppSelf->maxHorizonalGrids;
    PyObject *pyOut = {};
    pyOut = Shiboken::Conversions::copyToPython(Shiboken::Conversions::PrimitiveTypeConverter<int>(), &cppOut_local);
    return pyOut;
}
static int Sbk_BaseChart_set_maxHorizonalGrids(PyObject *self, PyObject *pyIn, void * /* closure */)
{
    if (!Shiboken::Object::isValid(self))
        return 0;
    auto *cppSelf = static_cast<BaseChartWrapper *>(reinterpret_cast< ::BaseChart *>(Shiboken::Conversions::cppPointer(Shiboken::Module::get(SbkchartTypeStructs[SBK_BaseChart_IDX]), reinterpret_cast<SbkObject *>(self))));
    SBK_UNUSED(cppSelf)
    if (pyIn == nullptr) {
        Shiboken::Errors::setInvalidTypeDeletion("maxHorizonalGrids");
        return -1;
    }
    Shiboken::Conversions::PythonToCppConversion pythonToCpp;
    if (!(pythonToCpp = Shiboken::Conversions::pythonToCppConversion(Shiboken::Conversions::PrimitiveTypeConverter<int>(), (pyIn)))) {
        Shiboken::Errors::setSetterTypeError("maxHorizonalGrids", "int");
        return -1;
    }

    auto cppOut_local = cppSelf->maxHorizonalGrids;
    pythonToCpp(pyIn, &cppOut_local);
    cppSelf->maxHorizonalGrids = cppOut_local;

    return 0;
}

static PyObject *Sbk_BaseChart_get_gridPrices(PyObject *self, void * /* closure */)
{
    if (!Shiboken::Object::isValid(self))
        return {};
    auto *cppSelf = static_cast<BaseChartWrapper *>(reinterpret_cast< ::BaseChart *>(Shiboken::Conversions::cppPointer(Shiboken::Module::get(SbkchartTypeStructs[SBK_BaseChart_IDX]), reinterpret_cast<SbkObject *>(self))));
    SBK_UNUSED(cppSelf)
    PyObject *pyOut = {};
    pyOut = Shiboken::Conversions::copyToPython(SbkchartTypeConverters[SBK_chart_std_map_double_float_IDX], &cppSelf->gridPrices);
    return pyOut;
}
static int Sbk_BaseChart_set_gridPrices(PyObject *self, PyObject *pyIn, void * /* closure */)
{
    if (!Shiboken::Object::isValid(self))
        return 0;
    auto *cppSelf = static_cast<BaseChartWrapper *>(reinterpret_cast< ::BaseChart *>(Shiboken::Conversions::cppPointer(Shiboken::Module::get(SbkchartTypeStructs[SBK_BaseChart_IDX]), reinterpret_cast<SbkObject *>(self))));
    SBK_UNUSED(cppSelf)
    if (pyIn == nullptr) {
        Shiboken::Errors::setInvalidTypeDeletion("gridPrices");
        return -1;
    }
    Shiboken::Conversions::PythonToCppConversion pythonToCpp;
    if (!(pythonToCpp = Shiboken::Conversions::pythonToCppConversion(SbkchartTypeConverters[SBK_chart_std_map_double_float_IDX], (pyIn)))) {
        Shiboken::Errors::setSetterTypeError("gridPrices", "std::map");
        return -1;
    }

    auto &cppOut_ptr = cppSelf->gridPrices;
    pythonToCpp(pyIn, &cppOut_ptr);

    return 0;
}

static PyObject *Sbk_BaseChart_get_maxDecimalPlaces(PyObject *self, void * /* closure */)
{
    if (!Shiboken::Object::isValid(self))
        return {};
    auto *cppSelf = static_cast<BaseChartWrapper *>(reinterpret_cast< ::BaseChart *>(Shiboken::Conversions::cppPointer(Shiboken::Module::get(SbkchartTypeStructs[SBK_BaseChart_IDX]), reinterpret_cast<SbkObject *>(self))));
    SBK_UNUSED(cppSelf)
    int cppOut_local = cppSelf->maxDecimalPlaces;
    PyObject *pyOut = {};
    pyOut = Shiboken::Conversions::copyToPython(Shiboken::Conversions::PrimitiveTypeConverter<int>(), &cppOut_local);
    return pyOut;
}
static int Sbk_BaseChart_set_maxDecimalPlaces(PyObject *self, PyObject *pyIn, void * /* closure */)
{
    if (!Shiboken::Object::isValid(self))
        return 0;
    auto *cppSelf = static_cast<BaseChartWrapper *>(reinterpret_cast< ::BaseChart *>(Shiboken::Conversions::cppPointer(Shiboken::Module::get(SbkchartTypeStructs[SBK_BaseChart_IDX]), reinterpret_cast<SbkObject *>(self))));
    SBK_UNUSED(cppSelf)
    if (pyIn == nullptr) {
        Shiboken::Errors::setInvalidTypeDeletion("maxDecimalPlaces");
        return -1;
    }
    Shiboken::Conversions::PythonToCppConversion pythonToCpp;
    if (!(pythonToCpp = Shiboken::Conversions::pythonToCppConversion(Shiboken::Conversions::PrimitiveTypeConverter<int>(), (pyIn)))) {
        Shiboken::Errors::setSetterTypeError("maxDecimalPlaces", "int");
        return -1;
    }

    auto cppOut_local = cppSelf->maxDecimalPlaces;
    pythonToCpp(pyIn, &cppOut_local);
    cppSelf->maxDecimalPlaces = cppOut_local;

    return 0;
}

// Getters and Setters for BaseChart
static PyGetSetDef Sbk_BaseChart_getsetlist[] = {
    {const_cast<char *>("timeframe"), Sbk_BaseChart_get_timeframe, Sbk_BaseChart_set_timeframe, nullptr, nullptr},
    {const_cast<char *>("bottomRectHeight"), Sbk_BaseChart_get_bottomRectHeight, Sbk_BaseChart_set_bottomRectHeight, nullptr, nullptr},
    {const_cast<char *>("paddingTop"), Sbk_BaseChart_get_paddingTop, Sbk_BaseChart_set_paddingTop, nullptr, nullptr},
    {const_cast<char *>("paddingBottom"), Sbk_BaseChart_get_paddingBottom, Sbk_BaseChart_set_paddingBottom, nullptr, nullptr},
    {const_cast<char *>("candleWidth"), Sbk_BaseChart_get_candleWidth, Sbk_BaseChart_set_candleWidth, nullptr, nullptr},
    {const_cast<char *>("gap"), Sbk_BaseChart_get_gap, Sbk_BaseChart_set_gap, nullptr, nullptr},
    {const_cast<char *>("data"), Sbk_BaseChart_get_data, Sbk_BaseChart_set_data, nullptr, nullptr},
    {const_cast<char *>("alignmentOffset"), Sbk_BaseChart_get_alignmentOffset, Sbk_BaseChart_set_alignmentOffset, nullptr, nullptr},
    {const_cast<char *>("currentState"), Sbk_BaseChart_get_currentState, Sbk_BaseChart_set_currentState, nullptr, nullptr},
    {const_cast<char *>("priceRangeAnimationTimer"), Sbk_BaseChart_get_priceRangeAnimationTimer, Sbk_BaseChart_set_priceRangeAnimationTimer, nullptr, nullptr},
    {const_cast<char *>("priceRangeAnimationRunning"), Sbk_BaseChart_get_priceRangeAnimationRunning, Sbk_BaseChart_set_priceRangeAnimationRunning, nullptr, nullptr},
    {const_cast<char *>("currentPriceMin"), Sbk_BaseChart_get_currentPriceMin, Sbk_BaseChart_set_currentPriceMin, nullptr, nullptr},
    {const_cast<char *>("currentPriceMax"), Sbk_BaseChart_get_currentPriceMax, Sbk_BaseChart_set_currentPriceMax, nullptr, nullptr},
    {const_cast<char *>("targetPriceMin"), Sbk_BaseChart_get_targetPriceMin, Sbk_BaseChart_set_targetPriceMin, nullptr, nullptr},
    {const_cast<char *>("targetPriceMax"), Sbk_BaseChart_get_targetPriceMax, Sbk_BaseChart_set_targetPriceMax, nullptr, nullptr},
    {const_cast<char *>("animationSpeed"), Sbk_BaseChart_get_animationSpeed, Sbk_BaseChart_set_animationSpeed, nullptr, nullptr},
    {const_cast<char *>("lastPriceInterval"), Sbk_BaseChart_get_lastPriceInterval, Sbk_BaseChart_set_lastPriceInterval, nullptr, nullptr},
    {const_cast<char *>("minHorizonalGrids"), Sbk_BaseChart_get_minHorizonalGrids, Sbk_BaseChart_set_minHorizonalGrids, nullptr, nullptr},
    {const_cast<char *>("maxHorizonalGrids"), Sbk_BaseChart_get_maxHorizonalGrids, Sbk_BaseChart_set_maxHorizonalGrids, nullptr, nullptr},
    {const_cast<char *>("gridPrices"), Sbk_BaseChart_get_gridPrices, Sbk_BaseChart_set_gridPrices, nullptr, nullptr},
    {const_cast<char *>("maxDecimalPlaces"), Sbk_BaseChart_get_maxDecimalPlaces, Sbk_BaseChart_set_maxDecimalPlaces, nullptr, nullptr},
    {nullptr, nullptr, nullptr, nullptr, nullptr} // Sentinel
};

} // extern "C"

static int Sbk_BaseChart_traverse(PyObject *self, visitproc visit, void *arg)
{
    auto traverseProc = reinterpret_cast<traverseproc>(PepType_GetSlot(SbkObject_TypeF(), Py_tp_traverse));
    ;
    return traverseProc(self, visit, arg);
}
static int Sbk_BaseChart_clear(PyObject *self)
{
    auto clearProc = reinterpret_cast<inquiry>(PepType_GetSlot(SbkObject_TypeF(), Py_tp_clear));
    ;
    return clearProc(self);
}
static void * Sbk_BaseChartSpecialCastFunction(void *obj, PyTypeObject *desiredType)
{
    auto me = reinterpret_cast< ::BaseChart *>(obj);
    if (desiredType == Shiboken::Module::get(SbkchartTypeStructs[SBK_SZGLWidget_IDX]))
        return static_cast< ::SZGLWidget *>(me);
    else if (desiredType == Shiboken::Module::get(SbkPySide6_QtOpenGLWidgetsTypeStructs[SBK_QOpenGLWidget_IDX]))
        return static_cast< ::QOpenGLWidget *>(me);
    else if (desiredType == Shiboken::Module::get(SbkPySide6_QtWidgetsTypeStructs[SBK_QWidget_IDX]))
        return static_cast< ::QWidget *>(me);
    else if (desiredType == Shiboken::Module::get(SbkPySide6_QtCoreTypeStructs[SBK_QObject_IDX]))
        return static_cast< ::QObject *>(me);
    else if (desiredType == Shiboken::Module::get(SbkPySide6_QtGuiTypeStructs[SBK_QPaintDevice_IDX]))
        return static_cast< ::QPaintDevice *>(me);
    return me;
}


// Class Definition -----------------------------------------------
extern "C" {
static PyTypeObject *_Sbk_BaseChart_Type = nullptr;
static PyTypeObject *Sbk_BaseChart_TypeF(void)
{
    return _Sbk_BaseChart_Type;
}

static PyType_Slot Sbk_BaseChart_slots[] = {
    {Py_tp_base,        nullptr}, // inserted by introduceWrapperType
    {Py_tp_dealloc,     reinterpret_cast<void *>(&SbkDeallocWrapper)},
    {Py_tp_setattro,    reinterpret_cast<void *>(Sbk_BaseChart_setattro)},
    {Py_tp_traverse,    reinterpret_cast<void *>(Sbk_BaseChart_traverse)},
    {Py_tp_clear,       reinterpret_cast<void *>(Sbk_BaseChart_clear)},
    {Py_tp_methods,     reinterpret_cast<void *>(Sbk_BaseChart_methods)},
    {Py_tp_getset,      reinterpret_cast<void *>(Sbk_BaseChart_getsetlist)},
    {Py_tp_init,        reinterpret_cast<void *>(Sbk_BaseChart_Init)},
    {Py_tp_new,         reinterpret_cast<void *>(SbkObject_tp_new)},
    {0, nullptr}
};
static PyType_Spec Sbk_BaseChart_spec = {
    "1:chart.BaseChart",
    sizeof(SbkObject),
    0,
    Py_TPFLAGS_DEFAULT|Py_TPFLAGS_BASETYPE|Py_TPFLAGS_HAVE_GC,
    Sbk_BaseChart_slots
};

} //extern "C"

static void *Sbk_BaseChart_typeDiscovery(void *cptr, PyTypeObject *instanceType)
{
    SBK_UNUSED(cptr)
    SBK_UNUSED(instanceType)
    if (instanceType == Shiboken::SbkType< ::QWidget >())
        return dynamic_cast< ::BaseChart *>(reinterpret_cast< ::QWidget *>(cptr));
    if (instanceType == Shiboken::SbkType< ::QObject >())
        return dynamic_cast< ::BaseChart *>(reinterpret_cast< ::QObject *>(cptr));
    if (instanceType == Shiboken::SbkType< ::QPaintDevice >())
        return dynamic_cast< ::BaseChart *>(reinterpret_cast< ::QPaintDevice *>(cptr));
    return {};
}


// Type conversion functions.

// Python to C++ pointer conversion - returns the C++ object of the Python wrapper (keeps object identity).
static void BaseChart_PythonToCpp_BaseChart_PTR(PyObject *pyIn, void *cppOut)
{
    Shiboken::Conversions::pythonToCppPointer(Sbk_BaseChart_TypeF(), pyIn, cppOut);
}
static PythonToCppFunc is_BaseChart_PythonToCpp_BaseChart_PTR_Convertible(PyObject *pyIn)
{
    if (pyIn == Py_None)
        return Shiboken::Conversions::nonePythonToCppNullPtr;
    if (PyObject_TypeCheck(pyIn, Sbk_BaseChart_TypeF()))
        return BaseChart_PythonToCpp_BaseChart_PTR;
    return {};
}

// C++ to Python pointer conversion - tries to find the Python wrapper for the C++ object (keeps object identity).
static PyObject *BaseChart_PTR_CppToPython_BaseChart(const void *cppIn)
{
    return PySide::getWrapperForQObject(reinterpret_cast<::BaseChart *>(const_cast<void *>(cppIn)), Sbk_BaseChart_TypeF());

}

// The signatures string for the functions.
// Multiple signatures have their index "n:" in front.
#if PYSIDE6_COMOPT_COMPRESS == 0
static const char *BaseChart_SignatureStrings[] = {
    "1:chart.BaseChart(self,timeframe:int,data:std.vector[chart.Candle],fps:int=144,parent:PySide6.QtWidgets.QWidget=nullptr)",
    "0:chart.BaseChart(self,filePath:std.string,fps:int=144,parent:PySide6.QtWidgets.QWidget=nullptr)",
    "chart.BaseChart.addExtendedRay(self,startTimestamp:double,startPrice:double,endTimestamp:double,endPrice:double,color:std.array[float, 4]={ 1, 1, 1, 1 },thickness:unsigned int=2)",
    "chart.BaseChart.addExtendedRayU(self)",
    "chart.BaseChart.addHorizontalLine(self,price:double,color:std.array[float, 4]={ 1, 1, 1, 1 },thickness:unsigned int=3)",
    "chart.BaseChart.addHorizontalLineU(self)",
    "chart.BaseChart.addRectangle(self,startTimestamp:double,startPrice:double,endTimestamp:double,endPrice:double,color:std.array[float, 4]={ 1, 1, 1, 1 },lineWidth:unsigned int=3,fillColor:std.array[float, 4]={ 1,1,1,0.3 })",
    "chart.BaseChart.addRectangleU(self)",
    "chart.BaseChart.addTrendLine(self,startTimestamp:double,startPrice:double,endTimestamp:double,endPrice:double,color:std.array[float, 4]={ 1, 1, 1, 1 },thickness:unsigned int=2)",
    "chart.BaseChart.addTrendLineU(self)",
    "chart.BaseChart.addVerticalLine(self,timestamp:double,color:std.array[float, 4]={ 1, 1, 1, 1 },thickness:unsigned int=3)",
    "chart.BaseChart.addVerticalLineU(self)",
    "chart.BaseChart.animatePriceRange(self)",
    "chart.BaseChart.calcLocalCandleLeftFromIdx(self,Idx:int)->float",
    "chart.BaseChart.calcNearestCandleCenterToX(self)->float",
    "chart.BaseChart.calcNearestCandleToX(self)->float",
    "chart.BaseChart.calculateHorizontalGridInterval(self,dP:double,minGridLines:int,maxGridLines:int)->double",
    "chart.BaseChart.clearDrawing(self,index:int)",
    "chart.BaseChart.clearDrawings(self)",
    "chart.BaseChart.drawCursorLines(self)",
    "chart.BaseChart.drawGrids(self)",
    "chart.BaseChart.drawHorizontalGrids(self)",
    "chart.BaseChart.drawPrice(self)",
    "chart.BaseChart.drawToolTip(self)",
    "chart.BaseChart.drawVerticalGridsAligned(self)",
    "chart.BaseChart.drawVerticalGridsNonAligned(self)",
    "chart.BaseChart.getAlignmentOffset(self,timestamp:unsigned long long,timeframe:int)->int",
    "chart.BaseChart.getCandleTotWidth(self)->float",
    "chart.BaseChart.getCurrentlyVisibleRangeNoConstraints(self)->std.pair[int, int]",
    "chart.BaseChart.getDataLen(self)->unsigned int",
    "chart.BaseChart.getSelectedDrawingIndex(self)->int",
    "chart.BaseChart.getTimeFromIdxNoConstraints(self,idx:int)->unsigned long long",
    "chart.BaseChart.initializeGL(self)",
    "chart.BaseChart.isModifyingDrawing(self)->bool",
    "chart.BaseChart.mouseMoveEvent(self,event:PySide6.QtGui.QMouseEvent)",
    "chart.BaseChart.mousePressEvent(self,event:PySide6.QtGui.QMouseEvent)",
    "chart.BaseChart.mouseReleaseEvent(self,event:PySide6.QtGui.QMouseEvent)",
    "chart.BaseChart.paintGL(self)",
    "chart.BaseChart.priceToY(self,price:double,sceneHeight:int,priceMin:double,priceMax:double)->float",
    "chart.BaseChart.readJsonFromFile(filePath:std.string)->std.vector[chart.Candle]",
    "chart.BaseChart.readTimeframeFromJson(filePath:std.string)->int",
    "chart.BaseChart.resizeGL(self,w:int,h:int)",
    "chart.BaseChart.setAccMax(self,max:float)",
    "chart.BaseChart.setAccStep(self,step:float)",
    "chart.BaseChart.setCurrentState(self)",
    "chart.BaseChart.setPeriod(self,period:int)",
    "chart.BaseChart.setupPriceRangeAnimation(self)",
    "chart.BaseChart.timestampToX(self,timestamp:unsigned long long)->double",
    "chart.BaseChart.updateVisibleCandles(self)",
    "chart.BaseChart.xToTimestamp(self,x:float)->double",
    "chart.BaseChart.yToPrice(self,y:float,sceneHeight:int,priceMin:double,priceMax:double)->double",
    nullptr}; // Sentinel
#else
static constexpr size_t BaseChart_SignatureByteSize = 857;
static constexpr uint8_t BaseChart_SignatureBytes[857] = {
    0x78, 0xda, 0xcd, 0x57, 0x5b, 0x4f, 0xdb, 0x30, 0x14, 0x7e, 0xdf, 0xaf, 0xe8, 0x23, 0x48, 0x59,
    0x05, 0x03, 0xed, 0xa1, 0x12, 0x93, 0x58, 0xb9, 0x4e, 0x2d, 0x2b, 0x25, 0x63, 0x9b, 0x10, 0x0f,
    0x26, 0x3e, 0x69, 0x8f, 0xe6, 0xd8, 0x91, 0xed, 0x94, 0x96, 0x89, 0xff, 0xbe, 0x63, 0xbb, 0xe9,
    0x85, 0x26, 0x19, 0x82, 0x4d, 0x9b, 0x5a, 0x45, 0x6e, 0xfc, 0xf9, 0x5c, 0xbf, 0x73, 0x8e, 0xbb,
    0xdb, 0x49, 0xc6, 0x4c, 0xdb, 0xf6, 0x47, 0x66, 0xa0, 0xeb, 0x56, 0x5b, 0x06, 0x44, 0x1a, 0x59,
    0xcc, 0x20, 0xd5, 0x2c, 0x83, 0x0e, 0x4a, 0x1b, 0x71, 0x66, 0x59, 0xc7, 0x58, 0xde, 0x9e, 0x40,
    0x62, 0x95, 0xbe, 0x09, 0x47, 0xba, 0x4c, 0x72, 0x01, 0xb7, 0x51, 0x9a, 0x1b, 0x87, 0x3a, 0xd8,
    0xdd, 0xdf, 0x8f, 0x72, 0xa6, 0x41, 0xda, 0xce, 0x60, 0x76, 0x85, 0x1c, 0xde, 0xb7, 0x2f, 0xed,
    0x57, 0xe4, 0x23, 0xb0, 0xa6, 0x7d, 0x19, 0x16, 0x07, 0xb2, 0x10, 0x22, 0xb7, 0x7a, 0xfb, 0xcd,
    0x4e, 0xb5, 0xe2, 0x14, 0x05, 0x0c, 0x98, 0x1d, 0x7b, 0x75, 0xc6, 0x6a, 0x94, 0xa3, 0x17, 0x2a,
    0x78, 0x22, 0xbe, 0xcd, 0x38, 0x3f, 0x9e, 0x5a, 0x90, 0x1c, 0xf8, 0x90, 0xcd, 0x82, 0x36, 0x63,
    0x69, 0x27, 0x26, 0x5f, 0x69, 0x91, 0xe5, 0x1d, 0xae, 0x8a, 0x3b, 0x01, 0xe1, 0xed, 0x40, 0x63,
    0x02, 0xe5, 0x1b, 0x3a, 0xb5, 0x81, 0xa2, 0x77, 0x6b, 0x98, 0x44, 0x09, 0xa5, 0xbd, 0xd9, 0x4c,
    0x6b, 0x36, 0xbb, 0x49, 0x85, 0x62, 0x36, 0x6a, 0xed, 0xdf, 0x1e, 0xfc, 0x6c, 0xed, 0x46, 0xe5,
    0xb7, 0xf5, 0x18, 0xd9, 0x31, 0x26, 0x3f, 0x24, 0x18, 0xd3, 0x29, 0xa4, 0xc1, 0x91, 0x04, 0xde,
    0x72, 0xde, 0xbd, 0xfb, 0x9d, 0xc9, 0x5f, 0xbc, 0xcd, 0x95, 0xa8, 0x33, 0xa5, 0xf1, 0x41, 0x49,
    0xcb, 0x44, 0x0f, 0x25, 0x04, 0xdf, 0xf2, 0x3f, 0x69, 0xdc, 0xde, 0x33, 0xd4, 0x36, 0xd8, 0x37,
    0x24, 0xde, 0x30, 0x39, 0x12, 0xf0, 0x0f, 0xc3, 0x2e, 0xc8, 0x44, 0xe2, 0x08, 0x51, 0x6b, 0xdd,
    0x33, 0x47, 0x39, 0xd1, 0x6d, 0x94, 0xe2, 0x3e, 0x3b, 0xed, 0xbd, 0xd6, 0x63, 0xb3, 0x73, 0x0d,
    0x01, 0x88, 0x89, 0xb5, 0x7c, 0x99, 0x9b, 0xff, 0x9f, 0x77, 0x0b, 0x83, 0x1b, 0x9c, 0xba, 0x06,
    0x6d, 0x31, 0x59, 0xe5, 0x9c, 0x7d, 0x6a, 0xec, 0xdf, 0xe1, 0xdd, 0xaa, 0xe2, 0x5a, 0xfb, 0x24,
    0x66, 0xcc, 0x82, 0x0f, 0xd5, 0x90, 0xd2, 0x03, 0x35, 0x38, 0x12, 0x93, 0xf4, 0x14, 0x3d, 0x43,
    0x3b, 0xeb, 0x41, 0x6a, 0x4f, 0xb4, 0xca, 0xce, 0xf9, 0x34, 0xb8, 0x44, 0x0b, 0xd7, 0x7c, 0xb6,
    0xdf, 0x7e, 0xf0, 0xb6, 0x57, 0x9e, 0xbf, 0x00, 0xea, 0x4a, 0xc6, 0x06, 0x09, 0x5d, 0xea, 0x4f,
    0xa0, 0x63, 0xf5, 0x2d, 0x28, 0x7c, 0xf6, 0xb9, 0x67, 0x9d, 0x28, 0x04, 0xf9, 0xb4, 0x2c, 0xbb,
    0x53, 0x8d, 0xfc, 0xdc, 0xa9, 0x9b, 0x30, 0x11, 0xcc, 0xe5, 0x83, 0x32, 0xf4, 0x19, 0x4a, 0xb7,
    0xed, 0x62, 0xe4, 0xdb, 0x67, 0x94, 0xb1, 0xe9, 0xda, 0x0b, 0x52, 0x14, 0xa0, 0x9b, 0x9a, 0x04,
    0x19, 0x76, 0xa4, 0xd9, 0x3d, 0x75, 0xdf, 0x20, 0x16, 0xa9, 0x07, 0x85, 0x38, 0x34, 0x82, 0x4d,
    0x4d, 0x90, 0x39, 0x6d, 0x77, 0x0b, 0x6d, 0x94, 0xf6, 0xda, 0x1b, 0x50, 0xce, 0xc2, 0xa6, 0xfd,
    0x75, 0xdf, 0x9b, 0x90, 0x3e, 0xf3, 0x0d, 0xfb, 0xb1, 0x52, 0x22, 0xc6, 0xbc, 0x01, 0x51, 0xd2,
    0xcc, 0x6b, 0x3a, 0x14, 0x9e, 0x95, 0xcf, 0x85, 0x5f, 0x28, 0xd9, 0x7c, 0x82, 0x66, 0x95, 0x07,
    0x64, 0x44, 0x97, 0xcf, 0x69, 0x6a, 0xc0, 0x3e, 0x2d, 0xa1, 0x45, 0x21, 0x08, 0x25, 0x47, 0xfe,
    0xb1, 0x3e, 0x96, 0x29, 0x7f, 0xf4, 0xac, 0x12, 0x5c, 0x12, 0xca, 0xfa, 0x7e, 0xd7, 0xcc, 0x2a,
    0x07, 0x2f, 0xb4, 0x1b, 0xaa, 0x62, 0x76, 0x8d, 0x06, 0x89, 0x0f, 0xbe, 0x5c, 0x2e, 0x54, 0x57,
    0x49, 0x1a, 0xc0, 0x8c, 0x74, 0x98, 0x52, 0x84, 0x2b, 0xe4, 0x9c, 0xa1, 0xbe, 0x71, 0x7c, 0x72,
    0x05, 0x7a, 0x5b, 0x25, 0xef, 0x88, 0xae, 0x0b, 0x3d, 0x90, 0xe5, 0xa1, 0xd5, 0x82, 0xae, 0x82,
    0x5f, 0x81, 0xa0, 0x0e, 0x0a, 0x7c, 0xce, 0xa1, 0x73, 0x47, 0xb5, 0xf2, 0x6c, 0xcd, 0x11, 0xd7,
    0x14, 0xe7, 0x55, 0xba, 0x69, 0x67, 0x84, 0x8b, 0x92, 0xdd, 0x0c, 0xe1, 0x86, 0x34, 0x94, 0x68,
    0x91, 0x09, 0x7c, 0x80, 0xd3, 0x5e, 0x4d, 0xaa, 0xd0, 0xf4, 0x15, 0xc7, 0x74, 0x46, 0xc6, 0xad,
    0x16, 0x05, 0xc9, 0xbf, 0x23, 0x0e, 0x6d, 0xc0, 0x33, 0x55, 0x18, 0xe8, 0xab, 0x09, 0x1c, 0x4f,
    0x28, 0xaa, 0xc1, 0x24, 0x98, 0xac, 0xdf, 0x5a, 0x4e, 0x0b, 0x6c, 0x5f, 0xf6, 0x1d, 0xd0, 0x83,
    0xb6, 0xab, 0x85, 0x0c, 0xa8, 0x3b, 0x98, 0x57, 0x4b, 0x19, 0x52, 0x7c, 0x99, 0x79, 0x95, 0x35,
    0xb9, 0x8b, 0x6e, 0x6d, 0x7c, 0xfc, 0x4d, 0x23, 0x56, 0xdf, 0x2b, 0xee, 0x1d, 0x26, 0x01, 0x09,
    0x67, 0x80, 0xa3, 0xb1, 0xf5, 0x3d, 0xc8, 0x6f, 0xf6, 0x51, 0x96, 0xfb, 0xe1, 0x37, 0x9b, 0xce,
    0x7f, 0xd7, 0xb2, 0x54, 0x03, 0xe3, 0x9f, 0x8c, 0x92, 0x2e, 0xe9, 0x27, 0x74, 0x45, 0xdc, 0xaa,
    0xb8, 0x27, 0xce, 0xf9, 0x59, 0x75, 0x47, 0xad, 0x94, 0x17, 0x97, 0xc5, 0xe4, 0x84, 0x3a, 0xe1,
    0x35, 0x42, 0xab, 0x38, 0x48, 0x89, 0x59, 0x32, 0x26, 0xba, 0xf7, 0xbe, 0x8d, 0xab, 0xfb, 0x23,
    0x55, 0xf6, 0x61, 0x92, 0x90, 0x8f, 0x01, 0x4b, 0x5d, 0xb8, 0xe3, 0x7d, 0xac, 0x43, 0x5e, 0x59,
    0xc8, 0xcb, 0x5b, 0x02, 0xe4, 0x0d, 0xd8, 0x79, 0xd9, 0x5e, 0x59, 0x1a, 0x09, 0x35, 0x99, 0x21,
    0xd4, 0x00, 0x34, 0x2a, 0x3e, 0x4f, 0x8d, 0x5f, 0xd7, 0x9a, 0x59, 0xe4, 0xcb, 0x69, 0x79, 0xe8,
    0xc7, 0x27, 0x2a, 0x59, 0x23, 0x79, 0xd1, 0xa6, 0xca, 0xb1, 0xd5, 0xd8, 0xb8, 0xea, 0x47, 0x4d,
    0x91, 0xd3, 0x9f, 0x0b, 0x98, 0x37, 0x9e, 0x90, 0xad, 0xba, 0xa6, 0x3e, 0x8d, 0xd5, 0xe2, 0x32,
    0x14, 0x54, 0x96, 0x91, 0xac, 0x95, 0x3e, 0x8b, 0xd5, 0x72, 0x0c, 0x44, 0xb3, 0x00, 0x7f, 0x01,
    0x29, 0xe7, 0xe2, 0x7f, 0x01, 0x21, 0xcd, 0xce, 0xe6
};
#endif

PyTypeObject *init_BaseChart(PyObject *module)
{
    if (SbkchartTypeStructs[SBK_BaseChart_IDX].type != nullptr)
        return SbkchartTypeStructs[SBK_BaseChart_IDX].type;

    Shiboken::AutoDecRef Sbk_BaseChart_Type_bases(PyTuple_Pack(1,
        reinterpret_cast<PyObject *>(Shiboken::Module::get(SbkchartTypeStructs[SBK_SZGLWidget_IDX]))));

    _Sbk_BaseChart_Type = Shiboken::ObjectType::introduceWrapperType(
        module,
        "BaseChart",
        "BaseChart*",
        &Sbk_BaseChart_spec,
        &Shiboken::callCppDestructor< BaseChart >,
        Sbk_BaseChart_Type_bases.object(),
        Shiboken::ObjectType::WrapperFlags::DeleteInMainThread);
    auto *pyType = Sbk_BaseChart_TypeF(); // references _Sbk_BaseChart_Type
#if PYSIDE6_COMOPT_COMPRESS == 0
    InitSignatureStrings(pyType, BaseChart_SignatureStrings);
#else
    InitSignatureBytes(pyType, BaseChart_SignatureBytes, BaseChart_SignatureByteSize);
#endif
    SbkObjectType_SetPropertyStrings(pyType, Sbk_BaseChart_PropertyStrings);
    SbkchartTypeStructs[SBK_BaseChart_IDX].type = pyType;

    // Register Converter
    SbkConverter *converter = Shiboken::Conversions::createConverter(pyType,
        BaseChart_PythonToCpp_BaseChart_PTR,
        is_BaseChart_PythonToCpp_BaseChart_PTR_Convertible,
        BaseChart_PTR_CppToPython_BaseChart);

    Shiboken::Conversions::registerConverterName(converter, "BaseChart");
    Shiboken::Conversions::registerConverterName(converter, "BaseChart*");
    Shiboken::Conversions::registerConverterName(converter, "BaseChart&");
    Shiboken::Conversions::registerConverterName(converter, typeid(::BaseChart).name());
    Shiboken::Conversions::registerConverterName(converter, typeid(BaseChartWrapper).name());

    MultipleInheritanceInitFunction func = Shiboken::ObjectType::getMultipleInheritanceFunction(Shiboken::Module::get(SbkPySide6_QtWidgetsTypeStructs[SBK_QWidget_IDX]));
    Shiboken::ObjectType::setMultipleInheritanceFunction(Sbk_BaseChart_TypeF(), func);
    Shiboken::ObjectType::setCastFunction(Sbk_BaseChart_TypeF(), &Sbk_BaseChartSpecialCastFunction);
    Shiboken::ObjectType::setTypeDiscoveryFunctionV2(
        Sbk_BaseChart_TypeF(), &Sbk_BaseChart_typeDiscovery);

    BaseChartWrapper::pysideInitQtMetaTypes();
    Shiboken::ObjectType::setSubTypeInitHook(pyType, &PySide::initQObjectSubType);
    PySide::initDynamicMetaObject(pyType, &::BaseChart::staticMetaObject, sizeof(BaseChartWrapper));

    return pyType;
}

PyTypeObject *init_BaseChartStaticFields(PyObject *module)
{
    auto *obType = PyObject_GetAttrString(module, "BaseChart");
    auto *type = reinterpret_cast<PyTypeObject *>(obType);
    Shiboken::AutoDecRef dict(PepType_GetDict(type));
    PyDict_SetItemString(dict, "timezoneOffset",
                         Shiboken::Conversions::copyToPython(Shiboken::Conversions::PrimitiveTypeConverter<unsigned int>(), &BaseChart::timezoneOffset));
    return type;
}
