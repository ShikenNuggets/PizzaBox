#include "MeshRender.h"

using namespace Vault;

MeshRender::MeshRender(Mesh mesh_ ,Material material_) {
	mesh = mesh_;
	material = material_;
}

MeshRender::~MeshRender(){}

bool MeshRender::Initialize(){
	return true;
}

void MeshRender::Destroy(){
}

void MeshRender::Input(Transform* transform){
}

void MeshRender::Update(Transform* transform){
}
<<<<<<< HEAD
void MeshRender::Render(Transform* transform, Shader* shader) {
	shader->Bind();
	//shader->UpdateUniforms(transform->GetTransformation(), material);
=======

void MeshRender::Render(Transform* transform, Shader shader){
	shader.Bind();
	//shader.UpdateUniforms(transform.GetTransformation(), material);
>>>>>>> 48fee56357b3c66e716c922cb111f273eb9a73f9
	mesh.Draw();
}