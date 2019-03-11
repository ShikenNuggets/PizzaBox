#include "ButtonUI.h"

#include <rttr/registration.h>

#include "Graphics/RenderEngine.h"
#include "Resource/ResourceManager.h"
#include "Tools/Debug.h"

using namespace PizzaBox;

//Suppress meaningless and unavoidable warning
#pragma warning( push )
#pragma warning( disable : 26444 )
RTTR_REGISTRATION{
	rttr::registration::class_<ButtonUI>("ButtonUI")
		.constructor<std::string>()
		.constructor<std::string, const Rect&>()
		.constructor<std::string, const Rect&, std::string>()
		.constructor<std::string, const Rect&, std::string, Script*>()
		.method("Initialize", &ButtonUI::Initialize)
		.method("Destroy", &ButtonUI::Destroy)
		.method("Render", &ButtonUI::Render);
}
#pragma warning( pop )

ButtonUI::ButtonUI(const std::string& name_, const Rect& rect_, const std::string& imageName_, Script* script_) : UIElement(name_, rect_, script_), transparency(1.0f), imageName(imageName_) {
	std::string newImageName = name_ + "Image";
	image = new ImageUI(newImageName, imageName_, rect_);
	text = nullptr; 
}

ButtonUI::ButtonUI(const std::string& name_, const UIEventFunc function_, const Rect& rect_, const std::string& imageName_) : UIElement(name_, rect_, function_), transparency(1.0f), imageName(imageName_){
	std::string newImageName = name_ + "Image";
	image = new ImageUI(newImageName, imageName_, rect_);
	text = nullptr;
}

ButtonUI::~ButtonUI(){
}

bool ButtonUI::Initialize(){ 
	if (image->Initialize() == false) {
		return false;
	} 

	if (text != nullptr) {
		bool texInit = text->Initialize();
		if (texInit == false) {
			return false;
		}
	}

	return true;
}

void ButtonUI::Destroy(){ 
	if (image != nullptr) {
		image->Destroy();
		delete image;
		image = nullptr;
	}
	if (text != nullptr) {
		text->Destroy();
		delete text;
		text = nullptr;
	} 
}

void ButtonUI::Render(){
	if (image != nullptr) {
		image->Render();
	}
	if (text != nullptr) {
		text->Render();
	}
}

void ButtonUI::AddText(std::string words) {  
	Rect wordRect = Rect();
	wordRect.x = rect.x + rect.w / 6.0f;
	wordRect.y = rect.y + rect.h / 2.5f;
	wordRect.w = rect.w;
	wordRect.h = rect.h;
	text = new TextUI("ButtonText", wordRect, words, "ArialFont"); 
}