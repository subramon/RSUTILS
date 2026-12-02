#include <stdint.h>
#include "q_macros.h"
#include "get_bit_u64.h"
//START_FUNC_DECL
int 
get_bit_u64(
    const uint64_t * const X,
    uint64_t i
)
//STOP_FUNC_DECL
{
  uint64_t widx = i >> 6; 
  uint64_t bidx = i & 0x3FU; 
  uint64_t val = ( X[widx] >> bidx )  & 0x1U; 
  return (int)val;
}
