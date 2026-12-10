#ifndef __ADDR_AS_HEX_STRING_H
#define __ADDR_AS_HEX_STRING_H



extern 
uint8_t
unhex(
    char x
   );
extern char
hex(
    uint8_t x
   );
extern char *
addr_as_hex_string(
    void *x
    );
extern uint64_t
hex_string_as_addr(
    const char * const str
    );
#endif // __ADDR_AS_HEX_STRING_H
