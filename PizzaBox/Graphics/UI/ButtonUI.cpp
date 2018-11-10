#include "ButtonUI.h"
#include "../../Tools/Debug.h"
using namespace PizzaBox;

ButtonUI::ButtonUI(std::string name_, Rect rect_, Script* obj, void(Script::*function)()) : UIElement(name_, rect_, obj, function) {
}

ButtonUI::~ButtonUI(){
}

bool ButtonUI::Initialize(){
	return true;
}

void ButtonUI::Destroy(){
}

void ButtonUI::Render(){
}

void ButtonUI::OnClick() {
	// Run pointer
	Debug::Log("Clicky Click");
	if (clickFunction == nullptr)
		return;
		
	(scrap->*clickFunction)();
	
}
void ButtonUI::OnRelease() {
}