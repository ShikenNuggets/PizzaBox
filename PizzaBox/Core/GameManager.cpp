#include "GameManager.h"

#include <rttr/registration.h>

#include "Config.h"
#include "SceneManager.h"
#include "Time.h"
#include "Animation/AnimEngine.h"
#include "Audio/AudioManager.h"
#include "Graphics/Text/FontEngine.h"
#include "Input/InputManager.h"
#include "Physics/PhysicsEngine.h"
#include "Resource/ResourceManager.h"
#include "Script/ScriptManager.h"
#include "Tools/Debug.h"
#include "Tools/EngineStats.h"
#include "Tools/LuaManager.h"
#include "Tools/Random.h"

using namespace PizzaBox;

//Suppress meaningless and unavoidable warning
#pragma warning( push )
#pragma warning( disable : 26444 )
RTTR_REGISTRATION{
	rttr::registration::class_<GameManager>("GameManager")
		.method("Run", &GameManager::Run)
		.method("Stop", &GameManager::Stop)
		.method("Name", &GameManager::Name)
		.property_readonly("version", &GameManager::version);
}
#pragma warning( pop )

//Static instance
GameManager* GameManager::instance = nullptr;

//Initialize all member variables to default values here
//We don't necessarily need to do this for every variable, but it's generally a good idea to do it like this anyway
GameManager::GameManager(GameInterface* gameInterface_) : gameInterface(gameInterface_), isRunning(false){
	//Make sure the GameInterface is a valid pointer
	//We do this exact assertion in the Run function so this should never trigger
	//But you can never be too careful
	_ASSERT(gameInterface != nullptr);

	if(Debug::Initialize() == false){
		throw std::exception("Error: Debug System could not be initialized!");
	}

	if(EngineStats::Initialize() == false){
		throw std::exception("EngineStats could not be initialized!");
	}

	if(Config::Initialize() == false){
		throw std::exception("Config System could not be initialized!");
	}

	if(ResourceManager::Initialize() == false){
		throw std::exception("ResourceManager could not be initialized!");
	}

	if(RenderEngine::Initialize(gameInterface->name) == false){
		throw std::exception("RenderEngine could not be initialized!");
	}

	if(AnimEngine::Initialize() == false){
		throw std::exception("Animation System could not be initialized!");
	}

	if(FontEngine::Initialize() == false){
		throw std::exception("FontEngine could not be initialized!");
	}

	if(InputManager::Initialize() == false){
		throw std::exception("InputManager could not be initialized!");
	}

	if(PhysicsEngine::Initialize() == false){
		throw std::exception("PhysicsEngine could not be initialized!");
	}

	if(AudioManager::Initialize() == false){
		throw std::exception("AudioManager could not be initialized!");
	}

	if(LuaManager::Initialize() == false){
		throw std::exception("LuaManager could not be initialized!");
	}

	if(ScriptManager::Initialize() == false){
		throw std::exception("Script Manager could not be initialized!");
	}

	if(Time::Initialize() == false){
		throw std::exception("Timer subsystems could not be initialized!");
	}

	//Since this needs to be the first engine subsystem we unload, it should be the last one we load
	if(SceneManager::Initialize() == false){
		throw std::exception("SceneManager could not be initialized!");
	}
	
	//Seed our random number generation
	Random::SetSeed();

	//Load our permanent resources
	ResourceManager::LoadPermanentResources();

	//Initialize the GameInterface
	if(gameInterface->Initialize() == false){
		throw std::exception("GameInterface could not be initialized!");
	}

	//In Debug mode, test loading all scenes
	//If you uncomment this, you get to test all the scene initializations right away (at the expense of startup speed)
	//You should leave this out to speed things up for normal testing, but it can be useful for tracking down scene initialization errors
	#ifdef _DEBUG
	//if(SceneManager::TestLoadingAllScenes() == false){
	//	throw std::exception("SceneManager could not load all scenes!");
	//}
	#endif //_DEBUG

	//Load the initial scene after initializing the GameInterface
	if(SceneManager::LoadInitialScene() == false){
		throw std::exception("SceneManager could not load the initial scene!");
	}

	//Setting isRunning here makes sure the game loop will run
	isRunning = true;
}

//Destroy and delete all engine subsystems
//Things should be destroyed/deleted in reverse order that they were created
//Example, the gameInterface depends on the whole engine, so it should be initialized last and destroyed first
GameManager::~GameManager(){
	//We don't delete the gameInterface here, we just destroy it
	if(gameInterface != nullptr){
		gameInterface->Destroy();
		gameInterface = nullptr;
	}

	//Unload our permanent resources
	ResourceManager::UnloadPermanentResources();

	//SceneManager needs to be unloaded before any other engine subsystems
	SceneManager::Destroy();
	ScriptManager::Destroy();
	LuaManager::Destroy();
	AudioManager::Destroy();
	PhysicsEngine::Destroy();
	InputManager::Destroy();
	FontEngine::Destroy();
	AnimEngine::Destroy();
	RenderEngine::Destroy();
	ResourceManager::Destroy();
	Config::Destroy();
	EngineStats::Destroy();
	Debug::Destroy();

	isRunning = false;
}

void GameManager::Run(GameInterface* gameInterface_){
	_ASSERT(instance == nullptr); //GameManager must not already exist
	_ASSERT(gameInterface_ != nullptr); //GameInterface must be a valid pointer

	try{
		instance = new GameManager(gameInterface_);
		instance->RunGameLoop();
	}catch(const std::exception& e){
		PizzaBox::Debug::DisplayFatalErrorMessage("Unhandled Exception!", e.what());
	}catch(const std::string& e){
		PizzaBox::Debug::DisplayFatalErrorMessage("Unhandled Exception!", e);
	}catch(int e){
		PizzaBox::Debug::DisplayFatalErrorMessage("Unhandled Exception!", "Exception Code: " + std::to_string(e));
	}catch(...){
		PizzaBox::Debug::DisplayFatalErrorMessage("Unhandled Exception!", "Unknown exception type!");
	}

	//Cleanup the GameManager
	if(instance != nullptr){
		delete instance;
		instance = nullptr;
	}
}

void GameManager::Stop(){
	_ASSERT(instance != nullptr); //GameManager must exist
	instance->isRunning = false;
}

std::string GameManager::Name(){
	_ASSERT(instance != nullptr); //GameManager must exist
	_ASSERT(instance->gameInterface != nullptr); //GameInterface must exist
	return instance->gameInterface->name;
}

void GameManager::RunGameLoop(){
	//If isRunning is not true then initialization either never happened or failed
	//If it failed then this should never have been called in the first place
	_ASSERT(isRunning == true);

	Time::Start();

	//Main Game Loop
	while(isRunning){
		Debug::StartProfiling("Main Game Loop");

		//This should be the first thing that happens
		Time::UpdateFrameTicks();

		//This should be the first thing that happens after updating the timer
		InputManager::PollInput();

		//This should be done before any game logic
		if(SceneManager::Update() == false){
			//Don't bother doing anything else if something dies here
			throw std::exception("An error has occured while updating the SceneManager!");
		}

		PhysicsEngine::Update(Time::DeltaTime());

		ScriptManager::Update(Time::DeltaTime());

		AudioManager::Update();

		AnimEngine::Update(Time::DeltaTime());

		//Render all renderable objects in the current scene and draw the rendered frame to the window
		//This should be the last thing that happens before delaying the timer
		RenderEngine::Render();
		
		//Stop measuring the length of the game loop before the Timer delay
		Debug::EndProfiling("Main Game Loop");

		EngineStats::Update(Time::PureDeltaTime());

		//Wait the appropriate amount of time before starting the next frame
		//This should be the very last thing that happens in the game loop
		Time::Delay();
	}
}