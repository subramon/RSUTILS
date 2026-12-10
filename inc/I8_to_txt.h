#ifndef __I8_TO_TXT_H
#define __I8_TO_TXT_H
#include <inttypes.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include "q_macros.h"

extern int
I8_to_txt(
//    const int64_t * const in,
    int64_t * in,
    const char * const fmt,
    char *X,
    size_t nX
    );
  
#endif // __I8_TO_TXT_H
