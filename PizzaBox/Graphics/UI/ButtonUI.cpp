#include "ButtonUI.h"

using namespace PizzaBox;

ButtonUI::ButtonUI(std::string name_, Rect rect_) : UIElement(name_, rect_){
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
}

void ButtonUI::OnRelease() {
}