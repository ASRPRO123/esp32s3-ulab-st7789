#include <stdint.h>
#include <string.h>

#include "py/obj.h"
#include "py/runtime.h"
#include "py/misc.h"

#include "ctypes_common.h"

static const mp_obj_type_t mp_type_ct_scalar;

typedef struct _mp_obj_ct_scalar_t {
    mp_obj_base_t base;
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
} mp_obj_ct_scalar_t;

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
static const ct_type_t type_c_void_p   = CT_TYPE_UINT32;

static mp_obj_t ct_read(const mp_obj_ct_scalar_t *o) {
    const ct_type_t *t = o->type;
    if (t->kind == CT_FLOAT) {
        if (t->size == 4) {
            return mp_obj_new_float_from_f(o->v.f32);
        }
        return mp_obj_new_float_from_d(o->v.f64);
    }
    if (t->kind == CT_SINT) {
        switch (t->size) {
            case 1: return MP_OBJ_NEW_SMALL_INT(o->v.i8);
            case 2: return MP_OBJ_NEW_SMALL_INT(o->v.i16);
            case 4: return mp_obj_new_int(o->v.i32);
            default: return mp_obj_new_int_from_ll(o->v.i64);
        }
    }
    switch (t->size) {
        case 1: return MP_OBJ_NEW_SMALL_INT(o->v.u8);
        case 2: return MP_OBJ_NEW_SMALL_INT(o->v.u16);
        case 4: return mp_obj_new_int_from_uint(o->v.u32);
        default: return mp_obj_new_int_from_ull(o->v.u64);
    }
}

static void ct_write(mp_obj_ct_scalar_t *o, mp_obj_t val) {
    const ct_type_t *t = o->type;
    if (t->kind == CT_FLOAT) {
        if (t->size == 4) {
            o->v.f32 = mp_obj_get_float_to_f(val);
        } else {
            o->v.f64 = mp_obj_get_float_to_d(val);
        }
        return;
    }
    if (t->size == 8) {
        long long v = mp_obj_get_ll(val);
        if (t->kind == CT_SINT) { o->v.i64 = (int64_t)v; } else { o->v.u64 = (uint64_t)v; }
        return;
    }
    mp_int_t v = mp_obj_get_int_truncated(val);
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
            break;
    }
}

static mp_obj_t ct_make(const ct_type_t *t, size_t n_args, const mp_obj_t *args) {
    mp_obj_ct_scalar_t *o = mp_obj_malloc(mp_obj_ct_scalar_t, &mp_type_ct_scalar);
    o->type = t;
    memset(&o->v, 0, sizeof(o->v));
    if (n_args >= 1) {
        ct_write(o, args[0]);
    }
    return MP_OBJ_FROM_PTR(o);
}

#define CT_FACTORY(name, tref) \
    static mp_obj_t name(size_t n_args, const mp_obj_t *args) { \
        return ct_make(&tref, n_args, args); \
    } \
    static MP_DEFINE_CONST_FUN_OBJ_VAR_BETWEEN(name##_obj, 0, 1, name)

CT_FACTORY(mk_c_byte,    type_c_byte);
CT_FACTORY(mk_c_ubyte,   type_c_ubyte);
CT_FACTORY(mk_c_char,    type_c_char);
CT_FACTORY(mk_c_int8,    type_c_int8);
CT_FACTORY(mk_c_uint8,   type_c_uint8);
CT_FACTORY(mk_c_short,   type_c_short);
CT_FACTORY(mk_c_ushort,  type_c_ushort);
CT_FACTORY(mk_c_int16,   type_c_int16);
CT_FACTORY(mk_c_uint16,  type_c_uint16);
CT_FACTORY(mk_c_int,     type_c_int);
CT_FACTORY(mk_c_uint,    type_c_uint);
CT_FACTORY(mk_c_long,    type_c_long);
CT_FACTORY(mk_c_ulong,   type_c_ulong);
CT_FACTORY(mk_c_int32,   type_c_int32);
CT_FACTORY(mk_c_uint32,  type_c_uint32);
CT_FACTORY(mk_c_int64,   type_c_int64);
CT_FACTORY(mk_c_uint64,  type_c_uint64);
CT_FACTORY(mk_c_float,   type_c_float);
CT_FACTORY(mk_c_double,  type_c_double);
CT_FACTORY(mk_c_void_p,  type_c_void_p);

static mp_obj_t ct_sizeof(mp_obj_t obj_in) {
    if (!mp_obj_is_type(obj_in, &mp_type_ct_scalar)) {
        mp_raise_TypeError(MP_ERROR_TEXT("sizeof expects a ctypes instance"));
    }
    const mp_obj_ct_scalar_t *o = MP_OBJ_TO_PTR(obj_in);
    return MP_OBJ_NEW_SMALL_INT(o->type->size);
}
static MP_DEFINE_CONST_FUN_OBJ_1(ct_sizeof_obj, ct_sizeof);

static mp_obj_t ct_addressof(mp_obj_t obj_in) {
    if (!mp_obj_is_type(obj_in, &mp_type_ct_scalar)) {
        mp_raise_TypeError(MP_ERROR_TEXT("addressof expects a ctypes instance"));
    }
    const mp_obj_ct_scalar_t *o = MP_OBJ_TO_PTR(obj_in);
    return mp_obj_new_int_from_uint((uintptr_t)o->v.raw);
}
static MP_DEFINE_CONST_FUN_OBJ_1(ct_addressof_obj, ct_addressof);

static void ct_attr(mp_obj_t self_in, qstr attr, mp_obj_t *dest) {
    mp_obj_ct_scalar_t *self = MP_OBJ_TO_PTR(self_in);
    if (attr == MP_QSTR_value) {
        if (dest[0] == MP_OBJ_NULL) {
            dest[0] = ct_read(self);
        } else {
            ct_write(self, dest[1]);
            dest[0] = MP_OBJ_NULL;
        }
        return;
    }
}

static MP_DEFINE_CONST_OBJ_TYPE(
    mp_type_ct_scalar,
    MP_QSTR_ct_scalar,
    MP_TYPE_FLAG_NONE,
    attr, ct_attr
);

static const mp_rom_map_elem_t ct_module_globals_table[] = {
    { MP_ROM_QSTR(MP_QSTR___name__), MP_ROM_QSTR(MP_QSTR_ctypes) },
    { MP_ROM_QSTR(MP_QSTR_c_byte),    MP_ROM_PTR(&mk_c_byte_obj) },
    { MP_ROM_QSTR(MP_QSTR_c_ubyte),   MP_ROM_PTR(&mk_c_ubyte_obj) },
    { MP_ROM_QSTR(MP_QSTR_c_char),    MP_ROM_PTR(&mk_c_char_obj) },
    { MP_ROM_QSTR(MP_QSTR_c_int8),    MP_ROM_PTR(&mk_c_int8_obj) },
    { MP_ROM_QSTR(MP_QSTR_c_uint8),   MP_ROM_PTR(&mk_c_uint8_obj) },
    { MP_ROM_QSTR(MP_QSTR_c_short),   MP_ROM_PTR(&mk_c_short_obj) },
    { MP_ROM_QSTR(MP_QSTR_c_ushort),  MP_ROM_PTR(&mk_c_ushort_obj) },
    { MP_ROM_QSTR(MP_QSTR_c_int16),   MP_ROM_PTR(&mk_c_int16_obj) },
    { MP_ROM_QSTR(MP_QSTR_c_uint16),  MP_ROM_PTR(&mk_c_uint16_obj) },
    { MP_ROM_QSTR(MP_QSTR_c_int),     MP_ROM_PTR(&mk_c_int_obj) },
    { MP_ROM_QSTR(MP_QSTR_c_uint),    MP_ROM_PTR(&mk_c_uint_obj) },
    { MP_ROM_QSTR(MP_QSTR_c_long),    MP_ROM_PTR(&mk_c_long_obj) },
    { MP_ROM_QSTR(MP_QSTR_c_ulong),   MP_ROM_PTR(&mk_c_ulong_obj) },
    { MP_ROM_QSTR(MP_QSTR_c_int32),   MP_ROM_PTR(&mk_c_int32_obj) },
    { MP_ROM_QSTR(MP_QSTR_c_uint32),  MP_ROM_PTR(&mk_c_uint32_obj) },
    { MP_ROM_QSTR(MP_QSTR_c_int64),   MP_ROM_PTR(&mk_c_int64_obj) },
    { MP_ROM_QSTR(MP_QSTR_c_uint64),  MP_ROM_PTR(&mk_c_uint64_obj) },
    { MP_ROM_QSTR(MP_QSTR_c_float),   MP_ROM_PTR(&mk_c_float_obj) },
    { MP_ROM_QSTR(MP_QSTR_c_double),  MP_ROM_PTR(&mk_c_double_obj) },
    { MP_ROM_QSTR(MP_QSTR_c_void_p),  MP_ROM_PTR(&mk_c_void_p_obj) },
    { MP_ROM_QSTR(MP_QSTR_sizeof),    MP_ROM_PTR(&ct_sizeof_obj) },
    { MP_ROM_QSTR(MP_QSTR_addressof), MP_ROM_PTR(&ct_addressof_obj) },
};

static MP_DEFINE_CONST_DICT(ct_module_globals, ct_module_globals_table);

const mp_obj_module_t mp_module_ctypes = {
    .base = { &mp_type_module },
    .globals = (mp_obj_dict_t *)&ct_module_globals,
};

MP_REGISTER_MODULE(MP_QSTR_ctypes, mp_module_ctypes);
