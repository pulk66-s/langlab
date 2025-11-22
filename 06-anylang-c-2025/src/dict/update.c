#include "dict.h"
#include <stdlib.h>
#include <string.h>

dict_t *new_dict()
{
    return NULL;
}

void delete_dict(dict_t *dict, void (*free_value)(void *))
{
    dict_t *temp;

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