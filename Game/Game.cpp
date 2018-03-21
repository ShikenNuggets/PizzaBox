#include "Game.h"
#include "DefaultScene.h"

#include "../Engine/Resource/ResourceManager.h"
#include "../Engine/Core/SceneManager.h"
#include "../Engine/Graphics/Model.h"
#include "../Engine/Graphics/Text/Font.h"
#include "../Engine/Graphics/Texture.h"
#include "../Engine/Core/InputManager.h"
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
	Vault::ResourceManager::AddResource("TextShader", new Vault::Shader("Resources/Shaders/fontVert.glsl", "Resources/Shaders/fontFrag.glsl", 1, 0, "vertex"));
	
	//Textures 
	Vault::ResourceManager::AddResource("DefaultTexture", new Vault::Texture("Resources/Images/DefaultTexture.jpg"));
	Vault::ResourceManager::AddResource("SkullTexture", new Vault::Texture("Resources/Images/skull_texture.jpg"));
	Vault::ResourceManager::AddResource("EarthTexture", new Vault::Texture("Resources/Images/earthclouds.jpg"));
	Vault::ResourceManager::AddResource("EyeTexture", new Vault::Texture("Resources/Images/eyeball.jpg"));
	
	//Models
	Vault::ResourceManager::AddResource("SkullModel", new Vault::Model("Resources/Models/skull.obj"));
	Vault::ResourceManager::AddResource("CubeModel", new Vault::Model("Resources/Models/cube.obj"));
	Vault::ResourceManager::AddResource("SphereModel", new Vault::Model("Resources/Models/sphere.obj"));

	//Fonts
	Vault::ResourceManager::AddResource("ArialFont", new Vault::Font("Resources/Fonts/arial.ttf"));

	//Inputs
	Vault::Axis* horizontal = new Vault::Axis();
	horizontal->SetKeyInput(SDLK_d, SDLK_a);
	horizontal->SetGamepadAxis(0, 0);
	Vault::InputManager::AddAxis("Horizontal", horizontal);

	Vault::Axis* vertical = new Vault::Axis();
	vertical->SetKeyInput(SDLK_x, SDLK_z);
	vertical->SetGamepadPad(0, Vault::Axis::AxisType::Y);
	Vault::InputManager::AddAxis("Vertical", vertical);

	Vault::Axis* depthMove = new Vault::Axis();
	depthMove->SetKeyInput(SDLK_s, SDLK_w);
	depthMove->SetGamepadAxis(0, 1);
	Vault::InputManager::AddAxis("Depth", depthMove);

	Vault::Axis* scale = new Vault::Axis();
	scale->SetKeyInput(SDLK_h, SDLK_j);
	scale->SetGamepadPad(0, Vault::Axis::AxisType::X);
	Vault::InputManager::AddAxis("Scale", scale);

	Vault::Axis* rotateX = new Vault::Axis();
	rotateX->SetKeyInput(SDLK_k, SDLK_l);
	rotateX->SetGamepadAxis(0, 4);
	Vault::InputManager::AddAxis("RotateX", rotateX);

	Vault::Axis* rotateY = new Vault::Axis();
	rotateY->SetKeyInput(SDLK_q, SDLK_e);
	rotateY->SetGamepadAxis(0, 3);
	Vault::InputManager::AddAxis("RotateY", rotateY);

	Vault::Axis* rotateZ = new Vault::Axis();
	rotateZ->SetKeyInput(SDLK_m, SDLK_n);
	Vault::InputManager::AddAxis("RotateZ", rotateZ);

	Vault::Button* resetPos = new Vault::Button();
	resetPos->SetKeyInput(SDLK_o);
	resetPos->SetGamepadInput(0, 0);
	Vault::InputManager::AddButton("ResetPos", resetPos);

	Vault::Button* resetRot = new Vault::Button();
	resetRot->SetKeyInput(SDLK_p);
	resetRot->SetGamepadInput(0, 1);
	Vault::InputManager::AddButton("ResetRot", resetRot);

	Vault::Button* resetScale = new Vault::Button();
	resetScale->SetKeyInput(SDLK_i);
	resetScale->SetGamepadInput(0, 2);
	Vault::InputManager::AddButton("ResetScale", resetScale);

	Vault::Button* print = new Vault::Button();
	print->SetKeyInput(SDLK_f);
	print->SetGamepadInput(0, 3);
	Vault::InputManager::AddButton("Print", print);

	Vault::Button* Die = new Vault::Button();
	Die->SetKeyInput(SDLK_ESCAPE);
	Die->SetGamepadInput(0, 7);
	Vault::InputManager::AddButton("Exit", Die);

	//Add scenes to the SceneManager
	Vault::SceneManager::AddScene(new DefaultScene());

	//Other things that will happen here (no particular order)
	//Load configuration files

	return true;
}

void Game::Destroy(){
}