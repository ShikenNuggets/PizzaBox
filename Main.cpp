#include <iostream>

#include "Engine/GameManager.h"
#include "Game/Game.h"

int main(int argc, char* argv[]){
	Vault::GameManager* gameManager = new Vault::GameManager();
	SpaceGame::Game* game = new SpaceGame::Game("Space Game");

	gameManager->Initialize(game);
	gameManager->Run();
	gameManager->Destroy();

	std::cout << "The program is now complete. Press enter to exit." << std::endl;
	std::cin.get();
	return 0;
}