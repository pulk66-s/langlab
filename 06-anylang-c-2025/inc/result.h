#ifndef __INC_RESULT_H__
    #define __INC_RESULT_H__

    #define DECL_RESULT(_ok, _err, name)    \
        typedef struct result_##name##_s {  \
            int ok;                         \
            union {                         \
                _ok ok_value;               \
                _err err_value;             \
            } value;                        \
        } result_##name##_t

    #define RESULT(name) result_##name##_t

    #define OK(_name, _value)         \
        (result_##_name##_t){ .ok = 1, .value.ok_value = _value }

    #define ERR(_name, _value)         \
        (result_##_name##_t){ .ok = 0, .value.err_value = _value }

    #define IS_OK(_result) ((_result).ok)
    #define IS_ERR(_result) (!(_result).ok)
    #define UNWRAP(_result) ((_result).value.ok_value)
    #define UNWRAP_ERR(_result) ((_result).value.err_value)

#endif
