#include "LogoManager.h"

#include <Input/InputManager.h>
#include <Core/GameManager.h>
#include <Core\Time.h>
#include <Core/SceneManager.h>
using namespace GamePackage;

LogoManager::LogoManager(PizzaBox::ImageUI* imgPtr_, float endTime_, float waitTime_) : imgPtr(imgPtr_), currentTime(0.0f), 
																	transparency(0.0f), endTime(endTime_), waitTime(waitTime_){
	
}

void LogoManager::OnStart() {
	Script::OnStart(); 
	if (imgPtr == nullptr) {
		_ASSERT(false);
	}
}

void LogoManager::Update(const float deltaTime_) {  
	currentTime += PizzaBox::Time::RealDeltaTime(); 
	if (currentTime > endTime) {
		//currentTime = 0.0f;
		PizzaBox::SceneManager::LoadScene(1);
	}
	// Transparency building up to half - wait time
	if (currentTime >= 0.0f && currentTime < (endTime / 2.0f - waitTime)) {
		transparency = (currentTime - 0.0f) / ((endTime / 2.0f - waitTime) - 0.0f);
	}
	// Transparency holding for wait time
	else if (currentTime >= (endTime / 2.0f - waitTime) && currentTime < (endTime / 2.0f)) {
		transparency = 1.0f;
	}
	// Transparency reducing after half 
	else {
		transparency = ((endTime - currentTime) / (endTime / 2.0f));
	} 
	imgPtr->SetTransparency(transparency);
	// Early escape
	if (PizzaBox::InputManager::GetButtonDown("Exit")) {
		PizzaBox::GameManager::Stop(); 
		ExitProcess(0);		// Exit the Console		
	} 
}

void LogoManager::OnDestroy() {
	if (imgPtr != nullptr) {
		imgPtr = nullptr;
	}
}
