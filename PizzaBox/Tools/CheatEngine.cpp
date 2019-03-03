#include "CheatEngine.h"

using namespace PizzaBox;

std::map<std::string, std::string> CheatEngine::cheats;

bool CheatEngine::Initialize(){
	return true;
}

void CheatEngine::Destroy(){
	cheats.clear();
}

void CheatEngine::AddCheat(const std::string& cheatName_, const std::string& cheatCode_){
	cheats.emplace(cheatName_, cheatCode_);
}