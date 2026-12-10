#ifndef __I1_TO_TXT_H
#define __I1_TO_TXT_H
#include <inttypes.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include "q_macros.h"

extern int
I1_to_txt(
//    const int8_t * const in,
    int8_t * in,
    const char * const fmt,
    char *X,
    size_t nX
    );
  
#endif // __I1_TO_TXT_H
