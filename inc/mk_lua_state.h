#ifndef __MK_LUA_STATE_H
#define __MK_LUA_STATE_H
#include <lua.h>
#include <lauxlib.h>
#include <lualib.h>
#include "q_macros.h"
extern lua_State *
mk_lua_state(
    void
    );
#endif // __MK_LUA_STATE_H
