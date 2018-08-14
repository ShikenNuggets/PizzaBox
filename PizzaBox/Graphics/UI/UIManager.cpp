#include "UIManager.h"

#include <algorithm>

#include "../../Tools/Debug.h"

using namespace PizzaBox;

bool UIManager::Initialize(){
	return true;
}

void UIManager::Destroy(){
}

void UIManager::Render(){
	for(UISet* s : activeSets){
		s->Render();
	}
}

void UIManager::AddSet(UISet* set_){
	//Must be a valid pointer to a UISet
	_ASSERT(set_ != nullptr);

	for(UISet* s : sets){
		//This will fire if a set with this name already exists
		_ASSERT(set_->name != s->name);
	}

	sets.push_back(set_);
}

void UIManager::EnableSet(std::string name_){
	for(UISet* s : sets){
		if(s->name == name_){
			//This is the one we're looking for
			activeSets.push_back(s);
			return;
		}
	}

	Debug::LogWarning("Invalid name passed into function, no UISet named " + name_ + " found!", __FILE__, __LINE__);
}

void UIManager::DisableSet(std::string name_){
#ifdef _DEBUG
	bool found = false;

	for(UISet* s : sets){
		if(s->name == name_){
			found = true;
			break;
		}
	}

	if(!found){
		Debug::LogWarning("Invalid name passed into function, no UISet named " + name_ + " found!", __FILE__, __LINE__);
		return;
	}
#endif //_DEBUG


	//Remove any sets that match the name passed in here
	activeSets.erase(
		std::remove_if(activeSets.begin(), activeSets.end(),
			[name_](UISet* s){ return s->name == name_; }),
		activeSets.end()
	);
}