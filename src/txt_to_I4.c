#include "txt_to_I4.h"

//START_FUNC_DECL
int
txt_to_I4(
      const char * const X,
      int32_t *ptr_out
      )
//STOP_FUNC_DECL
{
  int status = 0;
  char *endptr = NULL;
  // not thread safe TODO P3 errno = 0;
  int64_t out = 0;
  if ( ( X == NULL ) || ( *X == '\0' ) ) { go_BYE(-1); }
  out = strtoll(X, &endptr, 10);
  if ( ( endptr != NULL ) && ( *endptr != '\0' ) && ( *endptr != '\n' ) ) { go_BYE(-1); }
  if ( ( out < INT_MIN ) || ( out > INT_MAX ) ) { go_BYE(-1); }
  /* not thread safe TODO P3 
   if ( ((errno == ERANGE) && ((out == INT_MAX) || (out == INT_MIN)))
      || ((errno != 0) && (out == 0))) {
    fprintf(stderr, "Could not convert [%s] to I4\n", X);
    go_BYE(-1);
  }
  */

  if (endptr == X) {
    fprintf(stderr, "No digits were found\n"); go_BYE(-1);
  }

  *ptr_out = (int32_t)out;
BYE:
  if ( status < 0 ) { 
    fprintf(stderr, "Could not convert [%s] to I4\n", X);
  }
  return status ;
}
#include "txt_to_F4.h"
#include "txt_to_F8.h"
int
main()
{
  int status = 0;
  char *s1 = "1234.56";
  int32_t i4;
  float f4;
  double f8;
  status = txt_to_I4(s1, &i4);
  if ( status == 0 ) { go_BYE(-1); status = 0; }
  status = txt_to_F4(s1, &f4); cBYE(status);
  char *s2 = "1234.56.78";
  status = txt_to_F8(s2, &f8); 
  if ( status == 0 ) { go_BYE(-1); status = 0; }
  printf("SUCCESS\n");
BYE:
  return status;
}
