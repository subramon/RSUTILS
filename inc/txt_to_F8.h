#ifndef __TXT_TO_F8_H
#define __TXT_TO_F8_H
#include <float.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "q_macros.h"

extern int
txt_to_F8(
      const char * const X,
      double *ptr_out
      );

#endif // __TXT_TO_F8_H
