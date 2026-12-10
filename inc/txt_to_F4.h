#ifndef __TXT_TO_F4_H
#define __TXT_TO_F4_H
#include <errno.h>
#include <float.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "q_macros.h"

extern int
txt_to_F4(
      const char * const X,
      float *ptr_out
      );

#endif // __TXT_TO_F4_H
