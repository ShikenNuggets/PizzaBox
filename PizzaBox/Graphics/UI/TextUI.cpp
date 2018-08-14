#include "TextUI.h"

#include "../../Resource/ResourceManager.h"

using namespace PizzaBox;

TextUI::TextUI(std::string name_, std::string text_, std::string fontName_, Color color_) : UIElement(name_), text(text_), fontName(fontName_), font(nullptr), color(color_){
}

TextUI::~TextUI(){
}

bool TextUI::Initialize(){
	font = ResourceManager::LoadResource<Font>(fontName);
	if(font == nullptr){
		Debug::LogError("Font " + fontName + " could not be loaded!", __FILE__, __LINE__);
		return false;
	}

	return true;
}

void TextUI::Destroy(){
	ResourceManager::UnloadResource(fontName);
	font = nullptr;
}

void TextUI::Render(){
}