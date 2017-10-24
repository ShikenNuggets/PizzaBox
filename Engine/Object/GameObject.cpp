#include "GameObject.h"

#include "../Core/GameManager.h"
#include "../Tools/Debug.h"

using namespace Vault;

GameObject::GameObject() : transform(new Transform(Vector3(), Vector3(), Vector3(1.0f, 1.0f, 1.0f))), components(std::vector<Component*>()), children(std::vector<GameObject*>()), hasInitialized(false){
}

GameObject::~GameObject(){
}

void GameObject::AddChild(GameObject* child_){
	children.push_back(child_);

	if(hasInitialized && child_->Initialize() == false){
		Debug::DisplayFatalErrorMessage("GameObject Error", "Child GameObject failed to initialize!");
		GameManager::Stop();
	}
}

GameObject* GameObject::GetChild(int index){
	return children[index];
}

void GameObject::AddComponent(Component* component_){
	components.push_back(component_);

	if(hasInitialized && component_->Initialize(this) == false){
		Debug::DisplayFatalErrorMessage("Component Error", "Component failed to initialize!");
		GameManager::Stop();
	}
}

bool GameObject::Initialize(){
	if(hasInitialized){
		return true;
	}

	for(Component* component : components){
		if(component->Initialize(this) == false){
			Debug::LogError("Component could not be initialized!");
			return false;
		}
	}

	for(GameObject* go : children){
		if(go->Initialize() == false){
			Debug::LogError("Child object could not be initialized!");
			return false;
		}
	}

	hasInitialized = true;
	return true;
}

void GameObject::Destroy(){
	for(Component* component : components){
		component->Destroy();
		delete component;
		component = nullptr;
	}

	for(GameObject* child : children){
		child->Destroy();
		delete child;
		child = nullptr;
	}

	if(transform != nullptr){
		delete transform;
		transform = nullptr;
	}
}

Transform* GameObject::GetTransform(){
	return transform;
}