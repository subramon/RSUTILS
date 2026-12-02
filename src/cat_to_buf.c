#include "q_incs.h"
#include "multiple.h"
#include "cat_to_buf.h"

#define MIN_TO_ADD 64
// concatenates str to buf 
// If buf is not big enough, it will re-allocate space
int
cat_to_buf(
    char **ptr_buf,  // [bufsz]
    uint32_t *ptr_bufsz, 
    uint32_t *ptr_buflen, 
    const char * const str,
    int str_len
    )
{
  int status = 0;

  char *buf  = *ptr_buf;
  uint32_t bufsz  = *ptr_bufsz; 
  uint32_t buflen = *ptr_buflen; 

  if ( str == NULL ) { go_BYE(-1); } 
  if ( str_len == 0  ) {
    size_t slen = strlen(str);
    if ( slen > (size_t)INT_MAX ) { go_BYE(-1); }
    str_len = (int)slen;
  }
  if ( str_len == 0  ) {  return status; } // nothing to do 
  if ( str_len < 0 ) { go_BYE(-1); }
  uint32_t l_str_len = (uint32_t)str_len;

  if ( *str == '\0' ) { go_BYE(-1); }
  if ( buf == NULL ) { 
    if ( bufsz != 0U ) { go_BYE(-1); } 
    if ( buflen != 0U ) { go_BYE(-1); } 
    buf = malloc(MIN_TO_ADD);
    return_if_malloc_failed(buf);
    (void)memset(buf, 0, MIN_TO_ADD);
    bufsz = MIN_TO_ADD;
  }
  else {
    if ( bufsz == 0U ) { go_BYE(-1); }
  }
  if ( (l_str_len + buflen)  > (bufsz-1U) ) { // +1 for nullc
    uint32_t n1 = l_str_len + buflen +1U;
    uint32_t n2 = l_str_len + bufsz;
    bufsz = mcr_max(n1, n2); 
    bufsz = (uint32_t)multiple_n(bufsz, 8);
    char *newbuf = malloc(bufsz);
    return_if_malloc_failed(newbuf);
    (void)memset(newbuf, 0, bufsz); 
    if ( buf != NULL ) { 
      (void)memcpy(newbuf, buf, buflen); 
      if ( newbuf[bufsz-1U] != '\0' ) { go_BYE(-1); }
      if ( newbuf[buflen] != '\0' ) { go_BYE(-1); }
    }
    free_if_non_null(buf); 
    buf = newbuf;
  }
#ifdef DEBUG
  if ( buflen != strlen(buf) ) { 
    uint32_t len = strlen(buf); 
    WHEREAMI;
  }
#endif
  (void)memcpy(buf + buflen, str, l_str_len);
  buflen += l_str_len;
#ifdef DEBUG
  if ( buflen != strlen(buf) ) { 
    uint32_t len = strlen(buf); 
    WHEREAMI;
  }
#endif
  if ( buf[buflen] != '\0' ) { go_BYE(-1); } 
  if ( buf[bufsz-1U] != '\0' ) { go_BYE(-1); }
  //---------------------------------------
  *ptr_buf    = buf;
  *ptr_bufsz  = bufsz;
  *ptr_buflen = buflen;
BYE:
  return status;
}
