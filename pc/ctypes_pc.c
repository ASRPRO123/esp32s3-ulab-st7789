#define PY_SSIZE_T_CLEAN
#include <Python.h>

#include <stdint.h>
#include <string.h>

#include "ctypes_common.h"

static PyTypeObject PyCtScalarType;

typedef struct {
    PyObject_HEAD
    const ct_type_t *type;
    union {
        uint8_t  u8;
        int8_t   i8;
        uint16_t u16;
        int16_t  i16;
        uint32_t u32;
        int32_t  i32;
        uint64_t u64;
        int64_t  i64;
        float    f32;
        double   f64;
        uint8_t  raw[8];
    } v;
} PyCtScalar;

static const ct_type_t type_c_byte    = CT_TYPE_INT8;
static const ct_type_t type_c_ubyte   = CT_TYPE_UINT8;
static const ct_type_t type_c_char    = CT_TYPE_INT8;
static const ct_type_t type_c_int8    = CT_TYPE_INT8;
static const ct_type_t type_c_uint8   = CT_TYPE_UINT8;
static const ct_type_t type_c_short   = CT_TYPE_INT16;
static const ct_type_t type_c_ushort  = CT_TYPE_UINT16;
static const ct_type_t type_c_int16   = CT_TYPE_INT16;
static const ct_type_t type_c_uint16  = CT_TYPE_UINT16;
static const ct_type_t type_c_int     = CT_TYPE_INT32;
static const ct_type_t type_c_uint    = CT_TYPE_UINT32;
static const ct_type_t type_c_long    = CT_TYPE_INT32;
static const ct_type_t type_c_ulong   = CT_TYPE_UINT32;
static const ct_type_t type_c_int32   = CT_TYPE_INT32;
static const ct_type_t type_c_uint32  = CT_TYPE_UINT32;
static const ct_type_t type_c_int64   = CT_TYPE_INT64;
static const ct_type_t type_c_uint64  = CT_TYPE_UINT64;
static const ct_type_t type_c_float   = CT_TYPE_FLOAT;
static const ct_type_t type_c_double  = CT_TYPE_DOUBLE;
static const ct_type_t type_c_void_p  = CT_TYPE_UINT32;

static PyObject *scalar_read(const PyCtScalar *o) {
    const ct_type_t *t = o->type;
    if (t->kind == CT_FLOAT) {
        if (t->size == 4) {
            return PyFloat_FromDouble(o->v.f32);
        }
        return PyFloat_FromDouble(o->v.f64);
    }
    if (t->kind == CT_SINT) {
        switch (t->size) {
            case 1: return PyLong_FromLong(o->v.i8);
            case 2: return PyLong_FromLong(o->v.i16);
            case 4: return PyLong_FromLong(o->v.i32);
            default: return PyLong_FromLongLong(o->v.i64);
        }
    }
    switch (t->size) {
        case 1: return PyLong_FromUnsignedLong(o->v.u8);
        case 2: return PyLong_FromUnsignedLong(o->v.u16);
        case 4: return PyLong_FromUnsignedLong(o->v.u32);
        default: return PyLong_FromUnsignedLongLong(o->v.u64);
    }
}

static int scalar_write(PyCtScalar *o, PyObject *val) {
    const ct_type_t *t = o->type;
    if (t->kind == CT_FLOAT) {
        double d = PyFloat_AsDouble(val);
        if (d == -1.0 && PyErr_Occurred()) {
            return -1;
        }
        if (t->size == 4) {
            o->v.f32 = (float)d;
        } else {
            o->v.f64 = d;
        }
        return 0;
    }
    long long v = PyLong_AsLongLong(val);
    if (v == -1 && PyErr_Occurred()) {
        return -1;
    }
    switch (t->size) {
        case 1:
            if (t->kind == CT_SINT) { o->v.i8 = (int8_t)v; } else { o->v.u8 = (uint8_t)v; }
            break;
        case 2:
            if (t->kind == CT_SINT) { o->v.i16 = (int16_t)v; } else { o->v.u16 = (uint16_t)v; }
            break;
        case 4:
            if (t->kind == CT_SINT) { o->v.i32 = (int32_t)v; } else { o->v.u32 = (uint32_t)v; }
            break;
        default:
            if (t->kind == CT_SINT) { o->v.i64 = (int64_t)v; } else { o->v.u64 = (uint64_t)v; }
            break;
    }
    return 0;
}

static PyObject *scalar_new(const ct_type_t *t, PyObject *arg) {
    PyCtScalar *o = PyObject_New(PyCtScalar, &PyCtScalarType);
    if (o == NULL) {
        return NULL;
    }
    o->type = t;
    memset(&o->v, 0, sizeof(o->v));
    if (arg != NULL && arg != Py_None) {
        if (scalar_write(o, arg) < 0) {
            Py_DECREF(o);
            return NULL;
        }
    }
    return (PyObject *)o;
}

#define DEFINE_FACTORY(name, tref) \
    static PyObject *name(PyObject *self, PyObject *args) { \
        (void)self; \
        PyObject *arg = NULL; \
        if (!PyArg_UnpackTuple(args, #name, 0, 1, &arg)) { \
            return NULL; \
        } \
        return scalar_new(&tref, arg); \
    }

DEFINE_FACTORY(mk_c_byte,    type_c_byte)
DEFINE_FACTORY(mk_c_ubyte,   type_c_ubyte)
DEFINE_FACTORY(mk_c_char,    type_c_char)
DEFINE_FACTORY(mk_c_int8,    type_c_int8)
DEFINE_FACTORY(mk_c_uint8,   type_c_uint8)
DEFINE_FACTORY(mk_c_short,   type_c_short)
DEFINE_FACTORY(mk_c_ushort,  type_c_ushort)
DEFINE_FACTORY(mk_c_int16,   type_c_int16)
DEFINE_FACTORY(mk_c_uint16,  type_c_uint16)
DEFINE_FACTORY(mk_c_int,     type_c_int)
DEFINE_FACTORY(mk_c_uint,    type_c_uint)
DEFINE_FACTORY(mk_c_long,    type_c_long)
DEFINE_FACTORY(mk_c_ulong,   type_c_ulong)
DEFINE_FACTORY(mk_c_int32,   type_c_int32)
DEFINE_FACTORY(mk_c_uint32,  type_c_uint32)
DEFINE_FACTORY(mk_c_int64,   type_c_int64)
DEFINE_FACTORY(mk_c_uint64,  type_c_uint64)
DEFINE_FACTORY(mk_c_float,    type_c_float)
DEFINE_FACTORY(mk_c_double,   type_c_double)
DEFINE_FACTORY(mk_c_void_p,  type_c_void_p)

static PyObject *ct_sizeof(PyObject *self, PyObject *obj) {
    (void)self;
    if (!PyObject_TypeCheck(obj, &PyCtScalarType)) {
        PyErr_SetString(PyExc_TypeError, "sizeof expects an mpctypes instance");
        return NULL;
    }
    return PyLong_FromSize_t(((PyCtScalar *)obj)->type->size);
}

static PyObject *ct_addressof(PyObject *self, PyObject *obj) {
    (void)self;
    if (!PyObject_TypeCheck(obj, &PyCtScalarType)) {
        PyErr_SetString(PyExc_TypeError, "addressof expects an mpctypes instance");
        return NULL;
    }
    return PyLong_FromVoidPtr((void *)((PyCtScalar *)obj)->v.raw);
}

static PyObject *scalar_get_value(PyObject *self, void *closure) {
    (void)closure;
    return scalar_read((PyCtScalar *)self);
}

static int scalar_set_value(PyObject *self, PyObject *value, void *closure) {
    (void)closure;
    if (value == NULL) {
        PyErr_SetString(PyExc_TypeError, "cannot delete value");
        return -1;
    }
    return scalar_write((PyCtScalar *)self, value);
}

static PyGetSetDef scalar_getsets[] = {
    {"value", scalar_get_value, scalar_set_value, "stored value", NULL},
    {NULL},
};

static PyTypeObject PyCtScalarType = {
    PyVarObject_HEAD_INIT(NULL, 0)
    .tp_name = "mpctypes.scalar",
    .tp_basicsize = sizeof(PyCtScalar),
    .tp_flags = Py_TPFLAGS_DEFAULT | Py_TPFLAGS_BASETYPE,
    .tp_doc = "mpctypes scalar wrapper",
    .tp_getset = scalar_getsets,
};

static PyMethodDef mpctypes_methods[] = {
    {"c_byte",    mk_c_byte,    METH_VARARGS, NULL},
    {"c_ubyte",   mk_c_ubyte,   METH_VARARGS, NULL},
    {"c_char",    mk_c_char,    METH_VARARGS, NULL},
    {"c_int8",    mk_c_int8,    METH_VARARGS, NULL},
    {"c_uint8",   mk_c_uint8,   METH_VARARGS, NULL},
    {"c_short",   mk_c_short,   METH_VARARGS, NULL},
    {"c_ushort",  mk_c_ushort,  METH_VARARGS, NULL},
    {"c_int16",   mk_c_int16,   METH_VARARGS, NULL},
    {"c_uint16",  mk_c_uint16,  METH_VARARGS, NULL},
    {"c_int",     mk_c_int,     METH_VARARGS, NULL},
    {"c_uint",    mk_c_uint,    METH_VARARGS, NULL},
    {"c_long",    mk_c_long,    METH_VARARGS, NULL},
    {"c_ulong",   mk_c_ulong,   METH_VARARGS, NULL},
    {"c_int32",   mk_c_int32,   METH_VARARGS, NULL},
    {"c_uint32",  mk_c_uint32,  METH_VARARGS, NULL},
    {"c_int64",   mk_c_int64,   METH_VARARGS, NULL},
    {"c_uint64",  mk_c_uint64,  METH_VARARGS, NULL},
    {"c_float",   mk_c_float,    METH_VARARGS, NULL},
    {"c_double",  mk_c_double,   METH_VARARGS, NULL},
    {"c_void_p",  mk_c_void_p,  METH_VARARGS, NULL},
    {"sizeof",    ct_sizeof,     METH_O, NULL},
    {"addressof", ct_addressof,  METH_O, NULL},
    {NULL},
};

static struct PyModuleDef mpctypes_module = {
    PyModuleDef_HEAD_INIT,
    .m_name = "mpctypes",
    .m_doc = "PC-side mirror of the firmware ctypes scalar types.",
    .m_size = -1,
    .m_methods = mpctypes_methods,
};

PyMODINIT_FUNC PyInit_mpctypes(void) {
    PyObject *m;
    if (PyType_Ready(&PyCtScalarType) < 0) {
        return NULL;
    }
    m = PyModule_Create(&mpctypes_module);
    if (m == NULL) {
        return NULL;
    }
    Py_INCREF(&PyCtScalarType);
    if (PyModule_AddObject(m, "scalar", (PyObject *)&PyCtScalarType) < 0) {
        Py_DECREF(&PyCtScalarType);
        Py_DECREF(m);
        return NULL;
    }
    return m;
}
