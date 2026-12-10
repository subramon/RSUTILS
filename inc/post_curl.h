#ifndef __POST_CURL_H
#define __POST_CURL_H
#include <curl/curl.h>
extern int
post_curl(
    CURL *ch,
    const char *url,
    const char *const post_data,
    long *ptr_http_code
    );
#endif // __POST_CURL_H
