#ifndef __LOGGER_H__
    #define __LOGGER_H__
    #include <stdbool.h>

typedef struct logger_s {
    void (*info)(const char *fmt, ...);
    void (*warn)(const char *fmt, ...);
    void (*error)(const char *fmt, ...);
    void (*dev)(const char *fmt, ...);
    void (*set_dev_mode)(bool enabled);
    void (*set_verbose_mode)(bool enabled);
} logger_t;

logger_t get_logger(void);

#endif
