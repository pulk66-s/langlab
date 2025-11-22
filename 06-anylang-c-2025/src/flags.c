#include "flags.h"
#include <string.h>
#include <stdio.h>

flags_t get_flags(int ac, char **av)
{
    flags_t flags = {0};

    for (int i = 1; i < ac; i++) {
        if (strcmp(av[i], "--help") == 0 || strcmp(av[i], "-h") == 0) {
            flags.help = true;
        } else if (strcmp(av[i], "--verbose") == 0 || strcmp(av[i], "-v") == 0) {
            flags.verbose = true;
        }
    }
    return flags;
}

void print_help(void)
{
    printf("Usage: program [options]\n");
    printf("Options:\n");
    printf("  -h, --help      Show this help message\n");
    printf("  -v, --verbose   Enable verbose output\n");
}
