#ifndef SERVUS_LUA_H
#define SERVUS_LUA_H

#include <stdbool.h>

typedef struct lua_State lua_State;

lua_State *lua_create(void);
bool lua_destroy(lua_State *L);

#endif
