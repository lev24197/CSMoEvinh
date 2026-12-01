#include "extdll.h"
#include "util.h"
#include "cbase.h"
#include "player.h"

#include "gamemode/mods_const.h"
#ifndef CLIENT_DLL
#include "gamemode/mods.h"
#endif
#include "weapons_moe_buy.h"

#include "luash.hpp"
#include "luash_sv/luash_sv_extern.h"

#ifndef CLIENT_DLL
#include "luash_sv/luash_sv.h"
#else
#include "luash_cl/lua_cl.h"
#endif

#include <deque>

#ifndef CLIENT_DLL
namespace sv {
#else
namespace cl {
#endif

	int LuaSV_STRING(lua_State* L)
	{
		string_t offset = lua_tointeger(L, 1);
#ifndef CLIENT_DLL
		lua_pushstring(L, STRING(offset));
#else
		luaL_unref(L, LUA_REGISTRYINDEX, offset);
#endif
		return 1;
	}

	static std::map<std::string, string_t> LuaStringTable;

	int LuaSV_MAKE_STRING(lua_State* L)
	{
		const char* szValue = lua_tostring(L, 1); // #1 = string

		if (auto iter = LuaStringTable.find(szValue); iter != LuaStringTable.end())
		{
			string_t offset = iter->second;
			lua_pushinteger(L, offset);
			return 1;
		}

		LuaStringTable.emplace(szValue, 0);

		if (auto iter = LuaStringTable.find(szValue); iter != LuaStringTable.end())
		{
#ifndef CLIENT_DLL
			string_t offset = ALLOC_STRING(szValue);
#else
			lua_pushvalue(L, 1);
			string_t offset = luaL_ref(L, LUA_REGISTRYINDEX);
#endif
			iter->second = offset;
			lua_pushinteger(L, offset);
			return 1;
		}
		assert(false);
		return 0;
	}

	int LuaSV_GetDamageTrack(lua_State* L)
	{
#ifndef CLIENT_DLL
		auto dt = g_pModRunning->DamageTrack();
#else
		auto dt = DT_NONE;
#endif
		lua_pushinteger(L, (int)dt);
		return 1;
	}

	int LuaSV_UTIL_WeaponTimeBase(lua_State* L)
	{
		auto d = UTIL_WeaponTimeBase();
		luash::Push(L, d);
		return 1;
	}

	int LuaSV_InitEntityFactory(lua_State* L)
	{
		return 0;
	}

    int LuaSV_MOE_SETUP_BUY_INFO(lua_State *L)
    {
        // Snapshot the built-in C++ weapon buy list once so repeated Lua reloads
        // always retain every compiled C++ CSN:Z / CSO / CS1.6 weapon.
        static const std::vector<MoEWeaponBuyInfo_s> s_BuiltinBuyInfo = g_MoEWeaponBuyInfo;
        static std::deque<std::string> s_LuaStringStorage;

        std::vector<MoEWeaponBuyInfo_s> luaList;
        luash::Get(L, 1, luaList);

        std::vector<MoEWeaponBuyInfo_s> merged = s_BuiltinBuyInfo;
        s_LuaStringStorage.clear();

        auto hasClass = [&merged](const char *cls) -> bool {
            if (!cls || !cls[0])
                return true;
            for (const auto &item : merged)
            {
                if (item.pszClassName && !Q_stricmp(item.pszClassName, cls))
                    return true;
            }
            return false;
        };

        for (const auto &luaItem : luaList)
        {
            if (!luaItem.pszClassName || !luaItem.pszClassName[0])
                continue;
            if (hasClass(luaItem.pszClassName))
                continue;

            MoEWeaponBuyInfo_s copy = luaItem;
            s_LuaStringStorage.emplace_back(luaItem.pszClassName);
            copy.pszClassName = s_LuaStringStorage.back().c_str();
            if (luaItem.pszDisplayName && luaItem.pszDisplayName[0])
            {
                s_LuaStringStorage.emplace_back(luaItem.pszDisplayName);
                copy.pszDisplayName = s_LuaStringStorage.back().c_str();
            }
            else
            {
                copy.pszDisplayName = copy.pszClassName;
            }
            merged.push_back(copy);
        }

        g_MoEWeaponBuyInfo = std::move(merged);
        return 0;
    }
}