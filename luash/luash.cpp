#include "luash.hpp"
#include "util/u_vector_luash.hpp"

namespace moe {
    template void VectorBase<float, 2>::LuaPush(lua_State* L) const;
    template void VectorBase<float, 2>::LuaGet(lua_State* L, int idx);
    template void VectorBase<float, 3>::LuaPush(lua_State* L) const;
    template void VectorBase<float, 3>::LuaGet(lua_State* L, int idx);
#ifdef U_VECTOR_SIMD
    void VectorBase<float, 3, 16>::LuaPush(lua_State* L) const
    {
        return LuaPush_impl(L, *this, std::make_index_sequence<3>());
    }

    void VectorBase<float, 3, 16>::LuaGet(lua_State* L, int idx)
    {
        return LuaGet_impl(L, idx, *this, std::make_index_sequence<3>());
    }
#else
    template void VectorBase<float, 3, 16>::LuaPush(lua_State* L) const;
    template void VectorBase<float, 3, 16>::LuaGet(lua_State* L, int idx);
#endif
}

namespace luash
{
	
	std::unordered_map<std::string_view, const ITypeInterface* >& KnownTypeInterfaceMap()
	{
		static std::unordered_map<std::string_view, const ITypeInterface* > KnownTypeInterfaceMapInst;
		return KnownTypeInterfaceMapInst;
	}

	static const char* const kFallbackLuashStruct = R"lua(
StructMetaTableCache = StructMetaTableCache or {}
local function CreateStructMetaTable(struct_name)
    local struct_meta = StructMetaTableCache[struct_name]
    if not struct_meta then
        local ok, struct_index = pcall(require, "struct/" .. struct_name)
        if ok and struct_index then
            struct_meta = {
                __index = function (table, key)
                    local offset = struct_index[key]
                    return offset and rawget(table, offset) or rawget(table, key)
                end,
                __newindex = function (table, key, value)
                    local offset = struct_index[key]
                    if offset then table[offset] = value end
                end
            }
            StructMetaTableCache[struct_name] = struct_meta
        end
    end
    return struct_meta
end
function OnStructCreate(struct_table, struct_name)
    local struct_meta = CreateStructMetaTable(struct_name)
    if struct_meta then
        setmetatable(struct_table, struct_meta)
    end
    return struct_table
end
)lua";

	static const char* const kFallbackLuashClass = R"lua(
local class_metatable = {
    __index = function (self, key)
        local base = rawget(self, "base")
        return base and base[key] or nil
    end,
    __newindex = function (self, key, value)
        return rawset(self, key, value)
    end,
}
local object_metatable = {
    __index = function (self, key)
        return rawget(self.pdata, key) or (self.isa and self.isa[key]) or (self.this and self.this[key]) or nil
    end,
    __newindex = function (self, key, value)
        if self.this and self.this[key] ~= nil then
            self.this[key] = value
            return
        end
        rawset(self.pdata, key, value)
    end,
}
function is_base_of(base, derived)
    while derived ~= nil do
        if base == derived then return true end
        derived = derived.base
    end
    return false
end
function isa(object, cls)
    return is_base_of(cls, object and object.isa or nil)
end
local function table_copy(A)
    local B = {}
    for k, v in pairs(A) do B[k] = v end
    return B
end
local function build_derive_tree(Class, Raw)
    if not Class then return Raw end
    local super = build_derive_tree(Class.base, Raw)
    local ret = table_copy(super)
    ret.isa = Class
    ret.super = super
    if Class.name then ret[Class.name] = ret end
    setmetatable(ret, object_metatable)
    return ret
end
function class_new(Class, This)
    local LuaObject = build_derive_tree(Class, { this = This, pdata = {} })
    if LuaObject.constructor then LuaObject:constructor() end
    return LuaObject
end
function class_this(LuaObject)
    return LuaObject.this or LuaObject
end
function class_delete(LuaObject, This)
    if LuaObject.destructor then LuaObject:destructor() end
    while LuaObject ~= nil do
        LuaObject.this = nil
        LuaObject.pdata = nil
        LuaObject = LuaObject.super
    end
end
function class(ClassName, BaseClass)
    local Class = { name = ClassName, base = BaseClass }
    setmetatable(Class, class_metatable)
    return Class
end
)lua";

	int RequireCoreLuaFunc(lua_State* L)
	{
		lua_getglobal(L, "require"); // #1 = require
		if (lua_isfunction(L, -1))
		{
			lua_pushvalue(L, -1); // #2 = require
			lua_pushstring(L, "core/luash_struct"); // #3 = path
			if (lua_pcall(L, 1, 0, 0) != LUA_OK)
				lua_pop(L, 1);

			lua_pushvalue(L, -1); // #2 = require
			lua_pushstring(L, "core/luash_class"); // #3 = path
			if (lua_pcall(L, 1, 0, 0) != LUA_OK)
				lua_pop(L, 1);
		}
		lua_pop(L, 1);

		// Guarantee core helpers exist even if external addons/luash/core/*.lua are absent
		lua_getglobal(L, "OnStructCreate");
		if (!lua_isfunction(L, -1))
		{
			lua_pop(L, 1);
			if (luaL_dostring(L, kFallbackLuashStruct) != LUA_OK)
				lua_pop(L, 1);
		}
		else
		{
			lua_pop(L, 1);
		}

		lua_getglobal(L, "class");
		if (!lua_isfunction(L, -1))
		{
			lua_pop(L, 1);
			if (luaL_dostring(L, kFallbackLuashClass) != LUA_OK)
				lua_pop(L, 1);
		}
		else
		{
			lua_pop(L, 1);
		}

		return 0;
	}

	int OpenLibs(lua_State* L)
	{
		lua_pushcfunction(L, SetupTypeInterfaceTable);
		if (lua_pcall(L, 0, 0, 0) != LUA_OK) lua_pop(L, 1);
		lua_pushcfunction(L, SetupPtrMetaTable);
		if (lua_pcall(L, 0, 0, 0) != LUA_OK) lua_pop(L, 1);
		lua_pushcfunction(L, SetupCppNewDelete);
		if (lua_pcall(L, 0, 0, 0) != LUA_OK) lua_pop(L, 1);
		lua_pushcfunction(L, RequireCoreLuaFunc);
		if (lua_pcall(L, 0, 0, 0) != LUA_OK) lua_pop(L, 1);
		return 0;
	}

	namespace {
		int CppNew(lua_State* L)
		{
			const char* name = lua_tostring(L, 1);
			auto& ti_map = KnownTypeInterfaceMap();
			if (auto iter = ti_map.find(name); iter != ti_map.end())
			{
				auto ti = iter->second;
				lua_remove(L, 1);
				if (auto size = lua_tointeger(L, 1); size > 0)
				{
					return ti->NewVector(L);
				}
				return ti->NewScalar(L);
			}
			luaL_error(L, "unrecognized type %s", name);
			return 0;
		}

		int CppDelete(lua_State* L)
		{
			void* value = lua_touserdata(L, 1);
			if (const ITypeInterface* ti = GetTypeInterface(L, value))
			{
				if (auto size = lua_tointeger(L, 2); size > 0)
				{
					return ti->DeleteVector(L);
				}
				return ti->DeleteScalar(L);
			}
			luaL_error(L, "unrecognized ref ptr %x", value);
			return 0;
		}
	}

	namespace detail {
		void TypeInterfaceStringIndexReplace(const ITypeInterface* ti, lua_State* L, std::string_view PathPrefix, std::string_view name)
		{
			// #1 = object
			// #2 = key (TO BE REPLACED)
			// ...(optional)
			if (lua_type(L, 2) == LUA_TSTRING)
			{
				lua_getglobal(L, "require"); // #N+1 = require
				if (!lua_isfunction(L, -1))
				{
					lua_pop(L, 1);
					return;
				}
				lua_pushlstring(L, PathPrefix.data(), PathPrefix.size()); // #N+2 = "struct/"
				lua_pushlstring(L, name.data(), name.size()); // #N+3 = "typename"
				lua_concat(L, 2); // #N+2 = "struct/typename"
				if (lua_pcall(L, 1, 1, 0) != LUA_OK)
				{
					lua_pop(L, 1);
					return;
				}
				if (lua_istable(L, -1))
				{
					lua_pushvalue(L, 2); // #N+2 = N
					lua_gettable(L, -2); // #N+2 = new N
					lua_replace(L, 2); // #N+1 = index table
					lua_pop(L, 1); // #N = N => new N
				}
				else
				{
					lua_pop(L, 1);
				}
			}
		}
	}

	int SetupTypeInterfaceTable(lua_State* L)
	{
		lua_newtable(L); // #1 = {}
		lua_setglobal(L, "_LUAOBJECT"); // #0
		lua_newtable(L); // #1 = {}
		lua_setglobal(L, "_LUACLASS"); // #0
		return 0;
	}

	template<class...Args> struct TypeList {};
	using BuiltinTypes = TypeList<bool, char, char16_t, char32_t, wchar_t, short, int, long, long long, float, double, long double>;

	template<class...Args>
	static void SetupBuiltinTypeInterfaceImpl(TypeList<Args...>)
	{
		(..., (CreateTypeInterface<Args>()));
	}

	int SetupBuiltinTypeInterface(lua_State* L)
	{
		SetupBuiltinTypeInterfaceImpl(BuiltinTypes());
		return 0;
	}

	int SetupPtrMetaTable(lua_State* L)
	{
		lua_pushlightuserdata(L, nullptr); // #1 = lightuseradata
		lua_newtable(L); // #2 = metatable
		lua_pushcfunction(L, RefValueMetaDispatch<&ITypeInterface::MetaIndex>); // #3 = func
		lua_setfield(L, -2, "__index"); // #2
		lua_pushcfunction(L, RefValueMetaDispatch<&ITypeInterface::MetaNewIndex>); // #3 = func
		lua_setfield(L, -2, "__newindex"); // #2
		lua_pushcfunction(L, RefValueMetaDispatch<&ITypeInterface::MetaCall>); // #3 = func
		lua_setfield(L, -2, "__call"); // #2
		lua_pushcfunction(L, RefValueMetaDispatch<&ITypeInterface::MetaToString>); // #3 = func
		lua_setfield(L, -2, "__tostring"); // #2
		lua_setmetatable(L, -2); // #1 = lightuserdata
		lua_pop(L, 1); // #0
		return 0;
	}

	int SetupCppNewDelete(lua_State* L)
	{
		lua_newtable(L); // #1 = table
		lua_pushcfunction(L, CppNew);
		lua_setfield(L, -2, "new");
		lua_pushcfunction(L, CppDelete);
		lua_setfield(L, -2, "delete");
		lua_setglobal(L, "cpp");
		return 0;
	}

	int CallOnNamedStructCreate(lua_State* L, std::string_view struct_name)
	{
		// #1 = struct
		lua_pushlstring(L, struct_name.data(), struct_name.size()); // #2 = struct_name

		lua_getglobal(L, "OnStructCreate");
		// #3 = OnStructCreate
		lua_insert(L, -3); // #1=OnStructCreate #2=struct #3=struct_name

		if (int errc = lua_pcall(L, 2, 1, 0))
		{
			const char* errmsg = lua_tostring(L, -1);
			// TODO: print errmsg
			// #1 = errmsg
			lua_pop(L, 1);
			lua_pushnil(L);
			return 1;
		}
		// #1 = result
		return 1;
	}

	int PushLuaObjectByPtr(lua_State* L, void* Ptr)
	{
		assert(Ptr != nullptr);
		lua_getglobal(L, "_LUAOBJECT"); // #1 = _R._LUAOBJECT
		assert(!lua_isnil(L, -1));
		lua_pushlightuserdata(L, Ptr); // #2 = ptr
		lua_gettable(L, -2); // #2 = LuaObject
		if (lua_isnil(L, -1))
		{
			lua_pop(L, 2); // #0
			return 0;
		}
		else
		{
			lua_remove(L, -2); // #1 = LuaObject
			return 1;
		}
	}

	int LinkPtrToLuaObject(lua_State* L, void *Ptr)
	{
		assert(lua_istable(L, -1)); // #1 = LuaObject
		// add this pointer
		lua_pushlightuserdata(L, Ptr); // #2 = ptr
		lua_setfield(L, -1, "this"); // #1 = LuaObject

		// #1 = LuaObject
		lua_getglobal(L, "_LUAOBJECT"); // #2 = _R._LUACLASS
		assert(!lua_isnil(L, -1));
		lua_pushlightuserdata(L, Ptr); // #3 = ptr
		lua_pushvalue(L, -3); //  #4 = LuaObject
		lua_settable(L, -3);  // #2 = _R._LUACLASS
		lua_pop(L, 1); // #1 = LuaObject
		return 0;
	}

	int RemoveLuaObject(lua_State* L, void* Ptr)
	{
		lua_getglobal(L, "_LUAOBJECT"); // #1 = _R._LUACLASS
		assert(!lua_isnil(L, -1));
		lua_pushlightuserdata(L, Ptr); // #2 = ptr
		lua_pushnil(L); // #3 = nil
		lua_settable(L, -3); // #1 = _R._LUACLASS
		lua_pop(L, 1); // #0
		return 0;
	}

	bool GetPtrByLuaObject(lua_State* L, int N, void*&out)
	{
		if (lua_isnil(L, N))
			return false;
		lua_getfield(L, N, "this");
		if (lua_isnil(L, -1))
		{
			lua_pop(L, 1);
			return false;
		}
		out = lua_touserdata(L, -1);
		lua_pop(L, 1);
		return true;
	}

	void SetupRefTypeInterface(lua_State* L, void* ptr, const ITypeInterface* ti) 
	{
		lua_pushlightuserdata(L, (void*)ptr); // #1 = ptr
		lua_pushlightuserdata(L, (void*)ti); // #2 = interface
		lua_settable(L, LUA_REGISTRYINDEX); // #0
	}
	void ReleaseRefTypeInterface(lua_State* L, void* ptr)
	{
		lua_pushlightuserdata(L, (void*)ptr); // #1 = ptr
		lua_pushnil(L); // #2 = nil
		lua_settable(L, LUA_REGISTRYINDEX); // #0
	}
	const ITypeInterface* GetTypeInterfaceTop(lua_State* L)
	{
		// #1 = ptr
		lua_gettable(L, LUA_REGISTRYINDEX); // #1 = interface
		const ITypeInterface* ti = reinterpret_cast<const ITypeInterface*>(lua_touserdata(L, -1));
		lua_pop(L, 1);
		return ti;
	}
	const ITypeInterface* GetTypeInterface(lua_State* L, void* ptr)
	{
		lua_pushlightuserdata(L, ptr);
		return GetTypeInterfaceTop(L);
	}
}