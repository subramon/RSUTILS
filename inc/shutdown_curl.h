#ifndef __SHUTDOWN_CURL_H
#define __SHUTDOWN_CURL_H
extern int 
shutdown_curl(
    void *ptr_userdata,
    void **ptr_headers,
    CURL **ptr_ch
    );
#endif // __SHUTDOWN_CURL_H
