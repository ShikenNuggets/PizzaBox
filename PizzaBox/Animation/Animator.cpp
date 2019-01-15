#include "Animator.h"

#include "AnimEngine.h"
#include "../Core/GameManager.h"
#include "../Graphics/Color.h"
#include "../Graphics/ModelLoader.h"
#include "../Graphics/RenderEngine.h"
#include "../Math/Matrix.h"
#include "../Resource/ResourceManager.h"
#include "../Tools/Debug.h"
#include "../Tools/Random.h"

using namespace PizzaBox;

Animator::Animator() : isInitialized(false), globalTime(0.0f), model(nullptr), skeleton(nullptr), clipNames(), clips(), transitions(), currentTransition(nullptr), transitionStartTime(0.0f), currentClip(0){
}

Animator::~Animator(){
}

bool Animator::Initialize(AnimModel* model_, Skeleton* skeleton_){
	_ASSERT(model_ != nullptr);
	_ASSERT(skeleton_ != nullptr);

	model = model_;
	skeleton = skeleton_;
	skeletonInstance = skeleton->CreateInstance();

	for(const auto& name : clipNames){
		AnimClip* temp = ResourceManager::LoadResource<AnimClip>(name);
		if(temp == nullptr){
			return false;
		}

		clips.push_back(temp);
	}

	AnimEngine::RegisterAnimator(this);

	isInitialized = true;
	return true;
}

void Animator::Destroy(){
	isInitialized = false;
	AnimEngine::UnregisterAnimator(this);

	for(auto& name : clipNames){
		ResourceManager::UnloadResource(name);
	}

	if(skeleton != nullptr){
		delete skeleton;
		skeleton = nullptr;
	}
}

void Animator::Update(float deltaTime_){
	globalTime += deltaTime_;

	if(skeleton == nullptr || model == nullptr || model->meshList.size() == 0 || clips.size() <= currentClip){
		return;
	}

	if(currentTransition == nullptr){
		while(globalTime >= clips[currentClip]->GetLength()){
			globalTime -= clips[currentClip]->GetLength();
		}

		UpdateSkeletonInstance(clips[currentClip], globalTime);
	}else{
		float blendFactor = (globalTime - transitionStartTime) / currentTransition->GetDuration();

		UpdateSkeletonInstance(clips[GetClipID(currentTransition->GetStartClip())], clips[GetClipID(currentTransition->GetEndClip())], globalTime, globalTime - transitionStartTime, blendFactor);

		if(blendFactor >= 1.0f){
			globalTime = currentTransition->GetDuration();
			currentClip = GetClipID(currentTransition->GetEndClip());
			delete currentTransition;
			currentTransition = nullptr;
		}
	}
}

void Animator::UpdateSkeletonInstance(AnimClip* clip_, float time_){
	std::vector<Matrix4> globalTransforms;

	for(unsigned int i = 0; i < skeletonInstance.size(); i++){
		Matrix4 transform = clip_->GetTransformAtTime(skeleton->GetJoint(i).name, time_);

		int parentID = skeleton->GetJoint(i).parentID;
		Matrix4 parentTransform = Matrix4::Identity();
		if(parentID >= 0){
			parentTransform = globalTransforms[parentID];
		}
		
		Matrix4 globalTransform = parentTransform * transform;
		globalTransforms.push_back(globalTransform);
		skeletonInstance[i] = model->meshList[0]->GlobalInverse() * globalTransform * skeleton->GetJoint(i).inverseBindPose;
	}
}

void Animator::UpdateSkeletonInstance(AnimClip* clipA_, AnimClip* clipB_, float timeA_, float timeB_, float blendFactor_){
	while(timeA_ > clipA_->GetLength()){
		timeA_ -= clipA_->GetLength();
	}

	while(timeB_ > clipB_->GetLength()){
		timeB_ -= clipB_->GetLength();
	}

	std::vector<PizzaBox::Matrix4> globalTransforms;

	for(unsigned int i = 0; i < skeletonInstance.size(); i++){
		PizzaBox::Matrix4 transform = GetBlendedTransform(skeleton->GetJoint(i).name, clipA_, clipB_, timeA_, timeB_, blendFactor_);

		int parentID = skeleton->GetJoint(i).parentID;
		PizzaBox::Matrix4 parentTransform = PizzaBox::Matrix4::Identity();
		if(parentID >= 0){
			parentTransform = globalTransforms[parentID];
		}

		PizzaBox::Matrix4 globalTransform = parentTransform * transform;
		globalTransforms.push_back(globalTransform);
		skeletonInstance[i] = model->meshList[0]->GlobalInverse() * globalTransform * skeleton->GetJoint(i).inverseBindPose;
	}
}

Matrix4 Animator::GetBlendedTransform(const std::string& joint_, AnimClip* clip1_, AnimClip* clip2_, float clip1Time_, float clip2Time_, float blendFactor){
	Vector3 clip1Translate = clip1_->GetTranslateAtTime(joint_, clip1Time_);
	Quaternion clip1Rotate = clip1_->GetRotateAtTime(joint_, clip1Time_);
	Vector3 clip1Scale = clip1_->GetScaleAtTime(joint_, clip1Time_);

	Vector3 clip2Translate = clip2_->GetTranslateAtTime(joint_, clip2Time_);
	Quaternion clip2Rotate = clip2_->GetRotateAtTime(joint_, clip2Time_);
	Vector3 clip2Scale = clip2_->GetScaleAtTime(joint_, clip2Time_);

	Vector3 finalTranslate = Vector3::Lerp(clip1Translate, clip2Translate, blendFactor);
	Quaternion finalRotate = Quaternion::Lerp(clip1Rotate, clip2Rotate, blendFactor);
	Vector3 finalScale = Vector3::Lerp(clip1Scale, clip2Scale, blendFactor);

	Matrix4 finalTransform = Matrix4::Identity();
	finalTransform *= Matrix4::Translate(finalTranslate);
	finalTransform *= finalRotate.ToMatrix4();
	finalTransform *= Matrix4::Scale(finalScale);

	return finalTransform;
}

void Animator::AddClip(const std::string& clipName_){
	clipNames.push_back(clipName_);
	if(isInitialized){
		AnimClip* temp = ResourceManager::LoadResource<AnimClip>(clipName_);
		if(temp == nullptr){
			throw std::exception("Could not load AnimClip");
		}

		clips.push_back(temp);
	}
}

void Animator::AddTransition(const Transition& transition_){
	if(std::find(clipNames.begin(), clipNames.end(), transition_.GetStartClip()) == clipNames.end()){
		Debug::LogError("Attempted to create transition for nonexistent clip " + transition_.GetStartClip() + "!", __FILE__, __LINE__);
		throw std::exception("Invalid Animation Transition!");
	}

	if(std::find(clipNames.begin(), clipNames.end(), transition_.GetEndClip()) == clipNames.end()){
		Debug::LogError("Attempted to create transition for nonexistent clip " + transition_.GetEndClip() + "!", __FILE__, __LINE__);
		throw std::exception("Invalid Animation Transition!");
	}

	transitions.push_back(transition_);
}

void Animator::BeginTransition(const std::string& transitionName_){
	for(const auto& t : transitions){
		if(t.GetName() == transitionName_){
			if(currentTransition != nullptr){
				delete currentTransition;
				currentTransition = nullptr;
			}

			currentTransition = new Transition(t);
			transitionStartTime = globalTime;
		}
	}
}

unsigned int Animator::GetClipID(const std::string& clipName_){
	for(unsigned int i = 0; i < clipNames.size(); i++){
		if(clipNames[i] == clipName_){
			return i;
		}
	}

	Debug::LogError("Invalid Clip Name!", __FILE__, __LINE__);
	throw std::exception("Invalid Animation Clip!");
}