#include "Renderer.h"
using namespace Vault;

///Requires you to input the screen sizes
Renderer::Renderer(int SCREEN_WIDTH,int SCREEN_HEIGHT) {
	camera = new Camera(Vector3(0.0f, 0.0f, 2.0f), Vector2(SCREEN_WIDTH, SCREEN_HEIGHT));
}
Renderer::~Renderer() {

}
bool Renderer::Initialize() {

	return 0;
}
Camera Renderer::GetCamera() {
	return *camera;
}
void Renderer::Destroy() {

}