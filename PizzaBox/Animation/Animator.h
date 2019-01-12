#ifndef ANIMATOR_H
#define ANIMATOR_H

#include "AnimClip.h"
#include "AnimModel.h"
#include "Skeleton.h"
#include "../Graphics/Shader.h"

namespace PizzaBox{
	class Animator{
	public:
		Animator();
		virtual ~Animator();

		virtual bool Initialize(AnimModel* model_, Skeleton* skeleton_);
		virtual void Destroy();

		virtual void Update(float deltaTime_);
		void BindJointMatrices(Shader* shader_);

		void AddClip(const std::string& clipName_);

	protected:
		bool isInitialized;
		float globalTime;
		Skeleton* skeleton;
		std::vector<Matrix4> skeletonInstance;
		AnimModel* model;
		std::vector<std::string> clipNames;
		std::vector<AnimClip*> clips;

		virtual void UpdateSkeletonInstance(AnimClip* clip_, float time_);
	};
}

#endif //!ANIMATOR_H