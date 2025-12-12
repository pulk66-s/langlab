#ifndef __DICT_H__
    #define __DICT_H__

    #define DECL_DICT(T, name) typedef struct dict_##name##_s { \
        char *key;                                              \
        T value;                                                \
        struct dict_##name##_s *next;                           \
    } dict_##name##_t                                           \

    #define DICT(name) dict_##name##_t

DECL_DICT(void *, void);

typedef void (*free_value_func_t)(void *);
typedef void (*foreach_dict_func_t)(char *key, void *value);

DICT(void) *new_dict();
void delete_dict(DICT(void) *dict, free_value_func_t free_value);
int dict_set(DICT(void) **dict, const char *key, void *value);
void *dict_get(DICT(void) *dict, const char *key);

#endif
