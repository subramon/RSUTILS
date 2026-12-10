#ifndef __I4_TO_TM1_H
#define __I4_TO_TM1_H
#include "qtypes.h"
extern int 
I4_to_TM1(
    int32_t secs_since_epoch,
    bool get_all,
    tm_t *out
    );
#endif // __I4_TO_TM1_H
