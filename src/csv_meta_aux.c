#include "q_incs.h"
#include "qtypes.h"
#include "free_2d_array.h"
#include "cat_to_buf.h"
#include "csv_meta_t.h"
#include "csv_meta_aux.h"

void
csv_meta_free(
    csv_meta_t  *ptr_M
    )
{
  free_2d_array(&(ptr_M->col_names),  ptr_M->nC);
  free_if_non_null(ptr_M->widths);
  free_2d_array(&(ptr_M->formats),  ptr_M->nC);
  free_if_non_null(ptr_M->qtypes);
  free_if_non_null(ptr_M->has_nulls);
  free_if_non_null(ptr_M->is_load);
}

int
csv_meta_to_json(
    csv_meta_t  *ptr_M,
    char **ptr_buf
    )
{
  int status = 0;
  *ptr_buf = NULL;
  char *buf = NULL; uint32_t bufsz = 1024; uint32_t buflen = 0;
  buf = malloc(bufsz); return_if_malloc_failed(buf);
  (void)memset(buf, 0, bufsz);
  const char *preamble = 
    "  <!DOCTYPE html> "
    "<html> "
    "<body> "
    "  <center> "
    "<style> "
    "    table, th, td { "
    "  border: 1px solid black; "
    "} "
    "</style> "
    " <body> "
    " <table> ";

  status = cat_to_buf(&buf, &bufsz,  &buflen, preamble, 0); cBYE(status);
  // table header 
  const char *hdr =
      "<thead><tr> "
      "<td> <b> Column </b> </td> "
      "<td> <b> Width </b> </td> "
      "<td> <b> Format </b> </td> "
      "<td> <b> qtype </b> </td> "
      "<td> <b> has_nulls </b> </td> "
      "<td> <b> is_load </b> </td> "
      "</tr></thead> ";
  status = cat_to_buf(&buf, &bufsz,  &buflen, hdr, 0); cBYE(status);
  for ( uint32_t i = 0; i < ptr_M->nC; i++ ) { 
    status = cat_to_buf(&buf, &bufsz,  &buflen, "<tr>", 0); cBYE(status);

    status = cat_to_buf(&buf, &bufsz,  &buflen, "<td>", 0); cBYE(status);
    status = cat_to_buf(&buf, &bufsz,  &buflen, ptr_M->col_names[i], 0); 
    status = cat_to_buf(&buf, &bufsz,  &buflen, "</td>", 0); cBYE(status);
    //-----------------------------------------------------------
    char tmp[64]; (void)memset(tmp, 0, sizeof(tmp));
    int nw = 0;
    status = cat_to_buf(&buf, &bufsz,  &buflen, "<td>", 0); cBYE(status);
    nw = snprintf(tmp, sizeof(tmp), "%u", ptr_M->widths[i]);
    if ( ( nw < 0 ) || ( (size_t)nw >= sizeof(tmp) ) ) { go_BYE(-1); }
    status = cat_to_buf(&buf, &bufsz,  &buflen, tmp, 0); cBYE(status);
    status = cat_to_buf(&buf, &bufsz,  &buflen, "</td>", 0); cBYE(status);
    //-----------------------------------------------------------
    status = cat_to_buf(&buf, &bufsz,  &buflen, "<td>", 0); cBYE(status);
    nw = snprintf(tmp, sizeof(tmp), "%s",
        ( ptr_M->formats[i] == NULL ) ? " -- " : ptr_M->formats[i]);
    if ( ( nw < 0 ) || ( (size_t)nw >= sizeof(tmp) ) ) { go_BYE(-1); }
    status = cat_to_buf(&buf, &bufsz,  &buflen, tmp, 0); cBYE(status);
    status = cat_to_buf(&buf, &bufsz,  &buflen, "</td>", 0); cBYE(status);
    //-----------------------------------------------------------
    status = cat_to_buf(&buf, &bufsz,  &buflen, "<td>", 0); cBYE(status);
    status = cat_to_buf(&buf, &bufsz,  &buflen,
        get_str_qtype(ptr_M->qtypes[i]), 0);
    status = cat_to_buf(&buf, &bufsz,  &buflen, "</td>", 0); cBYE(status);
    //-----------------------------------------------------------
    status = cat_to_buf(&buf, &bufsz,  &buflen, "<td>", 0); cBYE(status);
    nw = snprintf(tmp, sizeof(tmp), "%s", ptr_M->has_nulls[i] ? "true" : "false");
    if ( ( nw < 0 ) || ( (size_t)nw >= sizeof(tmp) ) ) { go_BYE(-1); }
    status = cat_to_buf(&buf, &bufsz,  &buflen, tmp, 0); cBYE(status);
    status = cat_to_buf(&buf, &bufsz,  &buflen, "</td>", 0); cBYE(status);
    //-----------------------------------------------------------
    status = cat_to_buf(&buf, &bufsz,  &buflen, "<td>", 0); cBYE(status);
    nw = snprintf(tmp, sizeof(tmp), "%s", ptr_M->is_load[i] ? "true" : "false");
    if ( ( nw < 0 ) || ( (size_t)nw >= sizeof(tmp) ) ) { go_BYE(-1); }
    status = cat_to_buf(&buf, &bufsz,  &buflen, tmp, 0); cBYE(status);
    status = cat_to_buf(&buf, &bufsz,  &buflen, "</td>", 0); cBYE(status);
    //-----------------------------------------------------------
    status = cat_to_buf(&buf, &bufsz,  &buflen, "</tr>", 0); cBYE(status);

  }
  const char *postamble = "</table> </body></html>";
  status = cat_to_buf(&buf, &bufsz,  &buflen, postamble, 0); cBYE(status);

  *ptr_buf = buf;
BYE:
  return status;
}

#undef TEST
#ifdef TEST
int
main()
{
  int status = 0;
  csv_meta_t M; memset(&M, 0,  sizeof(M));
  M.nC = 10;
  M.col_names = malloc(M.nC * sizeof(char *));
  M.widths = malloc(M.nC * sizeof(uint32_t));
  M.formats = malloc(M.nC * sizeof(char *));
  M.qtypes = malloc(M.nC * sizeof(qtype_t));
  M.has_nulls = malloc(M.nC * sizeof(bool));
  M.is_load = malloc(M.nC * sizeof(bool));
  char buf[64];
  for ( int i = 0; i < M.nC; i++ ) { 
    snprintf(buf, sizeof(buf), "name_%d \n", i+1);
    M.col_names[i] = strdup(buf);

    M.qtypes[i] = i+1; // dangerous but okay for testing 

    snprintf(buf, sizeof(buf), "format_%d \n", i+1);
    M.formats[i] = strdup(buf);

    M.widths[i] = get_width_c_qtype(M.qtypes[i]); 

    M.has_nulls[i] = i % 2 ; // dangerous but okay for testing 
    M.is_load[i] = (i+1) % 2 ; // dangerous but okay for testing 
  }
  status = csv_meta_as_json(&M, &opbuf); cbYE(status);
  printf("%s\n", opbuf);

  csv_meta_free(&M); 
BYE:
  free_if_non_null(opbuf); 
  return status;
}


#endif
