//START_INCLUDES
#include <stdbool.h>
#include <stdio.h>
#include <stdint.h>
#include "q_macros.h"
//STOP_INCLUDES
#include "isfile.h"
#include "isdir.h"
#include "isfile_in_dir.h"

//START_FUNC_DECL
bool 
isfile_in_dir (
    const char * const file_name,
    const char * const dir_name
    )
//STOP_FUNC_DECL
{
  char *buf = NULL;
  if ( ( file_name == NULL ) || ( *file_name == '\0' ) ) { return false; }
  if ( (  dir_name == NULL ) || ( *dir_name == '\0' ) ) { return false; }
  if ( !isdir(dir_name) ) { return false; }
  size_t len = strlen(file_name) + strlen(dir_name) + 32U;
  buf = malloc(len);
  if ( buf == NULL ) { return false; }
  int nw = snprintf(buf, len, "%s/%s", dir_name, file_name);
  if ( ( nw < 0 ) || ( (size_t)nw >= len ) ) { free_if_non_null(buf); return false; }
  bool rslt = isfile(buf);
  free_if_non_null(buf);
  return rslt;
}
