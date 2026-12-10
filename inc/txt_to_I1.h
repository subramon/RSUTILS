#ifndef __TXT_TO_I1_H
#define __TXT_TO_I1_H
#include <errno.h>
#include <limits.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "q_macros.h"

extern int
txt_to_I1(
      const char * const X,
      int8_t *ptr_out
      );

#endif // __TXT_TO_I1_H
