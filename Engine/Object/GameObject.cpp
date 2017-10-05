#include "GameObject.h"
//#include "../Graphics/Shader.h"
#include <iostream>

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
	//for(Component* component : components){
	//	if(component->Initialize() == false){
	//		std::cout << "Error: Component could not be initialized!" << std::endl;
	//		return false;
	//	}
	//}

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

void GameObject::Input() {
	//for (Component* component : components) {
	//	component->Input(transform);
	//}
	//for (GameObject* Child : childrens) {
	//	Child->Input();
	//}
}

void GameObject::Render(Shader* shader) {
	//for (Component* component : components) {
	//	component->Render(transform, shader );
	//}
	//for (GameObject* Child : childrens) {
	//	Child->Render(shader);
	//}
}

void GameObject::Update(float deltaTime_){
	//for (Component* component : components) {
	//	component->Update(transform, deltaTime_);
	//}
	//for(GameObject* Child : childrens){
	//	Child->Update(deltaTime_);
	//}
}

Transform* GameObject::GetTransform() {
	return transform;
}