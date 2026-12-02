// Not config for compilation
// This is config for the game to get.
// Mostly about if debugging is enabled and other such things.
// Up to the game on how to use these flags however.

#ifndef SKIM_CONFIG_H
#define SKIM_CONFIG_H

#include <stdbool.h>

typedef struct gameconfig {
    bool isdebug;
}gameconfig;

#endif