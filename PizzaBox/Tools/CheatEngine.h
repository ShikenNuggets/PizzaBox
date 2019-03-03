#ifndef CHEAT_ENGINE_H
#define CHEAT_ENGINE_H

#include <string>
#include <map>

#include "LuaManager.h"

namespace PizzaBox{
	class CheatEngine{
	public:
		static bool Initialize();
		static void Destroy();

		static void AddCheat(const std::string& cheatName_, const std::string& cheatCode_);

		template <typename... ARGS>
		inline static void DoCheat(const std::string& cheatName_, ARGS&... args_){
			LuaManager::RunCommand(cheats.at(cheatName_), args_...);
		}

	private:
		static std::map<std::string, std::string> cheats;
	};
}

#endif //!CHEAT_ENGINE_H