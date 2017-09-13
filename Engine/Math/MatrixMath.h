#ifndef VAULT_MATH_MATRIX_MATH_H
#define VAULT_MATH_MATRIX_MATH_H

#include "Matrix4.h"
#include "Vector3.h"

namespace Vault{
	class MatrixMath{
	public:
		static Matrix4 Translate(const Matrix4& m_, const Vector3& v_);
		static Matrix4 Rotate(const Matrix4& m_, const float angle_, const Vector3& v_);
		static Matrix4 Scale(const Matrix4& m_, const Vector3& v_);

		static Matrix4 lookAt(float eyeX, float eyeY, float eyeZ, float atX, float atY, float atZ, float upX, float upY, float upZ);
		static Matrix4 lookAt(const Vector3& eye, const Vector3& at, const Vector3& up);

		static Matrix4 Orthographic(float left_, float right_, float bottom_, float top_);
		static Matrix4 Orthographic(float left_, float right_, float bottom_, float top_, float near_, float far_);

		static Matrix4 Perspective(float fov_, float aspect_, float nearPlane_, float farPlane_);
	};
}

#endif //!VAULT_MATH_MATRIX_MATH_H