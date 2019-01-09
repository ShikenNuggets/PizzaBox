#include "RayManager.h"

#include "../Graphics/Camera.h"
#include "../Graphics/Shader.h"
#include "../Resource/ResourceManager.h" 

using namespace PizzaBox;

RayManager::RayManager() : vao(), vbo(GL_ARRAY_BUFFER) {
	projectionMatrixID = nullptr;
	viewMatrixID = nullptr; 
	colorID = nullptr;
	rayShader = nullptr;
	 
}
 
RayManager::~RayManager() {

}

bool RayManager::Initialize() {
	// Gets Shader for drawing raycast
	rayShader = ResourceManager::LoadResource<Shader>(rayShaderName);
	if (rayShader == nullptr) {
		Debug::LogError(rayShaderName + " could not be loaded!", __FILE__, __LINE__);
		return false;
	}

	projectionMatrixID = new Uniform(rayShader, "projectionMatrix");
	viewMatrixID = new Uniform(rayShader, "viewMatrix");
	colorID = new Uniform(rayShader, "modelMatrix");

	return true;
}

void RayManager::Destroy() {
	if (projectionMatrixID != nullptr) {
		delete projectionMatrixID;
		projectionMatrixID = nullptr;
	} 
	if (viewMatrixID != nullptr) {
		delete viewMatrixID;
		viewMatrixID = nullptr;
	} 
	if (colorID != nullptr) {
		delete colorID;
		colorID = nullptr;
	}
	if (rayShader != nullptr) {
		ResourceManager::UnloadResource(rayShaderName);
		rayShader = nullptr;
	}
}

void RayManager::Render(Camera* cam) {
	vao.Bind();
	vbo.Bind();
	//vbo.SetBufferData(2, &vertices[0], GL_DYNAMIC_DRAW);

	//vao.SetupVertexAttribute(0, 3, sizeof(Vertex), (GLvoid*)(0)); 

	vbo.Unbind();
	vao.Unbind();

	rayShader->Use();
	for (RayCastRender ray : rays) {
		rayShader->BindMatrix4(projectionMatrixID->id, cam->GetProjectionMatrix());
		rayShader->BindMatrix4(viewMatrixID->id, cam->GetViewMatrix());
		rayShader->BindColor(colorID->id, ray.rayColor);
	}
	rays.clear();
	rays.shrink_to_fit();
}
void RayManager::AddRay(RayCastRender ray_) {
	rays.push_back(ray_);
}
