#include "CharacterController.h"

#include "../../Engine/Tools/Debug.h"
#include "../../Engine/Object/GameObject.h"
#include "../../Engine/Core/InputManager.h"

using namespace GamePackage;

void CharacterController::OnStart(){
	Script::OnStart();
}

void CharacterController::Update(float deltaTime_) {
	if (Vault::InputManager::GetKeyHeld(SDLK_w)) {
		Vault::Vector3 currentPosition = gameObject->GetTransform()->GetPosition();
		gameObject->GetTransform()->SetPosition(currentPosition + Vault::Vector3(0.0f, 0.0f, -50.0f)* deltaTime_);
	}

	if (Vault::InputManager::GetKeyHeld(SDLK_s)) {
		Vault::Vector3 currentPosition = gameObject->GetTransform()->GetPosition();
		gameObject->GetTransform()->SetPosition(currentPosition + Vault::Vector3(0.0f, 0.0f, 50.0f)* deltaTime_);
	}

	if (Vault::InputManager::GetKeyHeld(SDLK_a)) {
		Vault::Vector3 currentPosition = gameObject->GetTransform()->GetPosition();
		gameObject->GetTransform()->SetPosition(currentPosition + Vault::Vector3(-50.0f, 0.0f, 0.0f)* deltaTime_);
	}

	if (Vault::InputManager::GetKeyHeld(SDLK_d)) {
		Vault::Vector3 currentPosition = gameObject->GetTransform()->GetPosition();
		gameObject->GetTransform()->SetPosition(currentPosition + Vault::Vector3(50.0f, 0.0f, 0.0f)* deltaTime_);
	}

	if (Vault::InputManager::GetKeyHeld(SDLK_z)) {
		Vault::Vector3 currentPosition = gameObject->GetTransform()->GetPosition();
		gameObject->GetTransform()->SetPosition(currentPosition + Vault::Vector3(0.0f, -50.0f, 0.0f)* deltaTime_);
	}

	if (Vault::InputManager::GetKeyHeld(SDLK_x)) {
		Vault::Vector3 currentPosition = gameObject->GetTransform()->GetPosition();
		gameObject->GetTransform()->SetPosition(currentPosition + Vault::Vector3(0.0f, 50.0f, 0.0f)* deltaTime_);
	}
	//----------------------------------------------------------------------------------
	if (Vault::InputManager::GetKeyHeld(SDLK_h)) {
		Vault::Vector3 currentScale = gameObject->GetTransform()->GetScale();
		gameObject->GetTransform()->SetScale(currentScale + Vault::Vector3(5.0f, 5.0f, 5.0f)* deltaTime_);
	}
	if (Vault::InputManager::GetKeyHeld(SDLK_j)) {
		Vault::Vector3 currentScale = gameObject->GetTransform()->GetScale();
		gameObject->GetTransform()->SetScale(currentScale + Vault::Vector3(-5.0f, -5.0f, -5.0f)* deltaTime_);
	}
	//----------------------------------------------------------------------------------
	if (Vault::InputManager::GetKeyHeld(SDLK_q)) {
		Vault::Vector3 currentRotation = gameObject->GetTransform()->GetRotation();
		gameObject->GetTransform()->SetRotation(currentRotation + Vault::Vector3(0.0f, 90.0f, 0.0f)* deltaTime_);
	}
	if (Vault::InputManager::GetKeyHeld(SDLK_e)) {
		Vault::Vector3 currentRotation = gameObject->GetTransform()->GetRotation();
		gameObject->GetTransform()->SetRotation(currentRotation + Vault::Vector3(0.0f, -90.0f, 0.0f)* deltaTime_);
	}
	//----------------------------------------------------------------------------------
	if (Vault::InputManager::GetKeyHeld(SDLK_k)) {
		Vault::Vector3 currentRotation = gameObject->GetTransform()->GetRotation();
		gameObject->GetTransform()->SetRotation(currentRotation + Vault::Vector3(90.0f, 0.0f, 0.0f)* deltaTime_);
	}
	if (Vault::InputManager::GetKeyHeld(SDLK_l)) {
		Vault::Vector3 currentRotation = gameObject->GetTransform()->GetRotation();
		gameObject->GetTransform()->SetRotation(currentRotation + Vault::Vector3(-90.0f, 0.0f, 0.0f)* deltaTime_);
	}
	//----------------------------------------------------------------------------------
	if (Vault::InputManager::GetKeyHeld(SDLK_m)) {
		Vault::Vector3 currentRotation = gameObject->GetTransform()->GetRotation();
		gameObject->GetTransform()->SetRotation(currentRotation + Vault::Vector3(0.0f, 0.0f, 90.0f)* deltaTime_);
	}
	if (Vault::InputManager::GetKeyHeld(SDLK_n)) {
		Vault::Vector3 currentRotation = gameObject->GetTransform()->GetRotation();
		gameObject->GetTransform()->SetRotation(currentRotation + Vault::Vector3(0.0f, 0.0f, -90.0f)* deltaTime_);
	}
	//----------------------------------------------------------------------------------
	if (Vault::InputManager::GetKeyHeld(SDLK_p)) {
		gameObject->GetTransform()->SetRotation(Vault::Vector3(0.0f, 0.0f, 0.0f));
	}
	if (Vault::InputManager::GetKeyHeld(SDLK_o)) {
		gameObject->GetTransform()->SetPosition(Vault::Vector3(0.0f, 0.0f, 0.0f));
	}
	if (Vault::InputManager::GetKeyHeld(SDLK_i)) {
		gameObject->GetTransform()->SetScale(Vault::Vector3(1.0f, 1.0f, 1.0f));
	}
	if (Vault::InputManager::GetKeyUp(SDLK_f)) {
		std::cout << "Camera Vetor" << std::endl;
		std::cout << "Position: " << gameObject->GetTransform()->GetPosition().ToString() << std::endl;
		std::cout << "Forward: " << gameObject->GetTransform()->GetForward().ToString() << std::endl;
		std::cout << "Right:   " << gameObject->GetTransform()->GetRight().ToString() << std::endl;
		std::cout << "Up:      " << gameObject->GetTransform()->GetUp().ToString() << "\n" << std::endl;
		std::cout << "--------------------------------------------" << std::endl;
	}
}

void CharacterController::OnDestroy(){
}