#include "UIManager.h"

#include <algorithm>

#include "../../Tools/Debug.h"
#include "../../Core/GameManager.h"

using namespace PizzaBox;

std::vector<UISet*> UIManager::sets = std::vector<UISet*>();
std::vector<UISet*> UIManager::activeSets = std::vector<UISet*>();
std::vector<ButtonUI*> UIManager::buttons = std::vector<ButtonUI*>();
bool UIManager::Initialize(){
	//No sets should be added before the UI Manager is ready to go
	_ASSERT(sets.size() == 0);

	return true;
}

void UIManager::Destroy(){
	for(UISet* s : sets){
		if(s != nullptr){
			s->Destroy();
			delete s;
			s = nullptr;
		}
	}

	sets.clear();
	sets.shrink_to_fit();

	activeSets.clear();
	activeSets.shrink_to_fit();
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
void UIManager::Update() {

	ScreenCoordinate temp = PizzaBox::InputManager::GetMousePosition();
	std::vector<ButtonUI*>buttonList;
	//buttonList.erase(std::remove_if(buttonList.begin(), buttonList.end(), [](const ButtonUI* bui) { return !bui->GetEnable(); }), buttonList.end());
	//auto spotList = spots;
	//spotList.erase(std::remove_if(spotList.begin(), spotList.end(), [](const SpotLight* sl) { return !sl->GetEnable(); }), spotList.end());
	if (PizzaBox::InputManager::GetMouseDown(SDL_BUTTON_LEFT)) {
		buttonList = buttons;
		buttonList.erase(std::remove_if(buttonList.begin(), buttonList.end(), [](const ButtonUI* bui) { return !bui->GetEnable(); }), buttonList.end());
		for (ButtonUI* b:buttonList){

			if (temp.x > b->rect.x && temp.x < b->rect.x + b->rect.w && temp.y > b->rect.y && temp.y < b->rect.y + b->rect.h)
			{
				Debug::Log("Click");
			}

		}
	}

	if (PizzaBox::InputManager::GetMouseUp(SDL_BUTTON_LEFT)) {
		buttonList = buttons;
		buttonList.erase(std::remove_if(buttonList.begin(), buttonList.end(), [](const ButtonUI* bui) { return !bui->GetEnable(); }), buttonList.end());

		buttonList = buttons;
		buttonList.erase(std::remove_if(buttonList.begin(), buttonList.end(), [](const ButtonUI* bui) { return !bui->GetEnable(); }), buttonList.end());
		for (ButtonUI* b : buttonList) {

			if (temp.x > b->rect.x && temp.x < b->rect.x + b->rect.w && temp.y > b->rect.y && temp.y < b->rect.y + b->rect.h)
			{
				Debug::Log("Release");
			}

		}



	}


}
void UIManager::EnableSet(std::string name_){
	for(UISet* s : sets){
		if(s->name == name_){
			//This is the one we're looking for
			if(s->Initialize() == false){
				Debug::DisplayFatalErrorMessage("UI Error", "Could not initialize UI Set " + s->name + "!");
				GameManager::Stop();
			}
			activeSets.push_back(s);
			return;
		}
	}

	Debug::LogWarning("Invalid name passed into function, no UISet named " + name_ + " found!", __FILE__, __LINE__);
}

void UIManager::DisableSet(std::string name_){
	for(UISet* s : activeSets){
		if(s->name == name_){
			s->Destroy();
			break;
		}
	}

	//Remove any sets that match the name passed in here
	activeSets.erase(
		std::remove_if(activeSets.begin(), activeSets.end(),
			[name_](UISet* s){ return s->name == name_; }),
		activeSets.end()
	);
}

void UIManager::ToggleSet(std::string name_){
	for(UISet* s : activeSets){
		if(s->name == name_){
			DisableSet(name_);
			return;
		}
	}

	for(UISet* s : sets){
		if(s->name == name_){
			EnableSet(name_);
			return;
		}
	}

	Debug::LogWarning("Attempted to toggle nonexistant UI Set " + name_ + "!");
}

void UIManager::MoveSetForward(std::string setName_){
	_ASSERT(false); //This function has not been implemented yet - TODO

	UISet* setToMove = nullptr;
	for(UISet* s : activeSets){
		if(s->name == setName_){
			setToMove = s;
		}
	}

	if(setToMove == nullptr){
		Debug::LogWarning("", __FILE__, __LINE__);
	}

	//Remove any sets that match the name passed in here
	activeSets.erase(
		std::remove_if(activeSets.begin(), activeSets.end(),
			[setName_](UISet* s){ return s->name == setName_; }),
		activeSets.end()
	);
}

void UIManager::MoveSetBack(std::string setName_){
	_ASSERT(false); //This function has not been implemented yet - TODO
}

void UIManager::MoveSetToFront(std::string setName_){
	_ASSERT(false); //This function has not been implemented yet - TODO
}

void UIManager::MoveSetToBack(std::string setName_){
	_ASSERT(false); //This function has not been implemented yet - TODO
}