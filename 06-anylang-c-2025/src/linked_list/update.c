#include "linked_list.h"
#include <stddef.h>
#include <stdlib.h>

LINKED_LIST(void) *create_ll()
{
    return NULL;
}

void append_ll(LINKED_LIST(void) **list, void *data)
{
    LINKED_LIST(void) *new_node = malloc(sizeof(LINKED_LIST(void)));
    LINKED_LIST(void) *current;

    if (!new_node)
        return;
    new_node->data = data;
    new_node->next = NULL;
    if (*list == NULL) {
        *list = new_node;
        return;
    }
    current = *list;
    while (current->next != NULL) {
        current = current->next;
    }
    current->next = new_node;
}

void free_ll(LINKED_LIST(void) *list, free_data_func_t free_data)
{
    LINKED_LIST(void) *current = list;
    LINKED_LIST(void) *next;

    while (current != NULL) {
        next = current->next;
        if (free_data) {
            free_data(current->data);
        }
        free(current);
        current = next;
    }
}

void foreach_ll(LINKED_LIST(void) *list, foreach_data_func_t foreach_data)
{
    LINKED_LIST(void) *current = list;

    while (current != NULL) {
        if (foreach_data) {
            foreach_data(current->data);
        }
        current = current->next;
    }
}

void merge_ll(LINKED_LIST(void) **dest, LINKED_LIST(void) *src)
{
    if (*dest == NULL) {
        *dest = src;
        return;
    }
    LINKED_LIST(void) *current = *dest;
    while (current->next != NULL) {
        current = current->next;
    }
    current->next = src;
}

size_t ll_size(LINKED_LIST(void) *list)
{
    size_t count = 0;
    LINKED_LIST(void) *current = list;

    while (current != NULL) {
        count++;
        current = current->next;
    }
    return count;
}
