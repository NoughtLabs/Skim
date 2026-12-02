// Handles logging.

#include <skim/log.h>
#include <stdarg.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

void slog(bool isengine, skimlogtype type, const char* msg, ...) {
    if (isengine) {
        printf("[ENGINE] ");
    }
    if (type == LOG_DEBUG || type == LOG_DWARN) {
        printf("[DEBUG] ");
    }
    switch (type) {
        case LOG_INFO:
            printf("[INFO] ");
            break;
        case LOG_WARN:
            printf("[WARN] ");
            break;
        case LOG_DWARN:
            printf("[WARN] ");
            break;
        case LOG_ERROR:
            printf("[ERROR] ");
            break;
        case LOG_CRASH: {
            printf("[CRASH] ");

            va_list valist;
            va_start(valist, msg);
            vfprintf(stdout, msg, valist);
            va_end(valist);

            printf("\n");
            fflush(stdout);
            exit(EXIT_FAILURE);
        }
    }

    va_list valist;
    va_start(valist, msg);
    vfprintf(stdout, msg, valist);
    va_end(valist);

    printf("\n");
    fflush(stdout);
}