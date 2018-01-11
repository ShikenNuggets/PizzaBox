#ifndef TRANSFORM_H
#define TRANSFORM_H

#include "../Math/VaultMath.h"

namespace Vault{
	class Transform{
	public:
		Transform(Vector3 pos_ = Vector3(0.0f, 0.0f, 0.0f), Vector3 rot_ = Vector3(0.0f, 0.0f, 0.0f), Vector3 scale_ = Vector3(1.0f, 1.0f, 1.0f));
		Transform(Transform* parent_, Vector3 pos_ = Vector3(0.0f, 0.0f, 0.0f), Vector3 rot_ = Vector3(0.0f, 0.0f, 0.0f), Vector3 scale_ = Vector3(1.0f, 1.0f, 1.0f));
		~Transform();

		static const Vector3 worldForward;
		static const Vector3 worldUp;
		static const Vector3 worldRight;

		Matrix4 GetTransformation();

		Vector3 GlobalPosition();
		Vector3 GlobalRotation();
		Vector3 GlobalScale();

		Transform* GetParent();
		Vector3 GetPosition();
		Vector3 GetRotation();
		Vector3 GetScale();

		Vector3 GetForward();
		Vector3 GetUp();
		Vector3 GetRight();
		
		void SetParent(Transform* parent_);
		void SetPosition(const Vector3& position_);
		void SetPosition(const float x, const float y, const float z);
		void SetRotation(const Vector3& rotation_);
		void SetRotation(const float x, const float y, const float z);
		void SetScale(const Vector3& scale_);
		void SetScale(const float x, const float y, const float z);

		void SetForward(const Vector3& position_);
		void SetForward(const float x, const float y, const float z);
		void SetUp(const Vector3& position_);
		void SetUp(const float x, const float y, const float z);
		void SetRight(const Vector3& position_);
		void SetRight(const float x, const float y, const float z);

	private:
		Transform* parent;

		Vector3 localPosition;
		Vector3 localRotation;
		Vector3 localScale;

		Vector3 forward;
		Vector3 up;
		Vector3 right;

		void CalculateDirectionVectors();
	};
}

#endif //!TRANSFORM_H