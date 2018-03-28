#include "GameObject.h"

#include "../Core/GameManager.h"
#include "../Tools/Debug.h"

using namespace PizzaBox;

GameObject::GameObject() :	transform(new Transform(Vector3(0.0f, 0.0f, 0.0f), Euler(0.0f, 0.0f, 0.0f), Vector3(1.0f, 1.0f, 1.0f))),
							components(std::vector<Component*>()), children(std::vector<GameObject*>()), hasInitialized(false){
}

GameObject::~GameObject(){
}

bool GameObject::Initialize(){
	if(hasInitialized){
		Debug::LogWarning("You tried initializing an object that has already been initialized!", __FILE__, __LINE__);
		return true;
	}

	for(Component* component : components){
		if(component->Initialize(this) == false){
			Debug::LogError("Component could not be initialized!", __FILE__, __LINE__);
			return false;
		}
	}

	for(GameObject* go : children){
		if(go->Initialize() == false){
			Debug::LogError("Child object could not be initialized!", __FILE__, __LINE__);
			return false;
		}
	}

	hasInitialized = true;
	return true;
}

void GameObject::Destroy(){
	for(Component* component : components){
		if(component != nullptr){
			component->Destroy();
			delete component;
			component = nullptr;
		}
	}

	for(GameObject* child : children){
		if(child != nullptr){
			child->Destroy();
			delete child;
			child = nullptr;
		}
	}

	if(transform != nullptr){
		delete transform;
		transform = nullptr;
	}

	components.clear();
	components.shrink_to_fit();
	children.clear();
	children.shrink_to_fit();
}

void GameObject::AddChild(GameObject* child_){
	_ASSERT(child_ != nullptr);

	children.push_back(child_);
	child_->GetTransform()->SetParent(transform);

	if(hasInitialized && child_->Initialize() == false){
		Debug::DisplayFatalErrorMessage("GameObject Error", "Child GameObject failed to initialize!");
		GameManager::Stop();
	}
}

void GameObject::AddComponent(Component* component_){
	_ASSERT(component_ != nullptr);

	components.push_back(component_);

	if(hasInitialized && component_->Initialize(this) == false){
		Debug::DisplayFatalErrorMessage("Component Error", "Component failed to initialize!");
		GameManager::Stop();
	}
}

GameObject* GameObject::GetChild(const unsigned int index){
	_ASSERT(index < children.size());

	return children[index];
}

Transform* GameObject::GetTransform(){
	return transform;
}