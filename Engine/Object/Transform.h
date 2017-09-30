#ifndef TRANSFORM_H
#define TRANSFORM_H

#include "../Math/MatrixMath.h"
#include "../Graphics/Camera.h"

namespace Vault {
	class Transform {
	private:
		Vector3 rotation;
		Vector3 scale;
		Vector3 position;
	public:
		Transform(Vector3 pos, Vector3 rot, Vector3 scale);
		~Transform();

		Matrix4 GetTransformation();

		Vector3 GetPosition();
		void SetPosition(Vector3 position_);
		void SetPosition(float x, float y, float z);

		Vector3 GetRotation();
		void SetRotation(Vector3 rotation_);
		void SetRotation(float x, float y, float z);

		Vector3 GetScale();
		void SetScale(Vector3 scale_);
		void SetScale(float x, float y, float z);

		Matrix4 initRotationM();
	};
}

#endif //!TRANSFORM_H