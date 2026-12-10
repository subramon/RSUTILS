#ifndef __TRANSPOSE_H
#define __TRANSPOSE_H
extern int
transpose(
    char ** cols,
    uint32_t *col_width,
    uint32_t *col_offset,
    uint32_t n_cols,
    uint32_t n_rows,
    char *out
    );
#endif // __TRANSPOSE_H
