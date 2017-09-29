#include <iostream>

#include <fmod.hpp>
#include <fmod_studio.hpp>

#include "Engine/Core/GameManager.h"
#include "Game/Game.h"

int main(int argc, char* argv[]){
	//This will cause compilation to fail for a 64-bit build (we aren't prepared to do this yet)
	static_assert(sizeof(void*) == 4, "This program is not ready for 64-bit build");

	//Create the Engine and the Game
	Vault::GameManager* gameManager = new Vault::GameManager();
	GamePackage::Game* game = new GamePackage::Game("ProtoType");

	//Initialize the engine, make sure to pass in the game
	gameManager->Initialize(game);
	//Runs the main game loop
	gameManager->Run();
	//When the game loop finishes, destroy the engine
	gameManager->Destroy();
	//Delete the game
	delete game;
	game = nullptr;

	//This is to keep the console from closing when the game ends
	std::cout << "\nThe program is now complete. Press enter to exit." << std::endl;
	std::cin.get();
	return 0;
}