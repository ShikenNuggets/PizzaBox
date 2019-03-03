#include "ConsoleUI.h"

using namespace PizzaBox;

ConsoleUI::ConsoleUI(const Rect& rect_) : UIElement("Console", rect_){
}

ConsoleUI::~ConsoleUI(){
}

bool ConsoleUI::Initialize(){
	return true;
}

void ConsoleUI::Destroy(){
}

void ConsoleUI::Render(){
}