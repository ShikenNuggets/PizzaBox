#include <iostream>

#include "Engine/GameManager.h"
#include "Game/Game.h"

int main(int argc, char* argv[]){
	//Create the Engine and the Game
	Vault::GameManager* gameManager = new Vault::GameManager();
	SpaceGame::Game* game = new SpaceGame::Game("Space Game");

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
	std::cout << "The program is now complete. Press enter to exit." << std::endl;
	std::cin.get();
	return 0;
}