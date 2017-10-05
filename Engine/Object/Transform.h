#ifndef TRANSFORM_H
#define TRANSFORM_H

#include "../Math/VaultMath.h"

namespace Vault{
	class Transform{
	public:
		Transform(Vector3 pos_ = Vector3(0.0f, 0.0f, 0.0f), Vector3 rot_ = Vector3(0.0f, 0.0f, 0.0f), Vector3 scale_ = Vector3(1.0f, 1.0f, 1.0f));
		~Transform();

		Matrix4 GetTransformation();

		Vector3 GetPosition();
		void SetPosition(Vector3 position_);
		void SetPosition(float x, float y, float z);

		Vector3 GetRotation();
		void SetRotation(float angle_, Vector3 rotation_);
		void SetRotation(float angle_, float x, float y, float z);

		Vector3 GetScale();
		void SetScale(Vector3 scale_);
		void SetScale(float x, float y, float z);

		Matrix4 InitRotationM();
		Matrix4 InitIdentity();		

		//TODO
		//class GameObject* GetParent();
		//void SetParent(GameObject* temp_);
	private:
		Vector3 rotation;
		Vector3 scale;
		Vector3 position;
		float angle;

		Matrix4 positionMatrix;
		Matrix4 rotationMatrix;
		Matrix4 scaleMatrix;
	};
}

#endif //!TRANSFORM_H