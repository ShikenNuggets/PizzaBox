#include "Model.h"
using namespace Vault;
Model::Model() : position(Vector3()), rotation(Vector3(0, 1, 0)), angle(0.0f), scale(Vector3()), subMeshes(std::vector<Mesh*>()) {

}

Model::~Model() {
	for (auto m : subMeshes) {
		delete m;
		m = nullptr;
	}

	subMeshes.clear();
	subMeshes.shrink_to_fit();
}

void Model::Render(Camera* camera_, GLuint shader_) {
	for (auto m : subMeshes) {
		m->Render(camera_, shader_, CalculateTransform());

	}
}

void Model::AddMesh(Mesh* mesh_) {
	subMeshes.push_back(mesh_);
}

void Model::SetPosition(Vector3 position_) {
	position = position_;
}

void Model::SetRotation(Vector3 rotation_) {
	rotation = rotation_;
}

void Model::SetAngle(float angle_) {
	angle = angle_;
}
void Model::SetScale(Vector3 scale_) {
	scale = scale_;
}

Vector3 Model::GetPosition() const {
	return position;
}

Vector3 Model::GetRotation() const {
	return rotation;
}

float Model::GetAngle() const {
	return angle;
}

Vector3 Model::GetScale() const {
	return scale;
}

Vault::Matrix4 Model::CalculateTransform() {
	Vault::Matrix4 modelMatrix;
	modelMatrix = Vault::MatrixMath::Translate(modelMatrix, position);
	modelMatrix = Vault::MatrixMath::Rotate(modelMatrix, angle, rotation);
	modelMatrix = Vault::MatrixMath::Scale(modelMatrix, scale);
	return modelMatrix;
}