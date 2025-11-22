#include "flags.h"
#include <string.h>
#include <stdio.h>
#include <stdlib.h>

flags_t get_flags(int ac, char **av)
{
    flags_t flags = {0};
    char **input_files = NULL;
    int input_files_count = 0;

    for (int i = 1; i < ac; i++) {
        if (strcmp(av[i], "--help") == 0 || strcmp(av[i], "-h") == 0) {
            flags.help = true;
        } else if (strcmp(av[i], "--verbose") == 0 || strcmp(av[i], "-v") == 0) {
            flags.verbose = true;
        } else {
            input_files = realloc(input_files, sizeof(char *) * (input_files_count + 2));
            input_files[input_files_count] = av[i];
            input_files_count++;
        }
    }
    if (input_files) {
        input_files[input_files_count] = NULL;
    }
    flags.input_files = input_files;
    return flags;
}

void print_help(void)
{
    printf("Usage: program [options]\n");
    printf("Options:\n");
    printf("  -h, --help      Show this help message\n");
    printf("  -v, --verbose   Enable verbose output\n");
}

void free_flags(flags_t flags)
{
    if (flags.input_files) {
        free(flags.input_files);
    }
}

int has_input_files(flags_t flags)
{
    return flags.input_files != NULL && flags.input_files[0] != NULL;
}
