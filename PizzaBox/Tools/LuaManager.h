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
		static int InvokeMethod(lua_State* L_, rttr::method& methodToInvoke_, rttr::instance& object_);

		static rttr::argument LuaToNativeArg(lua_State* L_, const rttr::type& nativeType_, int luaStackArgIndex_, int luaArgType_, int i_);
		static int ToLuaValue(lua_State* L_, rttr::variant& result_);
		static int CreateUserDataFromVariant(lua_State* L_, rttr::variant& v_);
		
		static int CallGlobalFromLua(lua_State* L_);

		static int AddToLuaStack(lua_State* L_);

		template <typename T>
		inline int AddToLuaStack(lua_State* L_, T& value_);

		template <typename T, typename... T2>
		inline int AddToLuaStack(lua_State* L_, T& value_, T2&... moreArgs_);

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

		/*static void CallScriptFunction(std::string functionName_);*/

		//int CreateUserData(lua_State* L_);
		//int DestroyUserData(lua_State* L_);
		//int InvokeFuncOnUserData(lua_State* L_);
		//int IndexUserData(lua_State* L_);
		//int NewIndexUserData(lua_State* L_);

	private:
		union PassByValue{
			char charVal;
			char16_t char16Val;
			char32_t char32Val;
			wchar_t wCharVal;

			signed char sCharVal;
			signed short int shortVal;
			signed int sIntVal;
			signed long int sLongVal;
			signed long long int sLongLongVal;

			unsigned char uCharVal;
			unsigned short int uShortVal;
			unsigned int uIntVal;
			unsigned long int uLongVal;
			unsigned long long int uLongLongVal;

			float floatVal;
			double doubleVal;
			long double longDoubleVal;

			bool boolVal;
			void* ptrVal;

			char* csVal;
			const char* ccsVal;
		};

		static std::vector<PassByValue> argValues;
		static std::vector<std::string> stringArgValues;
	};
}

#endif //!LUA_MANAGER_H