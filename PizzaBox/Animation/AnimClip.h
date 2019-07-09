#ifndef ANIM_CLIP_H
#define ANIM_CLIP_H

#include <map>
#include <vector>

#include "Math/Quaternion.h"
#include "Math/Vector.h"
#include "Resource/Resource.h"
#include "Tools/CDList.h"

namespace PizzaBox{
	template <class T>
	struct KeyFrame{
		KeyFrame(float time_, const T& value_) : time(time_), value(value_){}

		float time;
		T value;
	};

	using PosKeyFrame = KeyFrame<Vector3>;
	using RotKeyFrame = KeyFrame<Quaternion>;
	using ScaleKeyFrame = KeyFrame<Vector3>;

	using PosNode = CDList<PosKeyFrame>::Node;
	using RotNode = CDList<RotKeyFrame>::Node;
	using ScaleNode = CDList<ScaleKeyFrame>::Node;

	class AnimClip : public Resource{
	public:
		explicit AnimClip(const std::string& filePath_);
		virtual ~AnimClip() override;

		virtual bool Load() override;
		virtual void Unload() override;

		inline float GetLength() const{ return length; }
		inline void SetLength(float length_){ length = length_; }
		void AddPosKey(const std::string& name_, const PosKeyFrame& keyFrame_);
		void AddRotKey(const std::string& name_, const RotKeyFrame& keyFrame_);
		void AddScaleKey(const std::string& name_, const ScaleKeyFrame& keyFrame_);

		bool HasKeysForJoint(const std::string& name_) const;
		Matrix4 GetTransformAtTime(const std::string& jointName_, float time_, PosNode* pNode_, RotNode* rNode_, ScaleNode* sNode_) const;

		Vector3 GetTranslateAtTime(const std::string& jointName_, float time_, PosNode* node_) const;
		Quaternion GetRotateAtTime(const std::string& jointName_, float time_, RotNode* node_) const;
		Vector3 GetScaleAtTime(const std::string& jointName_, float time_, ScaleNode* node_) const;

	private:
		float length;
		std::map<std::string, CDList<PosKeyFrame>> posKeys;
		std::map<std::string, CDList<RotKeyFrame>> rotKeys;
		std::map<std::string, CDList<ScaleKeyFrame>> scaleKeys;

		CDList<PosKeyFrame>::Node* FindPositionKey(const std::string& jointName_, float time, PosNode* node_) const;
		CDList<RotKeyFrame>::Node* FindRotationKey(const std::string& jointName_, float time, RotNode* node_) const;
		CDList<ScaleKeyFrame>::Node* FindScaleKey(const std::string& jointName_, float time, ScaleNode* node_) const;

		Vector3 CalculateTranslation(const PosKeyFrame& prevKey_, const PosKeyFrame& nextKey_, float time_) const;
		Quaternion CalculateRotation(const RotKeyFrame& prevKey_, const RotKeyFrame& nextKey_, float time_) const;
		Vector3 CalculateScale(const ScaleKeyFrame& prevKey_, const ScaleKeyFrame& nextKey_, float time_) const;

		template <class T>
		typename CDList<T>::Node* ForwardSearch(const CDList<T>& keyFrames_, float time_, typename CDList<T>::Node* node_) const{
			CDList<T>::Node* curNode = node_;
			if(curNode == nullptr){
				curNode = keyFrames_.Front();
			}

			do{
				if(time_ < curNode->value.time){
					return curNode;
				}
				curNode = curNode->next;
			}while(curNode != nullptr && curNode != node_);

			//for(size_t i = 0; i < keyFrames_.Size() - 1; i++){
			//	if(time_ < keyFrames_[i + 1].time){
			//		return i;
			//	}
			//}

			return nullptr;
		}

		/*template <class T>
		size_t BackSearch(const CDList<T>& keyFrames_, float time_) const{
			for(size_t i = keyFrames_.size() - 1; i > 0; i--){
				if(time_ > keyFrames_[i - 1].time){
					return i - 1;
				}
			}

			return 0;
		}*/
	};
}

#endif //!ANIM_CLIP_H