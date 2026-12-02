#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdint.h>
#include <sys/time.h>
#include <time.h>
#include "q_macros.h"
#include "rdtsc.h"
#include "rand_file_name.h"

//START_FUNC_DECL
int
rand_file_name(
    char *buf,
    size_t bufsz
    )
//STOP_FUNC_DECL
{
  int status = 0;
  char hex[16] = { '0', '1', '2', '3', '4', '5', '6', '7', '8', '9', 
               'A', 'B', 'C', 'D', 'E', 'F' };
  static uint32_t seed = 0;
  static struct drand48_data buffer;
  if (  bufsz < 47U ) { go_BYE(-1); }
  (void)memset(buf, '\0', bufsz);
  if ( seed == 0U ) { 
    seed = (uint32_t)rdtsc();
    srand48_r(seed, &buffer);
  }
  char ct[32];
  (void)memset(ct, '\0', 32);
  for ( int i = 0; i < 4; i++ ) { 
    long int t;
    lrand48_r(&buffer, &t);
    (void)memcpy(ct+(i*4), &t, 4);
  }
  int bufidx = 0;
  buf[bufidx++] = '_';
  for ( int i = 0; i < 16; i++ ) {  // 16 bytes
    uint8_t c = (uint8_t)ct[i];
    uint8_t c1 = c & 15U;
    uint8_t c2 = c >> 4;
    buf[bufidx++] = hex[c1];
    buf[bufidx++] = hex[c2];
  }
  buf[bufidx++] = '.';
  buf[bufidx++] = 'b';
  buf[bufidx++] = 'i';
  buf[bufidx++] = 'n';
BYE:
  return status;
}
// gcc -g rand_file_name.c -I../inc/ -I../gen_inc/
#undef STAND_ALONE
#ifdef STAND_ALONE
int
main()
{
  char X[32];
  for ( int i = 0; i < 100; i++ ) { 
    memset(X, '\0', 64);
    rand_file_name(X, 64);
    fprintf(stderr, "X = %s \n", X);
  }
}
#endif

