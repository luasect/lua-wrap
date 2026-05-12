#include <stdio.h>
#include <lua.h>
#include <lauxlib.h>
#include <lualib.h>
#include <luajit.h>

#include <lua_main.h>

#define DEBUG

static void pushArgs(lua_State *L, int argc, char **argv)
{
    lua_newtable(L);

    for (int i = 0; i < argc; i++) {
        lua_pushstring(L, argv[i]);
        lua_rawseti(L, -2, i);
    }

    lua_setglobal(L, "arg");
}

int main(int argc, char **argv)
{
    lua_State *L = luaL_newstate();
    luaL_openlibs(L);

    pushArgs(L, argc, argv);

    if (luaL_loadbuffer(L, (const char*)luaJIT_BC_main, luaJIT_BC_main_SIZE, "main") != 0)
    {
        #ifdef DEBUG
        fprintf(stderr, "Load err: %s\n", lua_tostring(L, -1));
        #endif
        return -1;
    }

    if (lua_pcall(L, 0, LUA_MULTRET, 0) != 0)
    {
        return -1;
    }

    lua_close(L);
    return 0;
}