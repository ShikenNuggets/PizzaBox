#include "AnimEngine.h"

using namespace PizzaBox;

AnimEngine* AnimEngine::instance = nullptr;

AnimEngine::AnimEngine() : animators(){
}

void AnimEngine::Initialize(){
	_ASSERT(instance == nullptr); //AnimEngine must not already exist
	instance = new AnimEngine();
}

void AnimEngine::Destroy(){
	if(instance != nullptr){
		delete instance;
		instance = nullptr;
	}
}

void AnimEngine::Update(float deltaTime_){
	for(auto animator : instance->animators.Get()){
		animator->Update(deltaTime_);
	}
}

void AnimEngine::RegisterAnimator(Animator* animator_){
	_ASSERT(animator_ != nullptr);
	instance->animators.RegisterComponent(animator_);
}

void AnimEngine::UnregisterAnimator(Animator* animator_){
	_ASSERT(animator_ != nullptr);
	instance->animators.UnregisterComponent(animator_);
}