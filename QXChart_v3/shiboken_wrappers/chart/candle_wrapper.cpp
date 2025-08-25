
// default includes
#include <shiboken.h>

#define PYSIDE6_COMOPT_FULLNAME 1
#define PYSIDE6_COMOPT_COMPRESS 1
// TODO: #define PYSIDE6_COMOPT_FOLDING 1

#ifndef QT_NO_VERSION_TAGGING
#  define QT_NO_VERSION_TAGGING
#endif
#include <QtCore/QDebug>
#include <pysideqenum.h>
#include <pysideqmetatype.h>
#include <pysideutils.h>
#include <feature_select.h>
QT_WARNING_DISABLE_DEPRECATED


// module include
#include "chart_python.h"

// main header
#include "candle_wrapper.h"

#include <cctype>
#include <cstring>
#include <iterator>
#include <type_traits>
#include <typeinfo>


// Target ---------------------------------------------------------

extern "C" {
static int
Sbk_Candle_Init(PyObject *self, PyObject *args, PyObject *kwds)
{
    SBK_UNUSED(kwds)
    auto *sbkSelf = reinterpret_cast<SbkObject *>(self);
    PySide::Feature::Select(self);
    if (Shiboken::Object::isUserType(self) && !Shiboken::ObjectType::canCallConstructor(self->ob_type, Shiboken::SbkType< ::Candle >()))
        return -1;

    ::Candle *cptr{};
    Shiboken::AutoDecRef errInfo{};
    Shiboken::PythonContextMarker pcm;
    int overloadId = -1;
    Shiboken::Conversions::PythonToCppConversion pythonToCpp[1];
    SBK_UNUSED(pythonToCpp)
    const Py_ssize_t numArgs = PyTuple_Size(args);
    SBK_UNUSED(numArgs)
    PyObject *pyArgs[] = {nullptr};

    // invalid argument lengths

    if (PyArg_UnpackTuple(args, "Candle", 0, 1, &(pyArgs[0])) == 0)
        return -1;


    // Overloaded function decisor
    // 0: Candle::Candle()
    // 1: Candle::Candle(Candle)
    if (numArgs == 0) {
        overloadId = 0; // Candle()
    } else if (numArgs == 1
        && (pythonToCpp[0] = Shiboken::Conversions::pythonToCppReferenceConversion(Shiboken::Module::get(SbkchartTypeStructs[SBK_Candle_IDX]), (pyArgs[0])))) {
        overloadId = 1; // Candle(Candle)
    }

    // Function signature not found.
    if (overloadId == -1)
        return Shiboken::returnWrongArguments_MinusOne(args, "__init__", errInfo, SbkchartTypeStructs[SBK_Candle_IDX]);


    // PyMI support
    Shiboken::callInheritedInit(self, args, kwds, SbkchartTypeStructs[SBK_Candle_IDX]);
    if (Shiboken::Errors::occurred() != nullptr)
        return -1;

    // Call function/method
    switch (overloadId) {
        case 0: // Candle()
        {

            // Candle()
            cptr = new ::Candle();
            break;
        }
        case 1: // Candle(const Candle &Candle)
        {
            if (!Shiboken::Object::isValid(pyArgs[0]))
                return -1;
            ::Candle cppArg0_local;
            ::Candle *cppArg0 = &cppArg0_local;
            if (pythonToCpp[0].isValue())
                pythonToCpp[0](pyArgs[0], &cppArg0_local);
            else
                pythonToCpp[0](pyArgs[0], &cppArg0);


            if (Shiboken::Errors::occurred() == nullptr) {
                // Candle(Candle)
                cptr = new ::Candle(*cppArg0);
            }
            break;
        }
    }

    if (Shiboken::Errors::occurred() != nullptr || !Shiboken::Object::setCppPointer(sbkSelf, Shiboken::SbkType< ::Candle >(), cptr)) {
        delete cptr;
        return -1;
    }
    if (cptr == nullptr)
        return Shiboken::returnWrongArguments_MinusOne(args, "__init__", errInfo, SbkchartTypeStructs[SBK_Candle_IDX]);

    Shiboken::Object::setValidCpp(sbkSelf, true);
    if (Shiboken::BindingManager::instance().hasWrapper(cptr)) {
        Shiboken::BindingManager::instance().releaseWrapper(Shiboken::BindingManager::instance().retrieveWrapper(cptr));
    }
    Shiboken::BindingManager::instance().registerWrapper(sbkSelf, cptr);


    return 1;
}

static PyObject *Sbk_Candle__copy__(PyObject *self)
{
    if (!Shiboken::Object::isValid(self))
        return {};
    auto &cppSelf = *reinterpret_cast< ::Candle *>(Shiboken::Conversions::cppPointer(Shiboken::Module::get(SbkchartTypeStructs[SBK_Candle_IDX]), reinterpret_cast<SbkObject *>(self)));
    PyObject *pyResult = Shiboken::Conversions::copyToPython(Shiboken::Module::get(SbkchartTypeStructs[SBK_Candle_IDX]), &cppSelf);
    if (Shiboken::Errors::occurred() != nullptr || pyResult == nullptr) {
        Py_XDECREF(pyResult);
        return {};
    }
    return pyResult;
}


static const char *Sbk_Candle_PropertyStrings[] = {
    nullptr // Sentinel
};

static PyMethodDef Sbk_Candle_methods[] = {
    {"__copy__", reinterpret_cast<PyCFunction>(Sbk_Candle__copy__), METH_NOARGS, nullptr},
    {nullptr, nullptr, 0, nullptr} // Sentinel
};

static PyObject *Sbk_Candle_get_tm(PyObject *self, void * /* closure */)
{
    if (!Shiboken::Object::isValid(self))
        return {};
    auto *cppSelf = reinterpret_cast< ::Candle *>(Shiboken::Conversions::cppPointer(Shiboken::Module::get(SbkchartTypeStructs[SBK_Candle_IDX]), reinterpret_cast<SbkObject *>(self)));
    SBK_UNUSED(cppSelf)
    unsigned long long cppOut_local = cppSelf->tm;
    PyObject *pyOut = {};
    pyOut = Shiboken::Conversions::copyToPython(Shiboken::Conversions::PrimitiveTypeConverter<unsigned long long>(), &cppOut_local);
    return pyOut;
}
static int Sbk_Candle_set_tm(PyObject *self, PyObject *pyIn, void * /* closure */)
{
    if (!Shiboken::Object::isValid(self))
        return 0;
    auto *cppSelf = reinterpret_cast< ::Candle *>(Shiboken::Conversions::cppPointer(Shiboken::Module::get(SbkchartTypeStructs[SBK_Candle_IDX]), reinterpret_cast<SbkObject *>(self)));
    SBK_UNUSED(cppSelf)
    if (pyIn == nullptr) {
        Shiboken::Errors::setInvalidTypeDeletion("tm");
        return -1;
    }
    Shiboken::Conversions::PythonToCppConversion pythonToCpp;
    if (!(pythonToCpp = Shiboken::Conversions::pythonToCppConversion(Shiboken::Conversions::PrimitiveTypeConverter<unsigned long long>(), (pyIn)))) {
        Shiboken::Errors::setSetterTypeError("tm", "unsigned long long");
        return -1;
    }

    auto cppOut_local = cppSelf->tm;
    pythonToCpp(pyIn, &cppOut_local);
    cppSelf->tm = cppOut_local;

    return 0;
}

static PyObject *Sbk_Candle_get_open(PyObject *self, void * /* closure */)
{
    if (!Shiboken::Object::isValid(self))
        return {};
    auto *cppSelf = reinterpret_cast< ::Candle *>(Shiboken::Conversions::cppPointer(Shiboken::Module::get(SbkchartTypeStructs[SBK_Candle_IDX]), reinterpret_cast<SbkObject *>(self)));
    SBK_UNUSED(cppSelf)
    PyObject *pyOut = {};
    pyOut = Shiboken::Conversions::copyToPython(Shiboken::Conversions::PrimitiveTypeConverter<double>(), &cppSelf->open);
    return pyOut;
}
static int Sbk_Candle_set_open(PyObject *self, PyObject *pyIn, void * /* closure */)
{
    if (!Shiboken::Object::isValid(self))
        return 0;
    auto *cppSelf = reinterpret_cast< ::Candle *>(Shiboken::Conversions::cppPointer(Shiboken::Module::get(SbkchartTypeStructs[SBK_Candle_IDX]), reinterpret_cast<SbkObject *>(self)));
    SBK_UNUSED(cppSelf)
    if (pyIn == nullptr) {
        Shiboken::Errors::setInvalidTypeDeletion("open");
        return -1;
    }
    Shiboken::Conversions::PythonToCppConversion pythonToCpp;
    if (!(pythonToCpp = Shiboken::Conversions::pythonToCppConversion(Shiboken::Conversions::PrimitiveTypeConverter<double>(), (pyIn)))) {
        Shiboken::Errors::setSetterTypeError("open", "double");
        return -1;
    }

    auto &cppOut_ptr = cppSelf->open;
    pythonToCpp(pyIn, &cppOut_ptr);

    return 0;
}

static PyObject *Sbk_Candle_get_close(PyObject *self, void * /* closure */)
{
    if (!Shiboken::Object::isValid(self))
        return {};
    auto *cppSelf = reinterpret_cast< ::Candle *>(Shiboken::Conversions::cppPointer(Shiboken::Module::get(SbkchartTypeStructs[SBK_Candle_IDX]), reinterpret_cast<SbkObject *>(self)));
    SBK_UNUSED(cppSelf)
    PyObject *pyOut = {};
    pyOut = Shiboken::Conversions::copyToPython(Shiboken::Conversions::PrimitiveTypeConverter<double>(), &cppSelf->close);
    return pyOut;
}
static int Sbk_Candle_set_close(PyObject *self, PyObject *pyIn, void * /* closure */)
{
    if (!Shiboken::Object::isValid(self))
        return 0;
    auto *cppSelf = reinterpret_cast< ::Candle *>(Shiboken::Conversions::cppPointer(Shiboken::Module::get(SbkchartTypeStructs[SBK_Candle_IDX]), reinterpret_cast<SbkObject *>(self)));
    SBK_UNUSED(cppSelf)
    if (pyIn == nullptr) {
        Shiboken::Errors::setInvalidTypeDeletion("close");
        return -1;
    }
    Shiboken::Conversions::PythonToCppConversion pythonToCpp;
    if (!(pythonToCpp = Shiboken::Conversions::pythonToCppConversion(Shiboken::Conversions::PrimitiveTypeConverter<double>(), (pyIn)))) {
        Shiboken::Errors::setSetterTypeError("close", "double");
        return -1;
    }

    auto &cppOut_ptr = cppSelf->close;
    pythonToCpp(pyIn, &cppOut_ptr);

    return 0;
}

static PyObject *Sbk_Candle_get_high(PyObject *self, void * /* closure */)
{
    if (!Shiboken::Object::isValid(self))
        return {};
    auto *cppSelf = reinterpret_cast< ::Candle *>(Shiboken::Conversions::cppPointer(Shiboken::Module::get(SbkchartTypeStructs[SBK_Candle_IDX]), reinterpret_cast<SbkObject *>(self)));
    SBK_UNUSED(cppSelf)
    PyObject *pyOut = {};
    pyOut = Shiboken::Conversions::copyToPython(Shiboken::Conversions::PrimitiveTypeConverter<double>(), &cppSelf->high);
    return pyOut;
}
static int Sbk_Candle_set_high(PyObject *self, PyObject *pyIn, void * /* closure */)
{
    if (!Shiboken::Object::isValid(self))
        return 0;
    auto *cppSelf = reinterpret_cast< ::Candle *>(Shiboken::Conversions::cppPointer(Shiboken::Module::get(SbkchartTypeStructs[SBK_Candle_IDX]), reinterpret_cast<SbkObject *>(self)));
    SBK_UNUSED(cppSelf)
    if (pyIn == nullptr) {
        Shiboken::Errors::setInvalidTypeDeletion("high");
        return -1;
    }
    Shiboken::Conversions::PythonToCppConversion pythonToCpp;
    if (!(pythonToCpp = Shiboken::Conversions::pythonToCppConversion(Shiboken::Conversions::PrimitiveTypeConverter<double>(), (pyIn)))) {
        Shiboken::Errors::setSetterTypeError("high", "double");
        return -1;
    }

    auto &cppOut_ptr = cppSelf->high;
    pythonToCpp(pyIn, &cppOut_ptr);

    return 0;
}

static PyObject *Sbk_Candle_get_low(PyObject *self, void * /* closure */)
{
    if (!Shiboken::Object::isValid(self))
        return {};
    auto *cppSelf = reinterpret_cast< ::Candle *>(Shiboken::Conversions::cppPointer(Shiboken::Module::get(SbkchartTypeStructs[SBK_Candle_IDX]), reinterpret_cast<SbkObject *>(self)));
    SBK_UNUSED(cppSelf)
    PyObject *pyOut = {};
    pyOut = Shiboken::Conversions::copyToPython(Shiboken::Conversions::PrimitiveTypeConverter<double>(), &cppSelf->low);
    return pyOut;
}
static int Sbk_Candle_set_low(PyObject *self, PyObject *pyIn, void * /* closure */)
{
    if (!Shiboken::Object::isValid(self))
        return 0;
    auto *cppSelf = reinterpret_cast< ::Candle *>(Shiboken::Conversions::cppPointer(Shiboken::Module::get(SbkchartTypeStructs[SBK_Candle_IDX]), reinterpret_cast<SbkObject *>(self)));
    SBK_UNUSED(cppSelf)
    if (pyIn == nullptr) {
        Shiboken::Errors::setInvalidTypeDeletion("low");
        return -1;
    }
    Shiboken::Conversions::PythonToCppConversion pythonToCpp;
    if (!(pythonToCpp = Shiboken::Conversions::pythonToCppConversion(Shiboken::Conversions::PrimitiveTypeConverter<double>(), (pyIn)))) {
        Shiboken::Errors::setSetterTypeError("low", "double");
        return -1;
    }

    auto &cppOut_ptr = cppSelf->low;
    pythonToCpp(pyIn, &cppOut_ptr);

    return 0;
}

// Getters and Setters for Candle
static PyGetSetDef Sbk_Candle_getsetlist[] = {
    {const_cast<char *>("tm"), Sbk_Candle_get_tm, Sbk_Candle_set_tm, nullptr, nullptr},
    {const_cast<char *>("open"), Sbk_Candle_get_open, Sbk_Candle_set_open, nullptr, nullptr},
    {const_cast<char *>("close"), Sbk_Candle_get_close, Sbk_Candle_set_close, nullptr, nullptr},
    {const_cast<char *>("high"), Sbk_Candle_get_high, Sbk_Candle_set_high, nullptr, nullptr},
    {const_cast<char *>("low"), Sbk_Candle_get_low, Sbk_Candle_set_low, nullptr, nullptr},
    {nullptr, nullptr, nullptr, nullptr, nullptr} // Sentinel
};

} // extern "C"

static int Sbk_Candle_traverse(PyObject *self, visitproc visit, void *arg)
{
    auto traverseProc = reinterpret_cast<traverseproc>(PepType_GetSlot(SbkObject_TypeF(), Py_tp_traverse));
    ;
    return traverseProc(self, visit, arg);
}
static int Sbk_Candle_clear(PyObject *self)
{
    auto clearProc = reinterpret_cast<inquiry>(PepType_GetSlot(SbkObject_TypeF(), Py_tp_clear));
    ;
    return clearProc(self);
}
// Class Definition -----------------------------------------------
extern "C" {
static PyTypeObject *_Sbk_Candle_Type = nullptr;
static PyTypeObject *Sbk_Candle_TypeF(void)
{
    return _Sbk_Candle_Type;
}

static PyType_Slot Sbk_Candle_slots[] = {
    {Py_tp_base,        nullptr}, // inserted by introduceWrapperType
    {Py_tp_dealloc,     reinterpret_cast<void *>(&SbkDeallocWrapper)},
    {Py_tp_traverse,    reinterpret_cast<void *>(Sbk_Candle_traverse)},
    {Py_tp_clear,       reinterpret_cast<void *>(Sbk_Candle_clear)},
    {Py_tp_methods,     reinterpret_cast<void *>(Sbk_Candle_methods)},
    {Py_tp_getset,      reinterpret_cast<void *>(Sbk_Candle_getsetlist)},
    {Py_tp_init,        reinterpret_cast<void *>(Sbk_Candle_Init)},
    {Py_tp_new,         reinterpret_cast<void *>(SbkObject_tp_new)},
    {0, nullptr}
};
static PyType_Spec Sbk_Candle_spec = {
    "1:chart.Candle",
    sizeof(SbkObject),
    0,
    Py_TPFLAGS_DEFAULT|Py_TPFLAGS_BASETYPE|Py_TPFLAGS_HAVE_GC,
    Sbk_Candle_slots
};

} //extern "C"

// Type conversion functions.

// Python to C++ pointer conversion - returns the C++ object of the Python wrapper (keeps object identity).
static void Candle_PythonToCpp_Candle_PTR(PyObject *pyIn, void *cppOut)
{
    Shiboken::Conversions::pythonToCppPointer(Sbk_Candle_TypeF(), pyIn, cppOut);
}
static PythonToCppFunc is_Candle_PythonToCpp_Candle_PTR_Convertible(PyObject *pyIn)
{
    if (pyIn == Py_None)
        return Shiboken::Conversions::nonePythonToCppNullPtr;
    if (PyObject_TypeCheck(pyIn, Sbk_Candle_TypeF()))
        return Candle_PythonToCpp_Candle_PTR;
    return {};
}

// C++ to Python pointer conversion - tries to find the Python wrapper for the C++ object (keeps object identity).
static PyObject *Candle_PTR_CppToPython_Candle(const void *cppIn)
{
    auto *pyOut = reinterpret_cast<PyObject *>(Shiboken::BindingManager::instance().retrieveWrapper(cppIn));
    if (pyOut) {
        Py_INCREF(pyOut);
        return pyOut;
    }
    return Shiboken::Object::newObjectWithHeuristics(Sbk_Candle_TypeF(), const_cast<void *>(cppIn), false);

}

// C++ to Python copy conversion.
static PyObject *Candle_COPY_CppToPython_Candle(const void *cppIn)
{
    auto *source = reinterpret_cast<const ::Candle *>(cppIn);
    return Shiboken::Object::newObject(Sbk_Candle_TypeF(), new ::Candle(*source), true, true);
}

// Python to C++ copy conversion.
static void Candle_PythonToCpp_Candle_COPY(PyObject *pyIn, void *cppOut)
{
    *reinterpret_cast<::Candle *>(cppOut) = *reinterpret_cast< ::Candle *>(Shiboken::Conversions::cppPointer(Shiboken::Module::get(SbkchartTypeStructs[SBK_Candle_IDX]), reinterpret_cast<SbkObject *>(pyIn)));
}
static PythonToCppFunc is_Candle_PythonToCpp_Candle_COPY_Convertible(PyObject *pyIn)
{
    if (PyObject_TypeCheck(pyIn, Sbk_Candle_TypeF()))
        return Candle_PythonToCpp_Candle_COPY;
    return {};
}

// The signatures string for the functions.
// Multiple signatures have their index "n:" in front.
#if PYSIDE6_COMOPT_COMPRESS == 0
static const char *Candle_SignatureStrings[] = {
    "1:chart.Candle(self)",
    "0:chart.Candle(self,Candle:chart.Candle)",
    "chart.Candle.__copy__(self)->typing.Self",
    nullptr}; // Sentinel
#else
static constexpr size_t Candle_SignatureByteSize = 64;
static constexpr uint8_t Candle_SignatureBytes[64] = {
    0x78, 0xda, 0x33, 0xb4, 0x4a, 0xce, 0x48, 0x2c, 0x2a, 0xd1, 0x73, 0x4e, 0xcc, 0x4b, 0xc9, 0x49,
    0xd5, 0x28, 0x4e, 0xcd, 0x49, 0xd3, 0xe4, 0x32, 0xc0, 0x14, 0xd4, 0x81, 0xb0, 0x51, 0x24, 0x34,
    0xb9, 0x90, 0x79, 0x7a, 0xf1, 0xf1, 0xc9, 0xf9, 0x05, 0x95, 0xf1, 0xf1, 0x10, 0x43, 0x74, 0xed,
    0x4a, 0x2a, 0x0b, 0x32, 0xf3, 0xd2, 0xf5, 0x82, 0x81, 0x3c, 0x2e, 0x00, 0x38, 0x9d, 0x23, 0xd1
};
#endif

PyTypeObject *init_Candle(PyObject *module)
{
    if (SbkchartTypeStructs[SBK_Candle_IDX].type != nullptr)
        return SbkchartTypeStructs[SBK_Candle_IDX].type;

    Shiboken::AutoDecRef Sbk_Candle_Type_bases(PyTuple_Pack(1,
        SbkObject_TypeF()));

    _Sbk_Candle_Type = Shiboken::ObjectType::introduceWrapperType(
        module,
        "Candle",
        "Candle",
        &Sbk_Candle_spec,
        &Shiboken::callCppDestructor< ::Candle >,
        Sbk_Candle_Type_bases.object(),
        Shiboken::ObjectType::WrapperFlags::Value);
    auto *pyType = Sbk_Candle_TypeF(); // references _Sbk_Candle_Type
#if PYSIDE6_COMOPT_COMPRESS == 0
    InitSignatureStrings(pyType, Candle_SignatureStrings);
#else
    InitSignatureBytes(pyType, Candle_SignatureBytes, Candle_SignatureByteSize);
#endif
    SbkObjectType_SetPropertyStrings(pyType, Sbk_Candle_PropertyStrings);
    SbkchartTypeStructs[SBK_Candle_IDX].type = pyType;

    // Register Converter
    SbkConverter *converter = Shiboken::Conversions::createConverter(pyType,
        Candle_PythonToCpp_Candle_PTR,
        is_Candle_PythonToCpp_Candle_PTR_Convertible,
        Candle_PTR_CppToPython_Candle,
        Candle_COPY_CppToPython_Candle);

    Shiboken::Conversions::registerConverterName(converter, "Candle");
    Shiboken::Conversions::registerConverterName(converter, "Candle*");
    Shiboken::Conversions::registerConverterName(converter, "Candle&");
    Shiboken::Conversions::registerConverterName(converter, typeid(::Candle).name());

    // Add Python to C++ copy (value, not pointer neither reference) conversion to type converter.
    Shiboken::Conversions::addPythonToCppValueConversion(converter,
        Candle_PythonToCpp_Candle_COPY,
        is_Candle_PythonToCpp_Candle_COPY_Convertible);

    qRegisterMetaType< ::Candle >("Candle");

    return pyType;
}
