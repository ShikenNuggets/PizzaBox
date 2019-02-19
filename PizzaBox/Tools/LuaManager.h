#ifndef LUA_MANAGER_H
#define LUA_MANAGER_H

#include <lua.hpp>
#include <rttr/registration.h>

namespace PizzaBox{
	class LuaManager{
	public:
		static bool Initialize();
		static void Destroy();

		static std::string MetaTableName(const rttr::type& type_);

		static lua_State* L;

		static bool BindGlobalMethods();
		static bool BindClasses();
		static int InvokeMethod(lua_State* L_, rttr::method& methodToInvoke_, rttr::instance& object_);

		static rttr::argument LuaToNativeArg(lua_State* L_, const rttr::type& nativeType_, int luaStackArgIndex_, int luaArgType_);
		static int ToLuaValue(lua_State* L_, rttr::variant& result_);
		static int CreateUserDataFromVariant(lua_State* L_, rttr::variant& v_);
		
		static int CallGlobalFromLua(lua_State* L_);

		int AddToLuaStack(lua_State* L_);

		template <typename T>
		inline int AddToLuaStack(lua_State* L_, T& value_);

		template <typename T, typename... T2>
		inline int AddToLuaStack(lua_State* L_, T& value_, T2&... moreArgs_);

		template <typename... ARGS>
		inline void CallScriptFunction(lua_State* L_, std::string functionName_, ARGS&... args_);

		//int CreateUserData(lua_State* L_);
		//int DestroyUserData(lua_State* L_);
		//int InvokeFuncOnUserData(lua_State* L_);
		//int IndexUserData(lua_State* L_);
		//int NewIndexUserData(lua_State* L_);
	};
}

#endif //!LUA_MANAGER_H