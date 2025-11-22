#include "logger.h"
#include <stdio.h>
#include <stdarg.h>

typedef struct logger_flags_s {
    bool log_verbose;
} logger_flags_t;

logger_flags_t logger_flags = {0};

static void set_verbose_mode(bool enabled)
{
    logger_flags.log_verbose = enabled;
}

static void log_info(const char *fmt, ...)
{
    va_list args;

    printf("[INFO] ");
    va_start(args, fmt);
    vprintf(fmt, args);
    va_end(args);
    printf("\n");
}

static void log_warn(const char *fmt, ...)
{
    va_list args;

    printf("[WARN] ");
    va_start(args, fmt);
    vprintf(fmt, args);
    va_end(args);
    printf("\n");
}

static void log_error(const char *fmt, ...)
{
    va_list args;

    printf("[ERROR] ");
    va_start(args, fmt);
    vprintf(fmt, args);
    va_end(args);
    printf("\n");
}

static void log_dev(const char *fmt, ...)
{
    va_list args;

    if (!logger_flags.log_verbose)
        return;
    printf("[DEV] ");
    va_start(args, fmt);
    vprintf(fmt, args);
    va_end(args);
    printf("\n");
}

logger_t get_logger(void)
{
    logger_t logger = {
        .info = log_info,
        .warn = log_warn,
        .error = log_error,
        .dev = log_dev,
        .set_verbose_mode = set_verbose_mode
    };

    return logger;
}
