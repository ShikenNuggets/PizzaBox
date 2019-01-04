#include "UISet.h"

#include "../../Tools/Debug.h"

using namespace PizzaBox;

UISet::UISet(std::string name_) : name(name_), elements(){
}

UISet::~UISet(){
	for(UIElement* e : elements){
		e->Destroy();
		delete e;
		e = nullptr;
	}

	elements.clear();
	elements.shrink_to_fit();
}

bool UISet::Initialize(){
	for(UIElement* e : elements){
		if(e->Initialize() == false){
			Debug::LogError("Could not initialize all elements of UISet!", __FILE__, __LINE__);
			return false;
		}
	}

	return true;
}

void UISet::Destroy(){
	for(UIElement* e : elements){
		e->Destroy();
	}
}

void UISet::Render(){
	for(UIElement* e : elements){
		if(e->GetEnable()){
			e->Render();
		}
	}
}