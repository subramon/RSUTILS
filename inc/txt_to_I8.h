#ifndef __TXT_TO_I8_H
#define __TXT_TO_I8_H
#include <errno.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "q_macros.h"

extern int
txt_to_I8(
      const char * const X,
      int64_t *ptr_out
      );

#endif // __TXT_TO_I8_H
