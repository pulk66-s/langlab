#ifndef __DICT_H__
    #define __DICT_H__

typedef struct dict_s {
    char *key;
    void *value;
    struct dict_s *next;
} dict_t;

dict_t *new_dict();
void delete_dict(dict_t *dict);
int dict_set(dict_t **dict, const char *key, void *value);
void *dict_get(dict_t *dict, const char *key);

#endif
