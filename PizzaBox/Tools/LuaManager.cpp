#include "LuaManager.h"

#include "Debug.h"

using namespace PizzaBox;

//Forward declarations of global functions
//These unfortunately have to be global, if they're members of LuaManager then Lua can't recognize them
int CreateUserData(lua_State* L_);
int DestroyUserData(lua_State* L_);
int InvokeFuncOnUserData(lua_State* L_);
int IndexUserData(lua_State* L_);
int NewIndexUserData(lua_State* L_);

bool LuaManager::Initialize(){
	L = luaL_newstate();

	BindGlobalMethods();
	BindClasses();

	return true;
}

void LuaManager::Destroy(){
	lua_close(L);
}

bool LuaManager::BindGlobalMethods(){
	//Create a table called 'Global'
	//Any global functions can be called through Lua scripts with the syntax:
	//Global.Function()
	lua_newtable(L);
	lua_pushvalue(L, -1);
	lua_setglobal(L, "Global");

	lua_pushvalue(L, -1);
	for(auto& method : rttr::type::get_global_methods()){
		//Push every registered global method into the Global table
		lua_pushstring(L, method.get_name().to_string().c_str());
		lua_pushlightuserdata(L, (void*)&method);
		lua_pushcclosure(L, CallGlobalFromLua, 1);
		lua_settable(L, -3);
	}

	return true;
}

bool LuaManager::BindClasses(){
	for(auto& classToRegister : rttr::type::get_types()){
		if(!classToRegister.is_class()){
			continue;
		}

		std::string typeName = classToRegister.get_name().to_string();

		lua_newtable(L);
		lua_pushvalue(L, -1);
		lua_setglobal(L, typeName.c_str());

		lua_pushvalue(L, -1);
		lua_pushstring(L, typeName.c_str());
		lua_pushcclosure(L, CreateUserData, 1);
		lua_setfield(L, -2, "new");

		luaL_newmetatable(L, MetaTableName(classToRegister).c_str());
		lua_pushstring(L, "__gc");
		lua_pushcfunction(L, DestroyUserData);
		lua_settable(L, -3);

		lua_pushstring(L, "__index");
		lua_pushstring(L, typeName.c_str());
		lua_pushcclosure(L, IndexUserData, 1);
		lua_settable(L, -3);

		lua_pushstring(L, "__newindex");
		lua_pushstring(L, typeName.c_str());
		lua_pushcclosure(L, NewIndexUserData, 1);
		lua_settable(L, -3);
	}

	return true;
}

int LuaManager::InvokeMethod(lua_State* L_, rttr::method& methodToInvoke_, rttr::instance& object_){
	int luaStackOffset = 0;
	rttr::array_range<rttr::parameter_info> nativeParams = methodToInvoke_.get_parameter_infos();
	int numNativeArgs = static_cast<int>(nativeParams.size());
	int numLuaArgs = lua_gettop(L_);

	//If we're given too many arguments, just assume that the top of the stack has what we're looking for
	if(numLuaArgs > numNativeArgs){
		luaStackOffset = numLuaArgs - numNativeArgs;
		numLuaArgs = numNativeArgs;
	}

	//We can't properly call the function if we don't have the right number of arguments
	if(numLuaArgs != numNativeArgs){
		Debug::LogError("Invalid number of arguments passed to native function [" + methodToInvoke_.get_name().to_string() + "]! Expected " + std::to_string(numNativeArgs) + ", got " + std::to_string(numLuaArgs) + "!", __FILE__, __LINE__);
		return 0;
	}

	std::vector<rttr::argument> nativeArgs;
	nativeArgs.reserve(numNativeArgs);

	auto nativeParamsIt = nativeParams.begin();

	for(int i = 0; i < numLuaArgs; i++, nativeParamsIt++){
		const rttr::type nativeParamType = nativeParamsIt->get_type();

		int luaArgIndex = i + 1 + luaStackOffset;
		int luaArgType = lua_type(L_, luaArgIndex);

		nativeArgs.push_back(LuaToNativeArg(L_, nativeParamType, luaArgIndex, luaArgType));
	}

	rttr::variant result = methodToInvoke_.invoke_variadic(object_, nativeArgs);
	return ToLuaValue(L_, result);
}

rttr::argument LuaManager::LuaToNativeArg(lua_State* L_, const rttr::type& nativeType_, int luaStackArgIndex_, int luaArgType_){
	//TODO - Make sure we're copying the value we get off the lua stack and not just referencing it!!!
	//TODO - Some kind of error condition if we can't deduce the argument type
	//TODO - Can this be done with templates somehow?

	switch(luaArgType_){
		case LUA_TNUMBER:
			if(nativeType_ == rttr::type::get<char>()){
				return (char)lua_tonumber(L_, luaStackArgIndex_);
			}else if(nativeType_ == rttr::type::get<char16_t>()){
				return (char16_t)lua_tonumber(L_, luaStackArgIndex_);
			}else if(nativeType_ == rttr::type::get<char32_t>()){
				return (char32_t)lua_tonumber(L_, luaStackArgIndex_);
			}else if(nativeType_ == rttr::type::get<signed char>()){
				return (signed char)lua_tonumber(L_, luaStackArgIndex_);
			}else if(nativeType_ == rttr::type::get<signed short int>()){
				return (signed short int)lua_tonumber(L_, luaStackArgIndex_);
			}else if(nativeType_ == rttr::type::get<signed int>()){
				return (signed int)lua_tonumber(L_, luaStackArgIndex_);
			}else if(nativeType_ == rttr::type::get<signed long int>()){
				return (signed long int)lua_tonumber(L_, luaStackArgIndex_);
			}else if(nativeType_ == rttr::type::get<signed long long int>()){
				return (signed long long int)lua_tonumber(L_, luaStackArgIndex_);
			}else if(nativeType_ == rttr::type::get<unsigned char>()){
				return (unsigned char)lua_tonumber(L_, luaStackArgIndex_);
			}else if(nativeType_ == rttr::type::get<unsigned short int>()){
				return (unsigned short int)lua_tonumber(L_, luaStackArgIndex_);
			}else if(nativeType_ == rttr::type::get<unsigned int>()){
				return (unsigned int)lua_tonumber(L_, luaStackArgIndex_);
			}else if(nativeType_ == rttr::type::get<unsigned long int>()){
				return (unsigned long int)lua_tonumber(L_, luaStackArgIndex_);
			}else if(nativeType_ == rttr::type::get<unsigned long long int>()){
				return (unsigned long long int)lua_tonumber(L_, luaStackArgIndex_);
			}else if(nativeType_ == rttr::type::get<float>()){
				return (float)lua_tonumber(L_, luaStackArgIndex_);
			}else if(nativeType_ == rttr::type::get<double>()){
				return (double)lua_tonumber(L_, luaStackArgIndex_);
			}else if(nativeType_ == rttr::type::get<long double>()){
				return (long double)lua_tonumber(L_, luaStackArgIndex_);
			}else{
				Debug::LogError("Unrecognized parameter type [" + nativeType_.get_name().to_string() + "]!", __FILE__, __LINE__);
				return nullptr;
			}
		case LUA_TBOOLEAN:
			return (bool)lua_toboolean(L_, luaStackArgIndex_);
		case LUA_TFUNCTION:
			//TODO - Handle these cases
			return nullptr;
		case LUA_TLIGHTUSERDATA:
			//TODO - Handle these cases
			return nullptr;
		case LUA_TNIL:
			return nullptr;
		case LUA_TNONE:
			return nullptr;
		default:
			Debug::LogError("Unknown Lua Type!", __FILE__, __LINE__);
			return nullptr;
	}
}

int LuaManager::ToLuaValue(lua_State* L_, rttr::variant& result_){
	if(!result_.is_valid()){
		Debug::LogError("Method [" + result_.get_type().get_name().to_string() + "] could not be invoked!");
		return 0;
	}
	
	if(result_.is_type<void>() == false){
		//TODO - Handle all possible return types
		//TODO - Can this be done with templates somehow?
		if(result_.is_type<int>()){
			lua_pushnumber(L_, result_.get_value<int>());
			return 1;
		}else if(result_.get_type().is_class() || result_.get_type().is_pointer()){
			return CreateUserDataFromVariant(L_, result_);
		}else{
			Debug::LogError("Unhandled return type [" + result_.get_type().get_name().to_string() + "] from method [" + result_.get_type().get_name().to_string() + "]!");
			return 0;
		}
	}

	//Nothing needs to be returned
	return 0;
}

int LuaManager::CreateUserDataFromVariant(lua_State* L_, rttr::variant& v_){
	void* ud = lua_newuserdata(L_, sizeof(rttr::variant));
	int userDataStackIndex = lua_gettop(L_);
	new (ud) rttr::variant(v_);

	luaL_getmetatable(L_, MetaTableName(v_.get_type()).c_str());
	lua_setmetatable(L_, userDataStackIndex);

	lua_newtable(L_);
	lua_setuservalue(L_, userDataStackIndex);

	return 1;
}

std::string LuaManager::MetaTableName(const rttr::type& type_){
	if(type_.is_pointer()){
		return type_.get_raw_type().get_name().to_string() + "_MT_";
	}

	return (type_.get_name().to_string() + "_MT_");
}

int LuaManager::CallGlobalFromLua(lua_State* L_){
	rttr::method* m = (rttr::method*)lua_touserdata(L_, lua_upvalueindex(1));
	rttr::method& methodToInvoke = (*m);
	rttr::instance object = {};

	return InvokeMethod(L_, methodToInvoke, object);
}

/***************************************************************************/

int LuaManager::AddToLuaStack(lua_State* L_){
	return 0;
}

template <typename T>
inline int LuaManager::AddToLuaStack(lua_State* L_, T& value_){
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
inline int LuaManager::AddToLuaStack(lua_State* L_, T& value_, T2&... moreArgs_){
	return AddToLuaStack(L_, value_) + AddToLuaStack(L_, moreArgs_...);
}

template <typename... ARGS>
inline void LuaManager::CallScriptFunction(lua_State* L_, std::string functionName_, ARGS&... args_){
	lua_getglobal(L_, functionName_.c_str());
	if(lua_type(L_, -1) != LUA_TFUNCTION){
		Debug::LogError("Could not find Lua function [" + functionName_ + "]!", __FILE__, __LINE__);
		return;
	}

	int numArgs = AddToLuaStack(L_, args_...);
	int result = lua_pcall(L_, numArgs, 0, 0);
	if(result != LUA_OK){
		Debug::LogError("Call to Lua function [" + functionName_ + "] was not completed! Lua Error: " + lua_tostring(L_, -1), __FILE__, __LINE__);
	}
}

int CreateUserData(lua_State* L_){
	const char* typeName = (const char*)lua_tostring(L_, lua_upvalueindex(1));
	rttr::type typeToCreate = rttr::type::get_by_name(typeName);

	void* ud = lua_newuserdata(L_, sizeof(rttr::variant));
	new (ud) rttr::variant(typeToCreate.create());

	luaL_getmetatable(L_, LuaManager::MetaTableName(typeToCreate).c_str());
	lua_setmetatable(L_, 1);

	lua_newtable(L_);
	lua_setuservalue(L_, 1);

	return 1;
}

int DestroyUserData(lua_State* L_){
	rttr::variant* ud = (rttr::variant*)lua_touserdata(L_, -1);

	if(ud == nullptr){
		Debug::LogWarning("Attempted to destroy null userdata!", __FILE__, __LINE__);
		return 0;
	}

	ud->~variant();
	return 0;
}

int InvokeFuncOnUserData(lua_State* L_){
	auto m = *(rttr::method*)lua_touserdata(L_, lua_upvalueindex(1));
	if(lua_isuserdata(L_, 1) == false){
		Debug::LogError("Userdata not found on Lua stack!", __FILE__, __LINE__);
		return 0;
	}

	auto udPtr = (rttr::variant*)lua_touserdata(L_, 1);
	if(udPtr == nullptr){
		Debug::LogError("Could not retrieve userdata from Lua stack!", __FILE__, __LINE__);
		return 0;
	}

	auto ud = *udPtr;
	rttr::instance object(ud);
	LuaManager::InvokeMethod(L_, m, object);

	//TODO - Need to pass parameters to native method
	//TODO - Need to return values from native method

	return 0;
}

int IndexUserData(lua_State* L_){
	const char* typeName = (const char*)lua_tostring(L_, lua_upvalueindex(1));
	rttr::type typeInfo = rttr::type::get_by_name(typeName);

	if(lua_isuserdata(L_, 1) == false){
		Debug::LogError("Userdata not found on Lua stack!", __FILE__, __LINE__);
		return 0;
	}

	if(lua_isstring(L_, 2) == false){
		Debug::LogError("Name of native property/method found on Lua stack!", __FILE__, __LINE__);
		return 0;
	}

	auto udPtr = (rttr::variant*)lua_touserdata(L_, 1);
	if(udPtr == nullptr){
		Debug::LogError("Could not retrieve userdata from Lua stack!", __FILE__, __LINE__);
		return 0;
	}

	auto var = *udPtr;

	const char* fieldName = (const char*)lua_tostring(L_, 2);
	rttr::method m = typeInfo.get_method(fieldName);
	if(m.is_valid()){
		void* methodUD = lua_newuserdata(L_, sizeof(rttr::method));
		new (methodUD) rttr::method(m);
		lua_pushcclosure(L_, InvokeFuncOnUserData, 1);
		return 1;
	}

	rttr::property p = typeInfo.get_property(fieldName);
	if(p.is_valid()){
		auto ud = *(rttr::variant*)lua_touserdata(L_, 1);
		rttr::variant result = p.get_value(ud);
		if(result.is_valid()){
			return LuaManager::ToLuaValue(L_, result);
		}
	}

	//If not a method or property, assume it's a uservalue
	lua_getuservalue(L_, 1);
	lua_pushvalue(L_, 2);
	lua_gettable(L_, -2);
	return 1; //This will return nil even if nothing is there
}

int NewIndexUserData(lua_State* L_){
	const char* typeName = (const char*)lua_tostring(L_, lua_upvalueindex(1));
	rttr::type typeInfo = rttr::type::get_by_name(typeName);

	if(lua_isuserdata(L_, 1) == false){
		Debug::LogError("Userdata not found on Lua stack!", __FILE__, __LINE__);
		return 0;
	}

	if(lua_isstring(L_, 2) == false){
		Debug::LogError("Could not retrieve userdata from Lua stack!", __FILE__, __LINE__);
		return 0;
	}

	const char* fieldName = (const char*)lua_tostring(L_, 2);
	rttr::property p = typeInfo.get_property(fieldName);
	if(p.is_valid()){
		auto ud = *(rttr::variant*)lua_touserdata(L_, 1);

		int luaType = lua_type(L_, 3);
		//TODO - Check all possible types
		//TODO - Can this be done with templates somehow
		switch(luaType){
			case LUA_TNUMBER:
				if(p.get_type() == rttr::type::get<int>()){
					int val = (int)lua_tonumber(L_, 3);
					p.set_value(ud, val);
				}else{
					//TODO - ERROR
				}
				break;
			default:
				//TODO - ERROR
				break;
		}

		return 0;
	}

	lua_getuservalue(L_, 1);
	lua_pushvalue(L_, 2);
	lua_pushvalue(L_, 3);
	lua_settable(L_, -3); //1[2] = 3

	return 0;
}