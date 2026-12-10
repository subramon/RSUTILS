#ifndef __RUN_CMD_CAPTURE_H
#define __RUN_CMD_CAPTURE_H
extern int 
run_cmd_capture(
    const char * const cmd,
    int        *status_out,
    char      **str_out,
    char      **str_err
    );
#endif // __RUN_CMD_CAPTURE_H
