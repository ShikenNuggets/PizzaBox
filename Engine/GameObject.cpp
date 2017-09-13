#include "GameObject.h"

using namespace Vault;

GameObject::GameObject() : components(std::vector<Component*>()){
}

GameObject::~GameObject(){
}

bool GameObject::Initialize(){
	for(Component* component : components){
		component->Initialize();
	}
}

void GameObject::Destroy(){
	for(Component* component : components){
		component->Destroy();
		delete component;
		component == nullptr;
	}
}

void GameObject::Update(float deltaTime_){
	for(Component* component : components){
		component->Update(deltaTime_);
	}
}