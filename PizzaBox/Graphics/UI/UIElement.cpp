#include "UIElement.h"

#include <rttr/registration.h>

#include "Math/Math.h"

using namespace PizzaBox;

//Suppress meaningless and unavoidable warning
#pragma warning( push )
#pragma warning( disable : 26444 )
RTTR_REGISTRATION{
	rttr::registration::class_<UIElement>("UIElement")
		.property("name", &UIElement::name)
		.property("rect", &UIElement::rect)
		.method("GetEnable", &UIElement::GetEnable)
		.method("SetEnable", &UIElement::SetEnable)
		.method("GetScript", &UIElement::GetScript)
		.method("SetScript", &UIElement::SetScript)
		.method("Initialize", &UIElement::Initialize)
		.method("Destroy", &UIElement::Destroy)
		.method("Render", &UIElement::Render)
		.method("OnClick", &UIElement::OnClick)
		.method("OnRelease", &UIElement::OnRelease);
}
#pragma warning( pop )

void UIElement::Clamp(){
	if(!clampToScreen){
		return;
	}

	if(rect.x - rect.w / 2.0f < 0.0f){
		rect.x += Math::Abs(rect.x - rect.w / 2.0f);
	}

	if(rect.x + rect.w / 2.0f > 1.0f){
		rect.x -= Math::Abs(rect.x + rect.w / 2.0f);
	}

	if(rect.y - rect.h / 2.0f < 0.0f){
		rect.x += Math::Abs(rect.y - rect.h / 2.0f);
	}

	if(rect.y + rect.h / 2.0f > 1.0f){
		rect.x -= Math::Abs(rect.y + rect.h / 2.0f);
	}
}