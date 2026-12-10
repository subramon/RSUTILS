#ifndef __MK_TEMP_FILE_NAME_H
#define __MK_TEMP_FILE_NAME_H
extern int
mk_temp_file_name(
    const char * prefix,
    const char * const suffix,
    char **ptr_name
    );
#endif // __MK_TEMP_FILE_NAME_H
