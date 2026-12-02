// Return a malloc'd string holding `str` wrapped in single quotes, for
// embedding in a shell command. Each single quote in str is escaped the
// POSIX way: '\'' (close quote, an escaped quote, reopen). That way a
// quote inside str cannot break out of the quoted argument and inject
// shell commands when the command is run via system()/run_cmd_capture().
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "q_macros.h"
#include "mk_single_quoted.h"
int 
mk_single_quoted(
    const char *const str, 
    char **ptr_out
    ) 
{
  int status = 0;
  if (str == NULL) {
    go_BYE(-1);
  }
  size_t n = strlen(str);
  // Worst case: every character is a quote, which becomes 4 chars.
  char *out = malloc(4U * n + 3U);
  return_if_malloc_failed(out);
  char *optr = out;
  *optr++ = '\'';
  for (const char *cptr = str; *cptr != '\0'; cptr++) {
    if (*cptr == '\'') {
      (void)memcpy(optr, "'\\''", 4);
      optr += 4;
    }
    else {
      *optr++ = *cptr;
    }
  }
  *optr++ = '\'';
  *optr = '\0';
  *ptr_out = out;
BYE:
  return status;
}
