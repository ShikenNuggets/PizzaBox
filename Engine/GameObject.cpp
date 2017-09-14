#include "GameObject.h"

#include <iostream>

using namespace Vault;

GameObject::GameObject() : transform(new Transform()), components(std::vector<Component*>()){
}

GameObject::~GameObject(){
}

bool GameObject::Initialize(){
	for(Component* component : components){
		if(component->Initialize() == false){
			std::cout << "Error: Component could not be initialized!" << std::endl;
			return false;
		}
	}

	return true;
}

void GameObject::Destroy(){
	for(Component* component : components){
		component->Destroy();
		delete component;
		component = nullptr;
	}

	delete transform;
	transform = nullptr;
}

void GameObject::Update(float deltaTime_){
	for(Component* component : components){
		component->Update(deltaTime_);
	}
}