#ifndef LUA_MANAGER_H
#define LUA_MANAGER_H

#include <lua.hpp>
#include <rttr/registration.h>

namespace PizzaBox{
	class LuaManager{
	public:
		static bool Initialize();
		static void Destroy();

		static void EnableScript(const std::string& script_);

		static std::string MetaTableName(const rttr::type& type_);

		static lua_State* L;

		static bool BindGlobalMethods();
		static bool BindClasses();
		static int InvokeMethod(lua_State* L_, const rttr::method& methodToInvoke_, const rttr::instance& object_);

		static rttr::argument LuaToNativeArg(lua_State* L_, const rttr::type& nativeType_, int luaStackArgIndex_, int luaArgType_, int i_);
		static int ToLuaValue(lua_State* L_, rttr::variant& result_);
		static int ToLuaValue(lua_State* L_, rttr::variant& result_, const std::string methodName_);
		static int CreateUserDataFromVariant(lua_State* L_, rttr::variant& v_);
		
		static int CallGlobalFromLua(lua_State* L_);

		static int AddToLuaStack(lua_State* L_);

		template <typename T>
		inline static int AddToLuaStack(lua_State* L_, T& value_){
			rttr::type typeOfT = rttr::type::get<T>();
			if(typeOfT.is_class()){
				//Pass by reference if the value is a class
				rttr::variant v(&value_);
				return ToLuaValue(L_, v);
			}

			//Otherwise pass by value
			rttr::variant v(value_);
			return ToLuaValue(L_, v);
		}

		template <typename T, typename... T2>
		inline static int AddToLuaStack(lua_State* L_, T& value_, T2&... moreArgs_){
			return AddToLuaStack(L_, value_) + AddToLuaStack(L_, moreArgs_...);
		}

		template <typename... ARGS>
		static void CallScriptFunction(lua_State* L_, std::string functionName_, ARGS&... args_){
			lua_getglobal(L_, functionName_.c_str());
			if(lua_type(L_, -1) != LUA_TFUNCTION){
				Debug::LogError("Could not find Lua function [" + functionName_ + "]!", __FILE__, __LINE__);
				return;
			}

			int numArgs = AddToLuaStack(L_, args_...);
			int result = lua_pcall(L, numArgs, 0, 0);
			if(result != LUA_OK){
				Debug::LogError("Call to Lua function [" + functionName_ + "] was not completed! Lua Error: " + lua_tostring(L_, -1), __FILE__, __LINE__);
			}
		}

	//private:
		static std::vector<union PassByValue> argValues;
		static std::vector<std::string> stringArgValues;
	};
}

#endif //!LUA_MANAGER_H