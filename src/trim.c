#include <ctype.h>
#include <limits.h>
#include <string.h>
#include <stdio.h>
#include <stdint.h>
#include "q_macros.h"
#include "trim.h"
// Let B represent a blank character i.e., isspace(B) == true
// Then BBabcBB => abc
// Then abcdBB => abcd
// Then abcdeBB => abcde
// assumption that inbuf and outbuf have been malloc'd with n bytes
// also, inbuf is null terminated and memset to 0 before being filled
//START_FUNC_DECL
int 
trim(
    const char * const restrict inbuf,  /* input */
    char * const restrict outbuf, 
    int n /* number of bytes allocated */
    )
//STOP_FUNC_DECL
{
  int status = 0;
  if ( inbuf == NULL ) { go_BYE(-1); }
  if ( outbuf == NULL ) { go_BYE(-1); }
  if ( n <= 1 ) { go_BYE(-1); }
  int start_idx, stop_idx;
  if ( inbuf[n-1] != '\0' ) { go_BYE(-1); }
  //---------------------------------------
  size_t slen = strlen(inbuf);
  if ( slen > (size_t)INT_MAX ) { go_BYE(-1); }
  int len = (int)slen; // simple case of empty string
  if ( len == 0 ) {
    (void)memset(outbuf, '\0', (size_t)n);
    return status;
  }
  //---------------------------------------
  if ( ( !isspace(inbuf[0]) ) && ( !isspace(inbuf[len-1]) ) ) {
    // simple case of no trimming needed
    (void)memcpy(outbuf, inbuf, (size_t)len + 1U);
    return status;
  }
  //---------------------------------------
  for ( start_idx = 0; start_idx < n; start_idx++ ) { 
    if ( !isspace(inbuf[start_idx]) ) { break; }
  }
  // TODO: P4 Following could be made more efficient 
  for ( stop_idx = n-1; stop_idx >= 0; stop_idx-- ) { 
    if ( !( ( inbuf[stop_idx] == '\0' ) || ( isspace(inbuf[stop_idx]) ) ) ) {
      break;
    }
  }
  int k = 0;
  for ( int j = start_idx; j <= stop_idx; j++, k++ ) { /* note the <= */
    outbuf[k] = inbuf[j];
  }
BYE:
  return status;
}
