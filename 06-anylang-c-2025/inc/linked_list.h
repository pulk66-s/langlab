#ifndef __LINKED_LIST_H__
    #define __LINKED_LIST_H__

    #include <stdlib.h>

    #define DECL_LL(T, name) typedef struct linked_list##name##_s {    \
        T data;                                                                 \
        struct linked_list##name##_s *next;                                     \
    } linked_list##name##_t

    #define LINKED_LIST(name) linked_list##name##_t

typedef void (*free_data_func_t)(void *);
typedef void (*foreach_data_func_t)(void *);

DECL_LL(void *, void);
DECL_LL(char *, string);

LINKED_LIST(void) *create_ll();
void append_ll(LINKED_LIST(void) **list, void *data);
void free_ll(LINKED_LIST(void) *list, free_data_func_t free_data);
void foreach_ll(LINKED_LIST(void) *list, foreach_data_func_t foreach_data);
void merge_ll(LINKED_LIST(void) **dest, LINKED_LIST(void) *src);
size_t ll_size(LINKED_LIST(void) *list);

#endif
