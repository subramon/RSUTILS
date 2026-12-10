#ifndef __LS_H
#define __LS_H
extern int
ls(
    const char * const dir_name,
    bool is_file,
    bool is_dir,
    const char * const reg_expr,
    char ***ptr_X,
    uint32_t *ptr_nX
  );
#endif // __LS_H
