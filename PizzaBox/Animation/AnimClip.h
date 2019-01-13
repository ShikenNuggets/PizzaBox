#ifndef ANIM_CLIP_H
#define ANIM_CLIP_H

#include <map>
#include <vector>

#include "KeyFrame.h"
#include "../Math/Quaternion.h"
#include "../Math/Vector.h"
#include "../Resource/Resource.h"

namespace PizzaBox{
	using PosKeyFrame = KeyFrame<Vector3>;
	using RotKeyFrame = KeyFrame<Quaternion>;
	using ScaleKeyFrame = KeyFrame<Vector3>;

	class AnimClip : public Resource{
	public:
		AnimClip(const std::string& filePath_);
		virtual ~AnimClip() override;

		virtual bool Load() override;
		virtual void Unload() override;

		inline float GetLength() const{ return length; }
		inline void SetLength(float length_){ length = length_; }
		void AddPosKey(std::string name_, const PosKeyFrame& keyFrame_);
		void AddRotKey(std::string name_, const RotKeyFrame& keyFrame_);
		void AddScaleKey(std::string name_, const ScaleKeyFrame& keyFrame_);

		bool HasKeysForJoint(std::string name_);
		Matrix4 GetTransformAtTime(std::string jointName_, float time_);

		Vector3 GetTranslateAtTime(std::string jointName_, float time_);
		Quaternion GetRotateAtTime(std::string jointName_, float time_);
		Vector3 GetScaleAtTime(std::string jointName_, float time_);

	private:
		float length;
		std::map<std::string, std::vector<PosKeyFrame>> posKeys;
		std::map<std::string, std::vector<RotKeyFrame>> rotKeys;
		std::map<std::string, std::vector<ScaleKeyFrame>> scaleKeys;

		size_t FindPositionKey(std::string jointName_, float time);
		size_t FindRotationKey(std::string jointName_, float time);
		size_t FindScaleKey(std::string jointName_, float time);

		Vector3 CalculateTranslation(const PosKeyFrame* prevKey_, const PosKeyFrame* nextKey_, float time_);
		Quaternion CalculateRotation(const RotKeyFrame* prevKey_, const RotKeyFrame* nextKey_, float time_);
		Vector3 CalculateScale(const ScaleKeyFrame* prevKey_, const ScaleKeyFrame* nextKey_, float time_);

		template <class T>
		size_t ForwardSearch(const std::vector<T>& keyFrames_, float time_){
			for(size_t i = 0; i < keyFrames_.size() - 1; i++){
				if(time_ < keyFrames_[i + 1].time){
					return i;
				}
			}

			return static_cast<unsigned int>(keyFrames_.size() - 2);
		}

		template <class T>
		size_t BackSearch(const std::vector<T>& keyFrames_, float time_){
			for(size_t i = keyFrames_.size() - 1; i > 0; i--){
				if(time_ > keyFrames_[i - 1].time){
					return i - 1;
				}
			}

			return 0;
		}
	};
}

#endif //!ANIM_CLIP_H