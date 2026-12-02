#include <regex.h>        
#include <stdio.h>        
int 
main()
{
  regex_t regex;
  int reti;
  char msgbuf[100];

  /* Compile regular expression */
  //reti = regcomp(&regex, "^a[[:alnum:]]", 0);
  // reti = regcomp(&regex, "fo*.*", 0);
  reti = regcomp(&regex, ".*.pdf", 0);
  if (reti) {
    (void)fprintf(stderr, "Could not compile regex\n");
    return -1;
  }

  /* Execute regular expression */
  // reti = regexec(&regex, "abc", 0, NULL, 0);
  reti = regexec(&regex, "foo.pdf", 0, NULL, 0);
  (void)printf("reti = %d \n", reti);

  if (!reti) {
    (void)puts("Match");
  }
  else if (reti == REG_NOMATCH) {
    (void)puts("No match");
  }
  else {
    regerror(reti, &regex, msgbuf, sizeof(msgbuf));
    (void)fprintf(stderr, "Regex match failed: %s\n", msgbuf);
    return -1;
  }

  /* Free memory allocated to the pattern buffer by regcomp() */
  regfree(&regex);
  return 0;
}
