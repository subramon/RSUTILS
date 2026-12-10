#ifndef __TXT_TO_I2_H
#define __TXT_TO_I2_H
#include <errno.h>
#include <limits.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "q_macros.h"

extern int
txt_to_I2(
      const char * const X,
      int16_t *ptr_out
      );

#endif // __TXT_TO_I2_H
