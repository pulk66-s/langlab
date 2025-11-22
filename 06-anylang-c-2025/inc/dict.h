#ifndef __DICT_H__
    #define __DICT_H__

typedef struct dict_s {
    char *key;
    void *value;
    struct dict_s *next;
} dict_t;

typedef void (*free_value_func_t)(void *);

dict_t *new_dict();
void delete_dict(dict_t *dict, free_value_func_t free_value);
int dict_set(dict_t **dict, const char *key, void *value);
void *dict_get(dict_t *dict, const char *key);

#endif
