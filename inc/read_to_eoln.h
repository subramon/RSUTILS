#ifndef __READ_TO_EOLN_H
#define __READ_TO_EOLN_H
extern int
read_to_eoln(
    const char * const inbuf,
    size_t inbuf_len,
    char *outbuf,
    size_t outbuf_sz,
    size_t *ptr_outbuf_len
    );
#endif // __READ_TO_EOLN_H
