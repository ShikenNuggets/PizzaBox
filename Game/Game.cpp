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

	//Add scenes to the SceneManager
	PizzaBox::SceneManager::AddScene(new DefaultScene());
	//PizzaBox::SceneManager::AddScene(new SolarScene());

	return true;
}

void Game::Destroy(){
}