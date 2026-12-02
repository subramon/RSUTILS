#ifndef __CAT_TO_BUF_H
#define __CAT_TO_BUF_H
#include <stdint.h>
extern int
cat_to_buf(
    char **ptr_buf,  // [bufsz]
    uint32_t *ptr_bufsz, 
    uint32_t *ptr_buflen, 
    const char * const str,
    int str_len
    );
#endif // __CAT_TO_BUF_H
