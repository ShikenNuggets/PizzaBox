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

		virtual bool Initialize(AnimModel* model_, Skeleton* skeleton_, Shader* shader_);
		virtual void Destroy();

		virtual void Update(float deltaTime_);
		void BindJointMatrices();

		inline Skeleton* GetSkeleton(){ return skeleton; }
		inline Matrix4 GetJointTransform(size_t jointID_){ return skeletonInstance[jointID_]; }
		void AddClip(const std::string& clipName_);
		void SetShader(Shader* shader_);

	protected:
		bool isInitialized;
		float globalTime;
		Skeleton* skeleton;
		std::vector<Matrix4> skeletonInstance;
		AnimModel* model;
		std::vector<std::string> clipNames;
		std::vector<AnimClip*> clips;
		Shader* shader;
		std::vector<Uniform> jointUniforms;

		virtual void UpdateSkeletonInstance(AnimClip* clip_, float time_);
		Matrix4 GetBlendedTransform(const std::string& joint_, AnimClip* clip1_, AnimClip* clip2_, float clip1Time_, float clip2Time_, float blendFactor);
	};
}

#endif //!ANIMATOR_H