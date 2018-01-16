#ifndef VAULT_MATH_MATRIX_MATH_H
#define VAULT_MATH_MATRIX_MATH_H

#include "Matrix4.h"
#include "Vector3.h"
#include "Matrix3.h"
#include "Euler.h"

namespace Vault{
	class MatrixMath{
	public:
		static Matrix4 Translate(const Vector3& v_);
		static Matrix4 Rotate(const float angle_, const Vector3& v_);
		static Matrix4 Scale(const Vector3& v_);

		static Matrix4 LookAt(float eyeX, float eyeY, float eyeZ, float atX, float atY, float atZ, float upX, float upY, float upZ);
		static Matrix4 LookAt(const Vector3& eye, const Vector3& at, const Vector3& up);

		static Matrix4 Orthographic(const float left_, const float right_, const float bottom_, const float top_);
		static Matrix4 Orthographic(const float left_, const float right_, const float bottom_, const float top_, const float near_, const float far_);

		static Matrix4 Perspective(const float fov_, const float aspect_, const float nearPlane_, const float farPlane_);

		static Matrix4 Transpose(const Matrix4& m);
		static Matrix4 Inverse(const Matrix4& m);

		static Matrix4 ViewportNDC(const int w, const int h);

		static Matrix3 EulerToMatrix3(const Euler& v_);
		static Matrix4 EulerToMatrix4(const Euler& v_);
		static Euler Matrix3ToEuler(const Matrix3& m_);
		static Euler Matrix4ToEuler(const Matrix4& m_);
	private:
		MatrixMath() = delete;
		MatrixMath(const MatrixMath&) = delete;
		MatrixMath(MatrixMath&&) = delete;
		MatrixMath& operator=(const MatrixMath&) = delete;
		MatrixMath& operator=(MatrixMath&&) = delete;
		~MatrixMath() = delete;
	};
}

#endif //!VAULT_MATH_MATRIX_MATH_H