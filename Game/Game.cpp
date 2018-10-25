#include "Game.h"
#include "Scenes/DefaultScene.h"
#include "Scenes/SolarScene.h"

#include <Core/SceneManager.h>
#include <Input/InputManager.h>
#include <Graphics/UI/UIManager.h>
#include <Graphics/UI/ButtonUI.h>
using namespace GamePackage;

Game::Game(const std::string name_) : GameInterface(name_){
}

Game::~Game(){
}

bool Game::Initialize(){

	//UI Set
	PizzaBox::Rect rect;
	rect.x = 0.2f;
	rect.y = 0.2f;
	rect.w = 0.2f;
	rect.h = 0.2f;
	PizzaBox::UISet* uiSet = new PizzaBox::UISet("UI");
	uiSet->elements.push_back(new PizzaBox::ButtonUI("Button", rect));
	PizzaBox::UIManager::AddSet(uiSet);
	//Inputs
	PizzaBox::Axis* horizontal = new PizzaBox::Axis();
	horizontal->SetKeyInput(SDLK_d, SDLK_a);
	horizontal->SetGamepadAxis(0, 0);
	PizzaBox::InputManager::AddAxis("Horizontal", horizontal);

	PizzaBox::Axis* vertical = new PizzaBox::Axis();
	vertical->SetKeyInput(SDLK_x, SDLK_z);
	vertical->SetGamepadPad(0, PizzaBox::Axis::AxisType::Y);
	PizzaBox::InputManager::AddAxis("Vertical", vertical);

	PizzaBox::Axis* depthMove = new PizzaBox::Axis();
	depthMove->SetKeyInput(SDLK_s, SDLK_w);
	depthMove->SetGamepadAxis(0, 1);
	PizzaBox::InputManager::AddAxis("Depth", depthMove);

	PizzaBox::Axis* scale = new PizzaBox::Axis();
	scale->SetKeyInput(SDLK_h, SDLK_j);
	scale->SetGamepadPad(0, PizzaBox::Axis::AxisType::X);
	PizzaBox::InputManager::AddAxis("Scale", scale);

	PizzaBox::Axis* rotateX = new PizzaBox::Axis();
	rotateX->SetKeyInput(SDLK_k, SDLK_l);
	rotateX->SetGamepadAxis(0, 4);
	PizzaBox::InputManager::AddAxis("RotateX", rotateX);

	PizzaBox::Axis* rotateY = new PizzaBox::Axis();
	rotateY->SetKeyInput(SDLK_q, SDLK_e);
	rotateY->SetGamepadAxis(0, 3);
	PizzaBox::InputManager::AddAxis("RotateY", rotateY);

	PizzaBox::Axis* rotateZ = new PizzaBox::Axis();
	rotateZ->SetKeyInput(SDLK_m, SDLK_n);
	PizzaBox::InputManager::AddAxis("RotateZ", rotateZ);

	PizzaBox::Button* resetPos = new PizzaBox::Button();
	resetPos->SetKeyInput(SDLK_o);
	resetPos->SetGamepadInput(0, 0);
	PizzaBox::InputManager::AddButton("ResetPos", resetPos);

	PizzaBox::Button* resetRot = new PizzaBox::Button();
	resetRot->SetKeyInput(SDLK_p);
	resetRot->SetGamepadInput(0, 1);
	PizzaBox::InputManager::AddButton("ResetRot", resetRot);

	PizzaBox::Button* resetScale = new PizzaBox::Button();
	resetScale->SetKeyInput(SDLK_i);
	resetScale->SetGamepadInput(0, 2);
	PizzaBox::InputManager::AddButton("ResetScale", resetScale);

	PizzaBox::Button* print = new PizzaBox::Button();
	print->SetKeyInput(SDLK_f);
	print->SetGamepadInput(0, 3);
	PizzaBox::InputManager::AddButton("Print", print);

	PizzaBox::Button* Die = new PizzaBox::Button();
	Die->SetKeyInput(SDLK_ESCAPE);
	Die->SetGamepadInput(0, 7);
	PizzaBox::InputManager::AddButton("Exit", Die);

	PizzaBox::Button* pauseToggle = new PizzaBox::Button();
	pauseToggle->SetKeyInput(SDLK_g);
	pauseToggle->SetGamepadInput(0, 1);
	PizzaBox::InputManager::AddButton("togglePause", pauseToggle);

	//Add scenes to the SceneManager
	PizzaBox::SceneManager::AddScene(new DefaultScene());
	//PizzaBox::SceneManager::AddScene(new SolarScene());

	return true;
}

void Game::Destroy(){
}