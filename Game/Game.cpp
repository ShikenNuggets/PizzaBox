#include "Game.h"
#include "Scenes\DefaultScene.h"
#include "Scenes\SolarScene.h"

#include <Resource/ResourceManager.h>
#include <Core/SceneManager.h>
#include <Graphics/Model.h>
#include <Graphics/Text/Font.h>
#include <Graphics/Texture.h>
#include <Core/InputManager.h>
#include <Graphics/Shader.h>
#include <Graphics\SkyComponents\SkyFile.h>

using namespace GamePackage;

Game::Game(const std::string name_) : GameInterface(name_){
}

Game::~Game(){
}

bool Game::Initialize(){
	//Add resources to the ResourceManager
	//Shaders
	PizzaBox::ResourceManager::AddResource("DefaultShader", new PizzaBox::Shader("Resources/Shaders/textureVert.glsl", "Resources/Shaders/textureFrag.glsl", 3, 0, "vVertex", 1, "vNormal", 2, "vTexture"));
	PizzaBox::ResourceManager::AddResource("TextShader", new PizzaBox::Shader("Resources/Shaders/fontVert.glsl", "Resources/Shaders/fontFrag.glsl", 1, 0, "vertex"));
	//PizzaBox::ResourceManager::AddResource("DevonShader", new PizzaBox::Shader("Resources/Shaders/DevonVert.glsl", "Resources/Shaders/DevonFrag.glsl", 3, 0, "vVertex", 1, "vNormal", 2, "vTexture")); // this does not work
	PizzaBox::ResourceManager::AddResource("ColorShader", new PizzaBox::Shader("Resources/Shaders/colorVert.glsl", "Resources/Shaders/colorFrag.glsl", 3, 0, "vVertex", 1, "vNormal", 2, "vTexture"));
	PizzaBox::ResourceManager::AddResource("UnlitTextureShader", new PizzaBox::Shader("Resources/Shaders/unlitTextureVert.glsl", "Resources/Shaders/unlitTextureFrag.glsl", 3, 0, "vVertex", 1, "vNormal", 2, "vTexture"));
	PizzaBox::ResourceManager::AddResource("SkyBoxShader", new PizzaBox::Shader("Resources/Shaders/SkyBoxVert.glsl", "Resources/Shaders/SkyBoxFrag.glsl", 1, 0, "Position"));

	//Textures 
	PizzaBox::ResourceManager::AddResource("DefaultTexture", new PizzaBox::Texture("Resources/Images/DefaultTexture.jpg"));
	PizzaBox::ResourceManager::AddResource("SkullTexture", new PizzaBox::Texture("Resources/Images/skull_texture.jpg"));
	PizzaBox::ResourceManager::AddResource("EarthTexture", new PizzaBox::Texture("Resources/Images/earthclouds.jpg"));
	PizzaBox::ResourceManager::AddResource("EyeTexture", new PizzaBox::Texture("Resources/Images/eyeball.jpg"));

	PizzaBox::ResourceManager::AddResource("SunTexture", new PizzaBox::Texture("Resources/Images/Sun.jpg"));
	PizzaBox::ResourceManager::AddResource("MercuryTexture", new PizzaBox::Texture("Resources/Images/Mercury.jpg"));
	PizzaBox::ResourceManager::AddResource("VenusTexture", new PizzaBox::Texture("Resources/Images/Venus.jpg"));
	PizzaBox::ResourceManager::AddResource("MarsTexture", new PizzaBox::Texture("Resources/Images/Mars.jpg"));
	PizzaBox::ResourceManager::AddResource("JupiterTexture", new PizzaBox::Texture("Resources/Images/Jupiter.jpg"));
	PizzaBox::ResourceManager::AddResource("SaturnTexture", new PizzaBox::Texture("Resources/Images/Saturn.jpg"));
	PizzaBox::ResourceManager::AddResource("UranusTexture", new PizzaBox::Texture("Resources/Images/Uranus.jpg"));
	PizzaBox::ResourceManager::AddResource("NeptuneTexture", new PizzaBox::Texture("Resources/Images/Neptune.jpg"));
	
	//skybox file
	PizzaBox::ResourceManager::AddResource("LakeSkybox", new PizzaBox::SkyFile("cupertin-lake"));
	PizzaBox::ResourceManager::AddResource("StarsSkybox", new PizzaBox::SkyFile("starfield"));
	PizzaBox::ResourceManager::AddResource("DarkSkybox", new PizzaBox::SkyFile("darkskies"));

	//Models
	PizzaBox::ResourceManager::AddResource("SkullModel", new PizzaBox::Model("Resources/Models/skull.obj"));
	PizzaBox::ResourceManager::AddResource("CubeModel", new PizzaBox::Model("Resources/Models/cube.obj"));
	PizzaBox::ResourceManager::AddResource("SphereModel", new PizzaBox::Model("Resources/Models/sphere.obj"));

	//Fonts
	PizzaBox::ResourceManager::AddResource("ArialFont", new PizzaBox::Font("Resources/Fonts/arial.ttf"));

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
	//PizzaBox::SceneManager::AddScene(new DefaultScene());
	PizzaBox::SceneManager::AddScene(new SolarScene());

	//Other things that will happen here (no particular order)
	//Load configuration files

	return true;
}

void Game::Destroy(){
}