#include "GameObject.h"

#include "../Graphics/Shader.h"

using namespace Vault;

GameObject::GameObject() : transform(new Transform(Vector3(), Vector3(), Vector3(1.0f, 1.0f, 1.0f))), 
components(std::vector<Component*>()), childrens(std::vector<GameObject*>()){}

GameObject::~GameObject(){
}

void GameObject::AddChild(GameObject* child_) {
	childrens.push_back(child_);
}

GameObject* GameObject::GetChild(int index) {
	return childrens[index];
}

void GameObject::AddComponent(Component* component_) {
	components.push_back(component_);
	component_->Initialize(this);
}

bool GameObject::Initialize(){

	return true;
}

void GameObject::Destroy(){
	for(Component* component : components){
		component->Destroy();
		delete component;
		component = nullptr;
	}
	for (GameObject* Child : childrens) {
		Child->Destroy();
		delete Child;
		Child = nullptr;
	}
	delete transform;
	transform = nullptr;
}


Transform* GameObject::GetTransform() {
	return transform;
}