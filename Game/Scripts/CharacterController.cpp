#include "CharacterController.h"

#include <Core\Time.h>
#include <Tools/Debug.h>
#include <Object/GameObject.h>
#include <Input/InputManager.h>
#include <Core/GameManager.h>
#include <Graphics\MeshRender.h>

using namespace GamePackage;

CharacterController::CharacterController() : toggle(false){
}

void CharacterController::OnStart(){
	Script::OnStart();
	toggle = false;
}

void CharacterController::Update(const float deltaTime_){
	PizzaBox::Vector3 currentPosition = gameObject->GetTransform()->GetPosition();
	float moveX = PizzaBox::InputManager::GetAxis("Horizontal");
	float moveY = PizzaBox::InputManager::GetAxis("Vertical");
	float moveZ = PizzaBox::InputManager::GetAxis("Depth");
	
	gameObject->GetTransform()->Translate(gameObject->GetTransform()->GetRight() * 15.0f * moveX * PizzaBox::Time::RealDeltaTime());
	gameObject->GetTransform()->Translate(gameObject->GetTransform()->GetUp() * 15.0f * moveY * PizzaBox::Time::RealDeltaTime());
	gameObject->GetTransform()->Translate(gameObject->GetTransform()->GetForward() * -15.0f * moveZ * PizzaBox::Time::RealDeltaTime());

	//PizzaBox::Vector3 moveAxis = PizzaBox::Vector3(15.0f * moveX, 15.0f * moveY, 15.0f * moveZ) * deltaTime_;
	//gameObject->GetTransform()->SetPosition(currentPosition + moveAxis);

	//----------------------------------------------------------------------------------//

	PizzaBox::Vector3 currentScale = gameObject->GetTransform()->GetScale();
	float scaleAxis = PizzaBox::InputManager::GetAxis("Scale");
	gameObject->GetTransform()->SetScale(currentScale + PizzaBox::Vector3(1.0f, 1.0f, 1.0f) * scaleAxis * deltaTime_);

	//----------------------------------------------------------------------------------//

	PizzaBox::Euler currentRotation = gameObject->GetTransform()->GetRotation();
	float rotateX = PizzaBox::InputManager::GetAxis("RotateX");
	float rotateY = PizzaBox::InputManager::GetAxis("RotateY");
	float rotateZ = PizzaBox::InputManager::GetAxis("RotateZ");
	PizzaBox::Euler rotateAxis = PizzaBox::Euler(90.0f * rotateX, 90.0f * rotateY, 90.0f * rotateZ) * PizzaBox::Time::RealDeltaTime();
	gameObject->GetTransform()->Rotate(rotateAxis);

	//----------------------------------------------------------------------------------//

	if(PizzaBox::InputManager::GetButtonDown("ResetPos")){
		gameObject->GetTransform()->SetPosition(PizzaBox::Vector3(0.0f, 0.0f, 0.0f));
	}

	if(PizzaBox::InputManager::GetButtonDown("ResetRot")){
		gameObject->GetTransform()->SetRotation(PizzaBox::Euler(0.0f, 0.0f, 0.0f));
	}

	if(PizzaBox::InputManager::GetButtonDown("ResetScale")){
		gameObject->GetTransform()->SetScale(PizzaBox::Vector3(1.0f, 1.0f, 1.0f));
	}

	if(PizzaBox::InputManager::GetButtonDown("Print")){
		PizzaBox::Debug::Log("Vectors: ");
		PizzaBox::Debug::Log("Position: " + gameObject->GetTransform()->GetPosition().ToString());
		PizzaBox::Debug::Log("Forward: " + gameObject->GetTransform()->GetForward().ToString());
		PizzaBox::Debug::Log("Right: " + gameObject->GetTransform()->GetRight().ToString());
		PizzaBox::Debug::Log("Up: " + gameObject->GetTransform()->GetUp().ToString());
		PizzaBox::Debug::Log("--------------------------------------------");
	}

	if (PizzaBox::InputManager::GetButtonDown("Exit")) {
		PizzaBox::GameManager::Stop();
		ExitProcess(0);				// <-- this will shut down the console as well
	}

	if (PizzaBox::InputManager::GetButtonDown("PauseToggle")) {
		toggle = !toggle;

		if (toggle == true) {
			PizzaBox::Time::SetTimeScale(0.0f);
		} else if (toggle == false) {
			PizzaBox::Time::SetTimeScale(1.0f);
		}
	}
}

void CharacterController::OnDestroy(){
}