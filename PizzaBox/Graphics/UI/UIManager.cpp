#include "UIManager.h"

#include <algorithm>

#include <rttr/registration.h>

#include "Core/GameManager.h"
#include "Tools/Debug.h"
#include "Input/InputManager.h"
#include "Graphics/RenderEngine.h"

using namespace PizzaBox;

std::vector<UISet*> UIManager::sets = std::vector<UISet*>();
std::vector<UISet*> UIManager::activeSets = std::vector<UISet*>();

//Suppress meaningless and unavoidable warning
#pragma warning( push )
#pragma warning( disable : 26444 )
RTTR_REGISTRATION{
	rttr::registration::class_<UIManager>("UIManager")
		.method("Initialize", &UIManager::Initialize)
		.method("Destroy", &UIManager::Destroy)
		.method("Update", &UIManager::Update)
		.method("Render", &UIManager::Render)
		.method("AddToSet", &UIManager::AddSet)
		.method("EnableSet", &UIManager::EnableSet)
		.method("DisableSet", &UIManager::DisableSet)
		.method("DisableAllSets", &UIManager::DisableAllSets)
		.method("ToggleSet", &UIManager::ToggleSet)
		.method("IsSetActive", &UIManager::IsSetActive)
		.method("MoveSetUp", &UIManager::MoveSetUp)
		.method("MoveSetDown", &UIManager::MoveSetDown)
		.method("MoveSetToTop", &UIManager::MoveSetToTop)
		.method("MoveSetToBottom", &UIManager::MoveSetToBottom);
}
#pragma warning( pop )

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

void UIManager::Update(){
	ScreenCoordinate mousePos = PizzaBox::InputManager::GetMousePosition();

	//Convert mouse position from pixel space into UI space
	float mX = static_cast<float>(mousePos.x) / static_cast<float>(RenderEngine::ScreenSize().x);
	float mY = static_cast<float>(mousePos.y) / static_cast<float>(RenderEngine::ScreenSize().y);

	if(PizzaBox::InputManager::GetMouseDown(SDL_BUTTON_LEFT)){
		for(UISet* set : activeSets){
			for(UIElement* e : set->elements){
				//Skip this button if it's not active
				if(e->GetEnable() == false){
					continue;
				}  
				float halfWidth = e->rect.w / 2.0f;
				float halfHeight = e->rect.h / 2.0f;
				if (mX > e->rect.x - halfWidth && mX < e->rect.x + halfWidth) {
					if (mY < (1.0f - e->rect.y) + halfHeight && mY >((1.0f - e->rect.y) - halfHeight)) {
						e->OnClick();
					} //end of y check
				}// end of x check
			}// end of for(set->elements)
		}// end of for(activeSets)
	}

	if(PizzaBox::InputManager::GetMouseUp(SDL_BUTTON_LEFT)){
		for(UISet* set : activeSets){
			for(UIElement* e : set->elements){
				//Skip this button if it's not active
				if(e->GetEnable() == false){
					continue;
				}
				float halfWidth = e->rect.w / 2.0f;
				float halfHeight = e->rect.h / 2.0f;
				if(mX > e->rect.x - halfWidth && mX < e->rect.x + halfWidth){
					if (mY < (1.0f - e->rect.y) + halfHeight && mY >((1.0f - e->rect.y) - halfHeight)){
						//Debug::Log("Release");
						e->OnRelease();
					}//end of y check
				}// end of x check
			}// end of for(set->elements)
		}// end of for(activeSets)
	}
}

void UIManager::EnableSet(const std::string& name_){
	for(UISet* s : activeSets){
		if(s->name == name_){
			return; //This set is already enabled
		}
	}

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

void UIManager::DisableSet(const std::string& name_){
	for(UISet* s : activeSets){
		if(s->name == name_){
			s->Destroy();
			break;
		}
	}

	//Remove any sets that match the name passed in here
	activeSets.erase( std::remove_if(activeSets.begin(), activeSets.end(), [name_](UISet* s){ return s->name == name_; }), activeSets.end());
}

void UIManager::DisableAllSets(){
	for(UISet* s : activeSets){
		s->Destroy();
	}

	activeSets.clear();
}

void UIManager::ToggleSet(const std::string& name_){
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

bool UIManager::IsSetActive(const std::string& setName_){
	for(const auto& set : activeSets){
		if(set->name == setName_){
			return true;
		}
	}

	return false;
}

void UIManager::MoveSetUp(const std::string& setName_){
	UISet* setToMove = nullptr;
	for(UISet* s : activeSets){
		if(s->name == setName_){
			setToMove = s;
			break;
		}
	}

	if(setToMove == nullptr){
		Debug::LogWarning("Invalid name passed into function, no UISet named " + setName_ + " found!", __FILE__, __LINE__);
		return;
	}

	if(setToMove == activeSets.back()){
		return;
	}

	auto it = std::find(activeSets.begin(), activeSets.end(), setToMove);
	std::iter_swap(it, it + 1);
}

void UIManager::MoveSetDown(const std::string& setName_){
	UISet* setToMove = nullptr;
	for(UISet* s : activeSets){
		if(s->name == setName_){
			setToMove = s;
			break;
		}
	}

	if(setToMove == nullptr){
		Debug::LogWarning("Invalid name passed into function, no UISet named " + setName_ + " found!", __FILE__, __LINE__);
		return;
	}

	if(setToMove == activeSets.front()){
		return;
	}

	auto it = std::find(activeSets.begin(), activeSets.end(), setToMove);
	std::iter_swap(it, it - 1);
}

void UIManager::MoveSetToTop(const std::string& setName_){
	UISet* setToMove = nullptr;
	for(UISet* s : activeSets){
		if(s->name == setName_){
			setToMove = s;
			break;
		}
	}

	if(setToMove == nullptr){
		Debug::LogWarning("Invalid name passed into function, no UISet named " + setName_ + " found!", __FILE__, __LINE__);
		return;
	}

	activeSets.erase(std::remove(activeSets.begin(), activeSets.end(), setToMove), activeSets.end());
	activeSets.push_back(setToMove); //Back of the list is the "top" of the UI rendering stack
}

void UIManager::MoveSetToBottom(const std::string& setName_){
	UISet* setToMove = nullptr;
	for(UISet* s : activeSets){
		if(s->name == setName_){
			setToMove = s;
			break;
		}
	}

	if(setToMove == nullptr){
		Debug::LogWarning("Invalid name passed into function, no UISet named " + setName_ + " found!", __FILE__, __LINE__);
		return;
	}

	activeSets.erase(std::remove(activeSets.begin(), activeSets.end(), setToMove), activeSets.end());
	activeSets.insert(activeSets.begin(), setToMove); //Front of the list is the "bottom" of the UI rendering stack
}