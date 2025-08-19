#include "lua.h"

#include <lua.h>
#include <lualib.h>
#include <lauxlib.h>

#include <strata/log.h>
#include <strata/lua.h>
#include <strata/os/notify.h>

static void init(lua_State *L) {
    lua_pushcfunction(L, lua_exec);
    lua_setglobal(L, "exec");
}

static void init_servus(lua_State *L) {
    lua_newtable(L);
    lua_pushcfunction(L, lua_notification_send);
    lua_setfield(L, -2, "notification_send");
    lua_pushcfunction(L, lua_notification_update);
    lua_setfield(L, -2, "notification_update");
    lua_setglobal(L, "servus");
}

lua_State *lua_create(void) {
    lua_State *const L = luaL_newstate();
    luaL_openlibs(L);
    init(L);
    init_servus(L);
    return L;
}

bool lua_destroy(lua_State *L) {
    lua_close(L);
    return true;
}
