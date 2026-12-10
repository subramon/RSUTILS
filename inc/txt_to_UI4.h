#ifndef __TXT_TO_UI4_H
#define __TXT_TO_UI4_H
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <limits.h>
#include <errno.h>
#include "q_macros.h"
#include "is_valid_chars_for_num.h"
extern int
txt_to_UI4(
      const char * const X,
      uint32_t *ptr_out
      );
#endif // __TXT_TO_UI4_H
