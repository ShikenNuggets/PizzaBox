#include "AnimClip.h"

#include "../Graphics/ModelLoader.h"
#include "../Tools/Debug.h"

using namespace PizzaBox;

AnimClip::AnimClip(const std::string& filePath_) : Resource(filePath_), length(0.0f), posKeys(), rotKeys(), scaleKeys(){
}

AnimClip::~AnimClip(){
}

bool AnimClip::Load(){
	if(ModelLoader::LoadAnimClips(fileName, *this) == false){
		Debug::LogError("Could not load animation clip " + fileName + "!");
		return false;
	}

	return true;
}

void AnimClip::Unload(){
	posKeys.clear();
	rotKeys.clear();
	scaleKeys.clear();
}

void AnimClip::AddPosKey(std::string name_, const PosKeyFrame& keyFrame_){
	if(posKeys.find(name_) == posKeys.end()){
		posKeys[name_] = std::vector<PosKeyFrame>{ keyFrame_ };
	}else{
		posKeys[name_].push_back(keyFrame_);
	}
}

void AnimClip::AddRotKey(std::string name_, const RotKeyFrame& keyFrame_){
	if(rotKeys.find(name_) == rotKeys.end()){
		rotKeys[name_] = std::vector<RotKeyFrame>{ keyFrame_ };
	}else{
		rotKeys[name_].push_back(keyFrame_);
	}
}

void AnimClip::AddScaleKey(std::string name_, const ScaleKeyFrame& keyFrame_){
	if(scaleKeys.find(name_) == scaleKeys.end()){
		scaleKeys[name_] = std::vector<ScaleKeyFrame>{ keyFrame_ };
	}else{
		scaleKeys[name_].push_back(keyFrame_);
	}
}

bool AnimClip::HasKeysForJoint(std::string name_){
	return	(posKeys.find(name_) != posKeys.end()) || 
			(rotKeys.find(name_) != rotKeys.end()) || 
			(scaleKeys.find(name_) != scaleKeys.end());
}

Matrix4 AnimClip::GetTransformAtTime(std::string name_, float time_){
	Debug::StartProfiling("AnimClip - GetTransformAtTime");

	Matrix4 m = Matrix4::Identity();
	m *= Matrix4::Translate(GetTranslateAtTime(name_, time_));
	m *= GetRotateAtTime(name_, time_).ToMatrix4();
	m *= Matrix4::Scale(GetScaleAtTime(name_, time_));

	Debug::EndProfiling("AnimClip - GetTransformAtTime");

	return m;
}

unsigned int AnimClip::FindPositionKey(std::string jointName_, float time){
	_ASSERT(posKeys.find(jointName_) != posKeys.end());

	if(time > length / 2.0f){
		return BackSearch<PosKeyFrame>(posKeys[jointName_], time);
	}else{
		return ForwardSearch<PosKeyFrame>(posKeys[jointName_], time);
	}
}

unsigned int AnimClip::FindRotationKey(std::string jointName_, float time){
	_ASSERT(rotKeys.find(jointName_) != rotKeys.end());

	if(time > length / 2.0f){
		return BackSearch<RotKeyFrame>(rotKeys[jointName_], time);
	}else{
		return ForwardSearch<RotKeyFrame>(rotKeys[jointName_], time);
	}
}

unsigned int AnimClip::FindScaleKey(std::string jointName_, float time){
	_ASSERT(scaleKeys.find(jointName_) != scaleKeys.end());

	if(time > length / 2.0f){
		return BackSearch<ScaleKeyFrame>(scaleKeys[jointName_], time);
	}else{
		return ForwardSearch<ScaleKeyFrame>(scaleKeys[jointName_], time);
	}
}

Vector3 AnimClip::GetTranslateAtTime(std::string name_, float time_){
	if(posKeys.find(name_) == posKeys.end() || posKeys[name_].size() == 0){
		return Vector3(0.0f, 0.0f, 0.0f);
	} else if(posKeys[name_].size() == 1 || time_ <= 0.0f){
		return posKeys[name_].front().value;
	} else if(time_ >= posKeys[name_].back().time){
		return posKeys[name_].back().value;
	}

	unsigned int keyIndex = FindPositionKey(name_, time_);

	_ASSERT(keyIndex < posKeys[name_].size());

	if(keyIndex == posKeys[name_].size() - 1){
		return posKeys[name_][keyIndex].value;
	}

	const PosKeyFrame* prevKey = &posKeys[name_][keyIndex];
	const PosKeyFrame* nextKey = &posKeys[name_][keyIndex + 1];
	_ASSERT(prevKey != nullptr && nextKey != nullptr);

	return CalculateTranslation(prevKey, nextKey, time_);
}

Quaternion AnimClip::GetRotateAtTime(std::string name_, float time_){
	if(rotKeys.find(name_) == rotKeys.end() || rotKeys[name_].size() == 0){
		return Quaternion(1.0f, 0.0f, 0.0f, 0.0f);
	}else if(rotKeys[name_].size() == 1 || time_ <= 0.0f){
		return rotKeys[name_].front().value;
	}else if(time_ >= rotKeys[name_].back().time){
		return rotKeys[name_].back().value;
	}

	unsigned int keyIndex = FindRotationKey(name_, time_);

	_ASSERT(keyIndex < rotKeys[name_].size());

	if(keyIndex == rotKeys[name_].size() - 1){
		return rotKeys[name_][keyIndex].value;
	}

	const RotKeyFrame* prevKey = &rotKeys[name_][keyIndex];
	const RotKeyFrame* nextKey = &rotKeys[name_][keyIndex + 1];
	_ASSERT(prevKey != nullptr && nextKey != nullptr);

	return CalculateRotation(prevKey, nextKey, time_);
}

Vector3 AnimClip::GetScaleAtTime(std::string name_, float time_){
	if(scaleKeys.find(name_) == scaleKeys.end() || scaleKeys[name_].size() == 0){
		return Vector3(1.0f, 1.0f, 1.0f);
	}else if(scaleKeys[name_].size() == 1 || time_ <= 0.0f){
		return scaleKeys[name_].front().value;
	}else if(time_ >= scaleKeys[name_].back().time){
		return scaleKeys[name_].back().value;
	}

	unsigned int keyIndex = FindRotationKey(name_, time_);

	_ASSERT(keyIndex < scaleKeys[name_].size());

	if(keyIndex == scaleKeys[name_].size() - 1){
		return scaleKeys[name_][keyIndex].value;
	}

	const ScaleKeyFrame* prevKey = &scaleKeys[name_][keyIndex];
	const ScaleKeyFrame* nextKey = &scaleKeys[name_][keyIndex + 1];
	_ASSERT(prevKey != nullptr && nextKey != nullptr);

	return CalculateScale(prevKey, nextKey, time_);
}

Vector3 AnimClip::CalculateTranslation(const PosKeyFrame* prevKey_, const PosKeyFrame* nextKey_, float time_){
	_ASSERT(prevKey_ != nullptr && nextKey_ != nullptr);

	float DeltaTime = nextKey_->time - prevKey_->time;
	float Factor = (time_ - prevKey_->time) / DeltaTime;
	_ASSERT(Factor >= 0.0f && Factor <= 1.0f);

	const Vector3& Start = prevKey_->value;
	const Vector3& End = nextKey_->value;
	Vector3 Delta = End - Start;
	return Start + Factor * Delta;
}

Quaternion AnimClip::CalculateRotation(const RotKeyFrame* prevKey_, const RotKeyFrame* nextKey_, float time_){
	_ASSERT(prevKey_ != nullptr && nextKey_ != nullptr);

	float DeltaTime = (float)(nextKey_->time - prevKey_->time);
	float Factor = (time_ - (float)prevKey_->time) / DeltaTime;
	_ASSERT(Factor >= 0.0f && Factor <= 1.0f);

	const Quaternion& StartRotationQ = prevKey_->value;
	const Quaternion& EndRotationQ = nextKey_->value;
	return Quaternion::Lerp(StartRotationQ, EndRotationQ, Factor);
}

Vector3 AnimClip::CalculateScale(const ScaleKeyFrame* prevKey_, const ScaleKeyFrame* nextKey_, float time_){
	_ASSERT(prevKey_ != nullptr && nextKey_ != nullptr);

	float DeltaTime = (float)(nextKey_->time - prevKey_->time);
	float Factor = (time_ - (float)prevKey_->time) / DeltaTime;
	_ASSERT(Factor >= 0.0f && Factor <= 1.0f);

	const Vector3& Start = prevKey_->value;
	const Vector3& End = nextKey_->value;
	Vector3 Delta = End - Start;
	return Start + Factor * Delta;
}