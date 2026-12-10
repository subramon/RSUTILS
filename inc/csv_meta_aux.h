#ifndef __CSV_META_AUX_H
#define __CSV_META_AUX_H
#include "csv_meta_t.h"
extern void
csv_meta_free(
    csv_meta_t  *ptr_C
    );
extern int 
csv_meta_to_json(
    csv_meta_t  *ptr_M,
    char **ptr_str
    );
#endif // __CSV_META_AUX_H
