#ifndef __EXECUTE_CURL_H
#define __EXECUTE_CURL_H
extern int
execute_curl(
    CURL *ch,
    const char *url,
    long *ptr_http_code
    );
#endif // __EXECUTE_CURL_H
