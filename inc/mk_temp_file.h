#ifndef __MK_TEMP_FILE_H
#define __MK_TEMP_FILE_H
extern int
mk_temp_file(
    const char * in_tmpl,
    const char * const suffix,
    char **ptr_str
    );
#endif // __MK_TEMP_FILE_H
