#include "CharacterController.h"
#include "../../Engine/Tools/Debug.h"
#include "../../Engine/Tools/Debug.h"
#include "../../Engine/Object/GameObject.h"
#include "../../Engine/Core/InputManager.h"

using namespace GamePackage;

void CharacterController::Update(float deltaTime_){
	if(Vault::InputManager::GetKeyHeld(SDLK_w)){
		Vault::Vector3 currentPosition = gameObject->GetTransform()->GetPosition();
		gameObject->GetTransform()->SetPosition(currentPosition + Vault::Vector3(0.0f, 0.0f, -20.0f * deltaTime_));
	}

	if(Vault::InputManager::GetKeyHeld(SDLK_s)){
		Vault::Vector3 currentPosition = gameObject->GetTransform()->GetPosition();
		gameObject->GetTransform()->SetPosition(currentPosition + Vault::Vector3(0.0f, 0.0f, 20.0f * deltaTime_));
	}

	if(Vault::InputManager::GetKeyHeld(SDLK_a)){
		Vault::Vector3 currentPosition = gameObject->GetTransform()->GetPosition();
		gameObject->GetTransform()->SetPosition(currentPosition + Vault::Vector3(-20.0f * deltaTime_, 0.0f, 0.0f));
	}

	if(Vault::InputManager::GetKeyHeld(SDLK_d)){
		Vault::Vector3 currentPosition = gameObject->GetTransform()->GetPosition();
		gameObject->GetTransform()->SetPosition(currentPosition + Vault::Vector3(20.0f * deltaTime_, 0.0f, 0.0f));
	}

	if(Vault::InputManager::GetKeyHeld(SDLK_z)){
		Vault::Vector3 currentPosition = gameObject->GetTransform()->GetPosition();
		gameObject->GetTransform()->SetPosition(currentPosition + Vault::Vector3(0.0f, -20.0f * deltaTime_, 0.0f));
	}

	if(Vault::InputManager::GetKeyHeld(SDLK_x)){
		Vault::Vector3 currentPosition = gameObject->GetTransform()->GetPosition();
		gameObject->GetTransform()->SetPosition(currentPosition + Vault::Vector3(0.0f, 20.0f * deltaTime_, 0.0f));
	}

	if(Vault::InputManager::GetKeyHeld(SDLK_q)){
		float currentAngle = gameObject->GetTransform()->GetAngle();
		gameObject->GetTransform()->SetRotation(currentAngle + 90.0f * deltaTime_, Vault::Vector3(0.0f, 1.0f, 0.0f));
	}

	if(Vault::InputManager::GetKeyHeld(SDLK_e)){
		float currentAngle = gameObject->GetTransform()->GetAngle();
		gameObject->GetTransform()->SetRotation(currentAngle - 90.0f * deltaTime_, Vault::Vector3(0.0f, 1.0f, 0.0f));
	}

	if (Vault::InputManager::GetKeyUp(SDLK_q)) {
		float currentAngle = gameObject->GetTransform()->GetAngle();
		gameObject->GetTransform()->SetRotation(currentAngle, Vault::Vector3(0.0f, 1.0f, 0.0f));
	}

	if (Vault::InputManager::GetKeyUp(SDLK_e)) {
		float currentAngle = gameObject->GetTransform()->GetAngle();
		gameObject->GetTransform()->SetRotation(currentAngle, Vault::Vector3(0.0f, 1.0f, 0.0f));
	}
	if (Vault::InputManager::GetKeyUp(SDLK_f)) {
		std::cout << "Camera Vetor" << std::endl;
		std::cout << "Position: " << gameObject->GetTransform()->GetPosition().ToString() << std::endl;
		std::cout << "Forward: " << gameObject->GetTransform()->GetForward().ToString() << std::endl;
		std::cout << "Right:   " << gameObject->GetTransform()->GetRight().ToString() << std::endl;
		std::cout << "Up:      " << gameObject->GetTransform()->GetUp().ToString() << "\n" << std::endl;
		std::cout << "--------------------------------------------" << std::endl;
	}

	//--------------------Test---------------------
	Vault::Debug::DrawRayCast(gameObject->GetTransform()->GetRight());
	Vault::Debug::DrawRayCast(gameObject->GetTransform()->GetForward());
	Vault::Debug::DrawRayCast(gameObject->GetTransform()->GetUp());
	//-----------------------------------------------
}

