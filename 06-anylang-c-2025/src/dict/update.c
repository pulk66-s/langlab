#include "dict.h"
#include <stdlib.h>
#include <string.h>

dict_t *new_dict()
{
    return NULL;
}

void delete_dict(dict_t *dict)
{
    dict_t *current = dict;
    dict_t *next;

    while (current != NULL) {
        next = current->next;
        free(current->key);
        free(current);
        current = next;
    }
}

int dict_set(dict_t **dict, const char *key, void *value)
{
    dict_t *new_entry = malloc(sizeof(dict_t));

    if (!new_entry)
        return 0;
    new_entry->key = strdup(key);
    new_entry->value = value;
    new_entry->next = *dict;
    *dict = new_entry;
    return 1;
}

void *dict_get(dict_t *dict, const char *key)
{
    dict_t *current = dict;

    while (current != NULL) {
        if (strcmp(current->key, key) == 0) {
            return current->value;
        }
        current = current->next;
    }
    return NULL;
}