#include "lua.h"

#include <lua.h>
#include <lualib.h>
#include <lauxlib.h>

#include <strata/log.h>

lua_State *lua_create(void) {
    lua_State *const L = luaL_newstate();
    luaL_openlibs(L);
    return L;
}

bool lua_destroy(lua_State *L) {
    lua_close(L);
    return true;
}
