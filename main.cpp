#include <iostream>
#include <string>
#include <vector>
#include <lua.hpp>

// --- STRUCT DATA DUMMY ---
struct Vector2 {
    float x;
    float y;
};

struct Tile {
    int x, y;
    int fg, bg;
    bool collidable;
};

// --- FUNGSI NATIVE C++ YANG DIPANGGIL LUA ---

// 1. logToConsole(text)
static int L_logToConsole(lua_State* L) {
    if (lua_isstring(L, 1)) {
        const char* text = lua_tostring(L, 1);
        std::cout << "[GAME CONSOLE]: " << text << std::endl;
    }
    return 0; // Jumlah return value ke Lua
}

// 2. sendPacket(type, packet_string)
static int L_sendPacket(lua_State* L) {
    int type = (int)luaL_checknumber(L, 1);
    const char* packet = luaL_checkstring(L, 2);

    std::cout << "[PACKET SENT] Type: " << type << " | Data: " << packet << std::endl;
    return 0;
}

// 3. Tile.setFg(tile_table, item_id)
static int L_Tile_setFg(lua_State* L) {
    // Parameter 1: Table Tile, Parameter 2: Item ID
    luaL_checktype(L, 1, LUA_TTABLE);
    int itemId = (int)luaL_checknumber(L, 2);

    lua_pushstring(L, "x");
    lua_gettable(L, 1);
    int x = (int)lua_tonumber(L, -1);
    lua_pop(L, 1);

    lua_pushstring(L, "y");
    lua_gettable(L, 1);
    int y = (int)lua_tonumber(L, -1);
    lua_pop(L, 1);

    std::cout << "[TILE MODIFIED] Tile at (" << x << ", " << y << ") FG set to: " << itemId << std::endl;
    return 0;
}

// --- REGISTRASI API KE LUA ---
void RegisterLuaAPI(lua_State* L) {
    // Global Functions
    lua_register(L, "log", L_logToConsole);
    lua_register(L, "logToConsole", L_logToConsole);
    lua_register(L, "sendPacket", L_sendPacket);

    // Namespace 'Tile'
    lua_newtable(L);
    lua_pushcfunction(L, L_Tile_setFg);
    lua_setfield(L, -2, "setFg");
    lua_setglobal(L, "tile");
}

// --- MAIN ENGINE LAUNCHER ---
int main() {
    // 1. Inisialisasi State Lua
    lua_State* L = luaL_newstate();
    luaL_openlibs(L); // Buka library standar Lua (math, string, table, dll)

    // 2. Daftarkan API Custom Kita
    RegisterLuaAPI(L);

    std::cout << "==========================================" << std::endl;
    std::cout << "   GROWLAUNCHER CORE ENGINE RUNNING...    " << std::endl;
    std::cout << "==========================================" << std::endl << std::endl;

    // 3. Simulasi Script Lua yang dijalankan oleh User
    const char* user_lua_script = R"(
        -- Memanggil Fungsi Global
        log("Launcher Lua Engine Berhasil Berjalan!")
        sendPacket(2, "action|input\ntext|Hello World from Lua")

        -- Menggunakan Namespace Tile
        local myTile = { x = 10, y = 5, fg = 2 }
        tile.setFg(myTile, 7188)
    )";

    // 4. Eksekusi Script
    if (luaL_dostring(L, user_lua_script) != LUA_OK) {
        const char* error_msg = lua_tostring(L, -1);
        std::cout << "[LUA ERROR]: " << error_msg << std::endl;
    }

    // 5. Cleanup
    lua_close(L);
    return 0;
}
