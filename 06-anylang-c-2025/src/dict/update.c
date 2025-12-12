#include "dict.h"
#include <stdlib.h>
#include <string.h>

DICT(void) *new_dict()
{
    return NULL;
}

void delete_dict(DICT(void) *dict, void (*free_value)(void *))
{
    DICT(void) *temp;

    if (!dict)
        return;
    while (dict != NULL) {
        temp = dict;
        dict = dict->next;
        free(temp->key);
        if (free_value)
            free_value(temp->value);
        free(temp);
    }
}

int dict_set(DICT(void) **dict, const char *key, void *value)
{
    DICT(void) *new_entry = malloc(sizeof(DICT(void)));

    if (!new_entry)
        return 0;
    new_entry->key = strdup(key);
    new_entry->value = value;
    new_entry->next = *dict;
    *dict = new_entry;
    return 1;
}

void *dict_get(DICT(void) *dict, const char *key)
{
    DICT(void) *current = dict;

    while (current != NULL) {
        if (strcmp(current->key, key) == 0) {
            return current->value;
        }
        current = current->next;
    }
    return NULL;
}

void foreach_dict(DICT(void) *grammar, foreach_dict_func_t func)
{
    DICT(void) *current = grammar;

    while (current != NULL) {
        func(current->key, current->value);
        current = current->next;
    }
}
