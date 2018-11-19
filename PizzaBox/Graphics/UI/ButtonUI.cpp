#include "ButtonUI.h"
#include "../../Tools/Debug.h"
using namespace PizzaBox;

ButtonUI::ButtonUI(std::string name_, Rect rect_, Script* obj) : UIElement(name_, rect_, obj) {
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
	if (script == nullptr) {
	//Debug::Log("Null Script Click");
	}
	if (script != nullptr) {
		//Debug::Log("Clicky Click");
		script->OnUI(UIEvent::OnClick);
	}
}
void ButtonUI::OnRelease() {
	if (script == nullptr) {
		//Debug::Log("Null Script Release");
	}
	if (script != nullptr) {
		//Debug::Log("Release");
		script->OnUI(UIEvent::OnRelease);
	}
}