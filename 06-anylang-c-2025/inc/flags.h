#ifndef __FLAGS_H__
    #define __FLAGS_H__

    #include <stdbool.h>

typedef struct flags_s {
    bool help;
    bool verbose;
} flags_t;

flags_t get_flags(int ac, char **av);
void print_help(void);

#endif
