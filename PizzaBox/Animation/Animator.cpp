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

Animator::Animator() : isInitialized(false), globalTime(0.0f), model(nullptr), skeleton(nullptr), clipNames(), clips(), shader(nullptr){
}

Animator::~Animator(){
}

bool Animator::Initialize(AnimModel* model_, Skeleton* skeleton_, Shader* shader_){
	_ASSERT(model_ != nullptr);
	_ASSERT(skeleton_ != nullptr);
	_ASSERT(shader_ != nullptr);

	model = model_;
	skeleton = skeleton_;
	skeletonInstance = skeleton->CreateInstance();

	SetShader(shader_);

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
	if(skeleton == nullptr || model == nullptr || model->meshList.size() == 0 || clips.size() == 0){
		return;
	}

	globalTime += deltaTime_;
	while(globalTime >= clips[0]->GetLength()){
		globalTime -= clips[0]->GetLength();
	}

	UpdateSkeletonInstance(clips[0], globalTime);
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

void Animator::BindJointMatrices(){
	_ASSERT(jointUniforms.size() == skeletonInstance.size());

	for(unsigned int i = 0; i < skeletonInstance.size(); i++){
		shader->BindMatrix4(jointUniforms[i], skeletonInstance[i]);
	}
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

void Animator::SetShader(Shader* shader_){
	_ASSERT(shader_ != nullptr);

	//We don't own the shader so we don't have to worry about cleaning it up
	shader = shader_;
	
	jointUniforms.clear();
	jointUniforms.reserve(skeletonInstance.size());

	for(unsigned int i = 0; i < skeletonInstance.size(); i++){
		jointUniforms.push_back(Uniform(shader, "bones[" + std::to_string(i) + "]"));
	}

	jointUniforms.shrink_to_fit();
}