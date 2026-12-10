#ifndef __MEM_INFO_H
#define __MEM_INFO_H
#include <stddef.h>
#include <stdint.h>

extern int 
mem_info(
    size_t *ptr_pagesize, 
    int64_t *ptr_bytes, 
    size_t *ptr_pages
    );
#endif // __MEM_INFO_H
