#include "Game.h"
#include "DefaultScene.h"

#include "../Engine/Resource/ResourceManager.h"
#include "../Engine/Core/SceneManager.h"
#include "../Engine/Graphics/Model.h"
#include "../Engine/Graphics/Texture.h"
#include "../Engine/Graphics/Shader.h"
using namespace GamePackage;

Game::Game(const std::string name_) : GameInterface(name_){
}

Game::~Game(){
}

bool Game::Initialize(){
	//Add resources to the ResourceManager
			//Shaders
	Vault::ResourceManager::AddResource("DefaultShader", new Vault::Shader("Resources/Shaders/textureVert.glsl", "Resources/Shaders/textureFrag.glsl", 3, 0, "vVertex", 1, "vNormal", 2, "vTexture"));
			//Textures 
	Vault::ResourceManager::AddResource("DefaultTexture", new Vault::Texture("Resources/Images/DefaultTexture.jpg"));
	Vault::ResourceManager::AddResource("SkullTexture", new Vault::Texture("Resources/Images/skull_texture.jpg"));
	Vault::ResourceManager::AddResource("EarthTexture", new Vault::Texture("Resources/Images/earthclouds.jpg"));
	Vault::ResourceManager::AddResource("EyeTexture", new Vault::Texture("Resources/Images/eyeball.jpg"));
			//Models
	Vault::ResourceManager::AddResource("SkullModel", new Vault::Model("Resources/Models/skull.obj"));
	Vault::ResourceManager::AddResource("CubeModel", new Vault::Model("Resources/Models/cube.obj"));
	Vault::ResourceManager::AddResource("SphereModel", new Vault::Model("Resources/Models/sphere.obj"));

	//Add scenes to the SceneManager
	Vault::SceneManager::AddScene(new DefaultScene());

	//Other things that will happen here (no particular order)
	//Load configuration files	
	//Add buttons/axes/whatever to the InputManager

	return true;
}

void Game::Destroy(){
}