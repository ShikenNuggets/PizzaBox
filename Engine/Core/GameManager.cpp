#include "GameManager.h"

#include <iostream>

using namespace Vault;

//Static Instance
GameManager* GameManager::instance = nullptr;

//Initialize all member variables to default values here
//We don't necessarily need to do this for every variable, but it's generally a good idea to do it anyway
GameManager::GameManager() : name("VaultEngine"), gameInterface(nullptr), isRunning(false){
}

//We use Destroy to clean up the memory for this, so we don't need to put anything in here
GameManager::~GameManager(){
}

void GameManager::Run(GameInterface* gameInterface_){
	instance = new GameManager();

	if(instance->Initialize(gameInterface_) == false){
		std::cout << "Error! GameManager could not be initialized" << std::endl;
		return;
	}else{
		instance->RunGameLoop();	
	}

	instance->Destroy();
	delete instance;
	instance = nullptr;
}

void GameManager::Stop(){
	instance->isRunning = false;
}

std::string GameManager::Name(){
	return instance->name;
}

//If any initializations fail, stop and return false
//If everything works, return true
bool GameManager::Initialize(GameInterface* gameInterface_){
	//If no game is passed in, there's no point in initializing the engine
	if(gameInterface_ == nullptr){
		std::cout << "Error: No GameInterface found!" << std::endl;
		return false;
	}else{
		gameInterface = gameInterface_;
		name = gameInterface->name;
	}

	//Initialize the RenderEngine (pass in width and height for the Window)
	if(RenderEngine::Initialize(800, 600) == false){
		std::cout << "Error: RenderEngine could not be initialized!" << std::endl;
		return false;
	}

	//Initialize the InputManager
	if(InputManager::Initialize() == false){
		std::cout << "Error: InputManager could not be initialized!" << std::endl;
		return false;
	}

	//Initialize the Physics Engine
	if(PhysicEngine::Initialize() == false){
		std::cout << "Error: PhysicEngine could not be initialized!" << std::endl;
		return false;
	}
	
	//Initialize the SceneManager
	if(SceneManager::Initialize() == false){
		std::cout << "Error: SceneManager could not be initialized!" << std::endl;
		return false;
	}

	//Initialize the AudioManager
	if(AudioManager::Initialize() == false){
		std::cout << "Error: AudioManager could not be initialized!" << std::endl;
		return false;
	}

	//Initialize the GameInterface
	if(gameInterface->Initialize() == false){
		std::cout << "Error: GameInterface could not be initialized!" << std::endl;
		return false;
	}

	//Setting isRunning here makes sure the game loop will run
	//If it isn't set to true here (ie, if initialization fails), the game loop won't run when Run is called
	isRunning = true;
	return true;
}

//Destroy and delete all engine subsystems
//Things should be destroyed/deleted in reverse order that they were created
//Example, the gameInterface depends on the whole engine, so it should be initialized last and destroyed first
void GameManager::Destroy(){
	//We don't delete the gameInterface here, we just destroy it
	if(gameInterface != nullptr){
		gameInterface->Destroy();
		gameInterface = nullptr;
	}

	AudioManager::Destroy();
	SceneManager::Destroy();
	PhysicEngine::Destroy();
	InputManager::Destroy();
	RenderEngine::Destroy();
}

void GameManager::RunGameLoop(){
	Timer timer = Timer();
	timer.Start(60U); //Start a 60FPS timer
	//Main Game Loop
	//If initialization was successful, isRunning will be true and the game loop will run
	while(isRunning){
		//Update the timer for this frame
		//This should be the first thing that happens
		timer.UpdateFrameTicks();

		//Check all input for this frame
		//If a quit event is triggered, PollInput will call GameManager::Stop()
		//This should be the first thing that happens after updating the timer
		InputManager::PollInput();

		//Other things that need to happen here (no particular order)
		//Run 'Update' on any custom game logic
		//Run 'LateUpdate' on any custom game logic (if we decide to have a LateUpdate)

		//Update all physics objects in the current scene
		PhysicEngine::Update(timer.GetDeltaTime());

		//Test and resolve collision
		//Update animation

		//Update the Audio Engine
		AudioManager::Update();

		//Render all renderable objects in the current scene
		//Render the rendered frame to the window
		//This should be the last thing that happens before delaying the timer
		RenderEngine::Render();

		//Wait the appropriate amount of time before starting the next frame
		//This should be the last thing that happens in the game loop
		timer.Delay();
	}
}