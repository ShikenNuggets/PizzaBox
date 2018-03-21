#include "CharacterController.h"

#include "../../Engine/Tools/Debug.h"
#include "../../Engine/Object/GameObject.h"
#include "../../Engine/Core/InputManager.h"
#include "../../Engine/Core/GameManager.h"

using namespace GamePackage;

void CharacterController::OnStart(){
	Script::OnStart();
}

void CharacterController::Update(const float deltaTime_){
	Vault::Vector3 currentPosition = gameObject->GetTransform()->GetPosition();
	float moveX = Vault::InputManager::GetAxis("Horizontal");
	float moveY = Vault::InputManager::GetAxis("Vertical");
	float moveZ = Vault::InputManager::GetAxis("Depth");
	
	gameObject->GetTransform()->Translate(gameObject->GetTransform()->GetRight() * 15.0f * moveX * deltaTime_);
	gameObject->GetTransform()->Translate(gameObject->GetTransform()->GetUp() * 15.0f * moveY * deltaTime_);
	gameObject->GetTransform()->Translate(gameObject->GetTransform()->GetForward() * -15.0f * moveZ * deltaTime_);

	//Vault::Vector3 moveAxis = Vault::Vector3(15.0f * moveX, 15.0f * moveY, 15.0f * moveZ) * deltaTime_;
	//gameObject->GetTransform()->SetPosition(currentPosition + moveAxis);

	//----------------------------------------------------------------------------------//

	Vault::Vector3 currentScale = gameObject->GetTransform()->GetScale();
	float scaleAxis = Vault::InputManager::GetAxis("Scale");
	gameObject->GetTransform()->SetScale(currentScale + Vault::Vector3(1.0f, 1.0f, 1.0f) * scaleAxis * deltaTime_);

	//----------------------------------------------------------------------------------//

	Vault::Euler currentRotation = gameObject->GetTransform()->GetRotation();
	float rotateX = Vault::InputManager::GetAxis("RotateX");
	float rotateY = Vault::InputManager::GetAxis("RotateY");
	float rotateZ = Vault::InputManager::GetAxis("RotateZ");
	Vault::Euler rotateAxis = Vault::Euler(90.0f * rotateX, 90.0f * rotateY, 90.0f * rotateZ) * deltaTime_;
	gameObject->GetTransform()->Rotate(rotateAxis);

	//----------------------------------------------------------------------------------//

	if(Vault::InputManager::GetButtonDown("ResetPos")){
		gameObject->GetTransform()->SetPosition(Vault::Vector3(0.0f, 0.0f, 0.0f));
	}

	if(Vault::InputManager::GetButtonDown("ResetRot")){
		gameObject->GetTransform()->SetRotation(Vault::Euler(0.0f, 0.0f, 0.0f));
	}

	if(Vault::InputManager::GetButtonDown("ResetScale")){
		gameObject->GetTransform()->SetScale(Vault::Vector3(1.0f, 1.0f, 1.0f));
	}

	if(Vault::InputManager::GetButtonDown("Print")){
		Vault::Debug::Log("Vectors: ");
		Vault::Debug::Log("Position: " + gameObject->GetTransform()->GetPosition().ToString());
		Vault::Debug::Log("Forward: " + gameObject->GetTransform()->GetForward().ToString());
		Vault::Debug::Log("Right: " + gameObject->GetTransform()->GetRight().ToString());
		Vault::Debug::Log("Up: " + gameObject->GetTransform()->GetUp().ToString());
		Vault::Debug::Log("--------------------------------------------");
	}
	if (Vault::InputManager::GetButtonDown("Exit")) {
		Vault::GameManager::Stop();
	}
}

void CharacterController::OnDestroy(){
}