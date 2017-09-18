#include "GameManager.h"

#include <iostream>

using namespace Vault;

//Initialize all variables to default values here
//We don't necessarily need to do this for every variable, but it's generally a good idea to do it anyway
GameManager::GameManager() : window(nullptr), inputManager(nullptr), sceneManager(nullptr), audioManager(nullptr), gameInterface(nullptr), isRunning(false){
}

//We use Destroy to clean up the memory for this, so we don't need to put anything in here
GameManager::~GameManager(){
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
	}

	//Create and initialize a Window
	window = new Window(gameInterface_->name, 800, 600);
	if(window->Initialize() == false){
		std::cout << "Error: Window could not be initialized!" << std::endl;
		return false;
	}

	//Create and initialize the InputManager
	inputManager = new InputManager();
	if(inputManager->Initialize() == false){
		std::cout << "Error: InputManager could not be initialized!" << std::endl;
		return false;
	}

	//Create and Initialize the SceneManager
	sceneManager = new SceneManager();
	if(sceneManager->Initialize() == false){
		std::cout << "Error: SceneManager could not be initialized!" << std::endl;
		return false;
	}

	//Create and Initialize the AudioManager
	audioManager = AudioManager::Instance();
	if(audioManager->Initialize() == false){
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
	gameInterface->Destroy();

	//AudioManger is static, so the static function will delete it
	AudioManager::Destroy();
	audioManager = nullptr;

	sceneManager->Destroy();
	delete sceneManager;
	sceneManager = nullptr;

	inputManager->Destroy();
	delete inputManager;
	inputManager = nullptr;

	window->Destroy();
	delete window;
	window = nullptr;
}

void GameManager::Run(){
	//Main Game Loop
	//If initialization was successful, isRunning will be true and the game loop will run
	while(isRunning){
		Timer timer = Timer();
		timer.Start();

		//If a quit event is triggered, PollInput will return false
		if(inputManager->PollInput() == false){
			break;
		}

		audioManager->Update();

		//To use the time between the last frame and this frame
		//timer.GetDeltaTime();

		//Other things that need to happen here (no particular order)
		//Run 'Update' on any custom game logic
		//Run 'LateUpdate' on any custom game logic (if we decide to have a LateUpdate)
		//Update all physics objects in the current scene
		//Test and resolve collision
		//Update animation
		//Render all renderable objects in the current scene

		//Draw the current frame
		window->UpdateWindow();

		SDL_Delay(timer.GetSleepTime(60U));
	}
}