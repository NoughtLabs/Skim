#ifndef SKIM_LOG_H
#define SKIM_LOG_H

#include <stdbool.h>
#include <stdint.h>

typedef enum skimlogtype {
    LOG_DEBUG = 0, // Standard debug log
    LOG_INFO, // Info log (information thats not debugging info but good to see)
    LOG_WARN, // A warning about something non critical
    LOG_DWARN, // A debug warning (warning about something that would matter to devs, not end users)
    LOG_ERROR, // An error, or issue
    LOG_CRASH, // Used to crash the engine and provide a reason why.
}skimlogtype;

/**
 * @brief Skim logging
 * 
 * @param isengine Used for if a log is done by the engine
 * @param type The type of log being done
 * @param msg The message & formatters (printf compliant)
 * @param ... The data for formatters (optional if no formatters are used)
 */
void slog(bool isengine, skimlogtype type, const char* msg, ...);

#endif