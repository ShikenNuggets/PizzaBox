#include "TrackballControlled.h"

#include "../../Engine/Graphics/RenderEngine.h"
#include "../../Engine/Core/InputManager.h"
#include "../../Engine/Object/GameObject.h"

using namespace GamePackage;

TrackballControlled::TrackballControlled() : Vault::Script(), isActive(false), trackball(nullptr), screenSize(), lastMousePos(){
}

TrackballControlled::~TrackballControlled(){
}

void TrackballControlled::OnStart(){
	screenSize = Vault::RenderEngine::ScreenSize();
	trackball = new Vault::Trackball(screenSize);
	Script::OnStart();
}

void TrackballControlled::Update(const float deltaTime){
	//Checking this every frame is SUPER inefficient, but it'll be fine for now
	if(screenSize != Vault::RenderEngine::ScreenSize()){
		screenSize = Vault::RenderEngine::ScreenSize();
		trackball->SetWindowDimensions(screenSize);
	}

	if(Vault::InputManager::GetMouseDown(SDL_BUTTON_LEFT)){
		lastMousePos = Vault::InputManager::GetMousePosition();
		isActive = true;
		trackball->OnLeftMouseDown(lastMousePos);
	}

	if(Vault::InputManager::GetMouseUp(SDL_BUTTON_LEFT)){
		isActive = false;
	}

	if(isActive){
		//If the mouse position has changed, update the trackball
		if(lastMousePos != Vault::InputManager::GetMousePosition()){
			lastMousePos = Vault::InputManager::GetMousePosition();

			trackball->OnMouseMove(lastMousePos);

			gameObject->GetTransform()->SetRotation(Vault::MatrixMath::Matrix3ToEuler(trackball->GetMatrix3()));
		}
	}
}

void TrackballControlled::OnDestroy(){
	if(trackball != nullptr){
		delete trackball;
		trackball = nullptr;
	}
}