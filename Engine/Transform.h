#ifndef TRANSFORM_H
#define TRANSFORM_H

#include "Math/VaultMath.h"
#include "Graphics\Camera.h"

namespace Vault{
	class Transform{
	private:
		Vector3 rotation;
		Vector3 scale;
		Vector3 translation;
	public:
		Transform(Vector3 pos_ = Vector3(0.0f, 0.0f, 0.0f), Vector3 rot_ = Vector3(0.0f, 0.0f, 0.0f),
			Vector3 scale_ = Vector3(1.0f, 1.0f, 1.0f)) : position(pos_), rotation(rot_), scale(scale_){};
		~Transform(){}

		Vector3 position;
		
		
		Matrix4 GetTransformation();

		Vector3 GetTranslation();
		void SetTranslation(Vector3 translation_);
		void SetTranslation(float x, float y, float z);

		Vector3 GetRotation();
		void SetRotation(Vector3 rotation_);
		void SetRotation(float x, float y, float z );

		Vector3 GetScale();
		void SetScale(Vector3 scale_);
		void SetScale(float x, float y, float z);
	};
}

#endif //!TRANSFORM_H