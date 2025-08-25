

#ifndef SBK_CHART_PYTHON_H
#define SBK_CHART_PYTHON_H

#include <sbkpython.h>
#include <sbkmodule.h>
#include <sbkconverter.h>
// Module Includes
#include <pyside6_qtopenglwidgets_python.h>
#include <pyside6_qtcore_python.h>
#include <pyside6_qtgui_python.h>
#include <pyside6_qtwidgets_python.h>
#include <pyside6_qtopengl_python.h>

// Bound library includes
#include <BaseChart.h>
#include <SZGLWidget.h>
#include <structs.h>
// Conversion Includes - Primitive Types
#include <wtypes.h>
#include <QAnyStringView>
#include <QtCore/qbytearrayview.h>
#include <QtCore/qchar.h>
#include <QtCore/qlatin1stringview.h>
#include <QString>
#include <QStringList>
#include <QStringView>
#include <QtCore/qvariant.h>

// Conversion Includes - Container Types
#include <QHash>
#include <QList>
#include <QMap>
#include <QMultiHash>
#include <QMultiMap>
#include <QPair>
#include <QQueue>
#include <QSet>
#include <QStack>
#include <array>
#include <list>
#include <map>
#include <utility>
#include <unordered_map>
#include <vector>


// Type indices
enum [[deprecated]] : int {
    SBK_BASECHART_IDX                                        = 0,
    SBK_CANDLE_IDX                                           = 2,
    SBK_SZGLWIDGET_IDX                                       = 4,
    SBK_CHART_IDX_COUNT                                      = 6,
};

// Type indices
enum : int {
    SBK_BaseChart_IDX                                        = 0,
    SBK_Candle_IDX                                           = 1,
    SBK_SZGLWidget_IDX                                       = 2,
    SBK_chart_IDX_COUNT                                      = 3,
};

// This variable stores all Python types exported by this module.
extern Shiboken::Module::TypeInitStruct *SbkchartTypeStructs;

// This variable stores all Python types exported by this module in a backwards compatible way with identical indexing.
[[deprecated]] extern PyTypeObject **SbkchartTypes;

// This variable stores the Python module object exported by this module.
extern PyObject *SbkchartModuleObject;

// This variable stores all type converters exported by this module.
extern SbkConverter **SbkchartTypeConverters;

// Converter indices
enum [[deprecated]] : int {
    SBK_CHART_QLIST_INT_IDX                                  = 0, // QList<int>
    SBK_CHART_STD_VECTOR_CANDLE_IDX                          = 2, // std::vector<Candle>
    SBK_CHART_STD_ARRAY_FLOAT_4_IDX                          = 4, // std::array<float,4>
    SBK_CHART_STD_PAIR_INT_INT_IDX                           = 6, // std::pair<int,int>
    SBK_CHART_STD_MAP_DOUBLE_FLOAT_IDX                       = 8, // std::map<double,float>
    SBK_CHART_QLIST_QVARIANT_IDX                             = 10, // QList<QVariant>
    SBK_CHART_QLIST_QSTRING_IDX                              = 12, // QList<QString>
    SBK_CHART_QMAP_QSTRING_QVARIANT_IDX                      = 14, // QMap<QString,QVariant>
    SBK_CHART_CONVERTERS_IDX_COUNT                           = 16,
};

// Converter indices
enum : int {
    SBK_chart_QList_int_IDX                                  = 0, // QList<int>
    SBK_chart_std_vector_Candle_IDX                          = 1, // std::vector<Candle>
    SBK_chart_std_array_float_4_IDX                          = 2, // std::array<float,4>
    SBK_chart_std_pair_int_int_IDX                           = 3, // std::pair<int,int>
    SBK_chart_std_map_double_float_IDX                       = 4, // std::map<double,float>
    SBK_chart_QList_QVariant_IDX                             = 5, // QList<QVariant>
    SBK_chart_QList_QString_IDX                              = 6, // QList<QString>
    SBK_chart_QMap_QString_QVariant_IDX                      = 7, // QMap<QString,QVariant>
    SBK_chart_CONVERTERS_IDX_COUNT                           = 8,
};
// Macros for type check

QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
namespace Shiboken
{

// PyType functions, to get the PyObjectType for a type T
template<> inline PyTypeObject *SbkType< ::BaseChart >() { return Shiboken::Module::get(SbkchartTypeStructs[SBK_BaseChart_IDX]); }
template<> inline PyTypeObject *SbkType< ::Candle >() { return Shiboken::Module::get(SbkchartTypeStructs[SBK_Candle_IDX]); }
template<> inline PyTypeObject *SbkType< ::SZGLWidget >() { return Shiboken::Module::get(SbkchartTypeStructs[SBK_SZGLWidget_IDX]); }

} // namespace Shiboken

QT_WARNING_POP
#endif // SBK_CHART_PYTHON_H

