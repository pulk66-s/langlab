#ifndef __FLAGS_H__
    #define __FLAGS_H__

    #include <stdbool.h>

typedef struct flags_s {
    bool help;
    bool verbose;
    char **input_files;
} flags_t;

flags_t get_flags(int ac, char **av);
void free_flags(flags_t flags);
void print_help(void);
int has_input_files(flags_t flags);

#endif
