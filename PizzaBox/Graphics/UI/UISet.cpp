#include "UISet.h"

#include <rttr/registration.h>

#include "Tools/Debug.h"

using namespace PizzaBox;

//Suppress meaningless and unavoidable warning
#pragma warning( push )
#pragma warning( disable : 26444 )
RTTR_REGISTRATION{
	rttr::registration::class_<UISet>("UISet")
		.property("name", &UISet::name)
		.property("elements", &UISet::elements)
		.method("Initialize", &UISet::Initialize)
		.method("Destroy", &UISet::Destroy)
		.method("AddElement", &UISet::AddElement)
		.method("Render", &UISet::Render);
}
#pragma warning( pop )

UISet::UISet(const std::string& name_) : name(name_), elements(){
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

void UISet::AddElement(UIElement* element_){
	elements.push_back(element_);
}

void UISet::Render(){
	for(UIElement* e : elements){
		if(e->GetEnable()){
			e->Render();
		}
	}
}