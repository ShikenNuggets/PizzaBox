#ifndef VAULT_MATH_MATRIX_4_H
#define VAULT_MATH_MATRIX_4_H

#include "Vector4.h"

namespace Vault{
	//Column Major Order
	//[00][04][08][12]
	//[01][05][09][13]
	//[02][06][10][14]
	//[03][07][11][15]
	class Matrix4{
	public:
		Matrix4(const float x1_ = 1.0f, const float x2_ = 0.0f, const float x3_ = 0.0f, const float x4_ = 0.0f,
				const float y1_ = 0.0f, const float y2_ = 1.0f, const float y3_ = 0.0f, const float y4_ = 0.0f,
				const float z1_ = 0.0f, const float z2_ = 0.0f, const float z3_ = 1.0f, const float z4_ = 0.0f,
				const float w1_ = 0.0f, const float w2_ = 0.0f, const float w3_ = 0.0f, const float w4_ = 1.0f);

		explicit Matrix4(const int fillValue_);
		~Matrix4();

		Matrix4 operator +(Matrix4& m_);
		void operator +=(Matrix4& m_);

		const float Matrix4::operator [](const int i_) const; //This allows us to get the element
		float& Matrix4::operator [](const int i_); //This allows us to set the element

		static Matrix4 Identity(){
			return Matrix4(
				1.0f, 0.0f, 0.0f, 0.0f,
				0.0f, 1.0f, 0.0f, 0.0f,
				0.0f, 0.0f, 1.0f, 0.0f,
				0.0f, 0.0f, 0.0f, 1.0f);
		}

		inline const Matrix4 operator*(const Matrix4& n) const{
			//This approach is about 8 nanoseconds faster because of the constructor, ask Scott 
			return Matrix4(
				(m[0 * 4 + 0] * n[0 * 4 + 0]) + (m[1 * 4 + 0] * n[0 * 4 + 1]) + (m[2 * 4 + 0] * n[0 * 4 + 2]) + (m[3 * 4 + 0] * n[0 * 4 + 3]),
				(m[0 * 4 + 1] * n[0 * 4 + 0]) + (m[1 * 4 + 1] * n[0 * 4 + 1]) + (m[2 * 4 + 1] * n[0 * 4 + 2]) + (m[3 * 4 + 1] * n[0 * 4 + 3]),
				(m[0 * 4 + 2] * n[0 * 4 + 0]) + (m[1 * 4 + 2] * n[0 * 4 + 1]) + (m[2 * 4 + 2] * n[0 * 4 + 2]) + (m[3 * 4 + 2] * n[0 * 4 + 3]),
				(m[0 * 4 + 3] * n[0 * 4 + 0]) + (m[1 * 4 + 3] * n[0 * 4 + 1]) + (m[2 * 4 + 3] * n[0 * 4 + 2]) + (m[3 * 4 + 3] * n[0 * 4 + 3]),
				(m[0 * 4 + 0] * n[1 * 4 + 0]) + (m[1 * 4 + 0] * n[1 * 4 + 1]) + (m[2 * 4 + 0] * n[1 * 4 + 2]) + (m[3 * 4 + 0] * n[1 * 4 + 3]),
				(m[0 * 4 + 1] * n[1 * 4 + 0]) + (m[1 * 4 + 1] * n[1 * 4 + 1]) + (m[2 * 4 + 1] * n[1 * 4 + 2]) + (m[3 * 4 + 1] * n[1 * 4 + 3]),
				(m[0 * 4 + 2] * n[1 * 4 + 0]) + (m[1 * 4 + 2] * n[1 * 4 + 1]) + (m[2 * 4 + 2] * n[1 * 4 + 2]) + (m[3 * 4 + 2] * n[1 * 4 + 3]),
				(m[0 * 4 + 3] * n[1 * 4 + 0]) + (m[1 * 4 + 3] * n[1 * 4 + 1]) + (m[2 * 4 + 3] * n[1 * 4 + 2]) + (m[3 * 4 + 3] * n[1 * 4 + 3]),
				(m[0 * 4 + 0] * n[2 * 4 + 0]) + (m[1 * 4 + 0] * n[2 * 4 + 1]) + (m[2 * 4 + 0] * n[2 * 4 + 2]) + (m[3 * 4 + 0] * n[2 * 4 + 3]),
				(m[0 * 4 + 1] * n[2 * 4 + 0]) + (m[1 * 4 + 1] * n[2 * 4 + 1]) + (m[2 * 4 + 1] * n[2 * 4 + 2]) + (m[3 * 4 + 1] * n[2 * 4 + 3]),
				(m[0 * 4 + 2] * n[2 * 4 + 0]) + (m[1 * 4 + 2] * n[2 * 4 + 1]) + (m[2 * 4 + 2] * n[2 * 4 + 2]) + (m[3 * 4 + 2] * n[2 * 4 + 3]),
				(m[0 * 4 + 3] * n[2 * 4 + 0]) + (m[1 * 4 + 3] * n[2 * 4 + 1]) + (m[2 * 4 + 3] * n[2 * 4 + 2]) + (m[3 * 4 + 3] * n[2 * 4 + 3]),
				(m[0 * 4 + 0] * n[3 * 4 + 0]) + (m[1 * 4 + 0] * n[3 * 4 + 1]) + (m[2 * 4 + 0] * n[3 * 4 + 2]) + (m[3 * 4 + 0] * n[3 * 4 + 3]),
				(m[0 * 4 + 1] * n[3 * 4 + 0]) + (m[1 * 4 + 1] * n[3 * 4 + 1]) + (m[2 * 4 + 1] * n[3 * 4 + 2]) + (m[3 * 4 + 1] * n[3 * 4 + 3]),
				(m[0 * 4 + 2] * n[3 * 4 + 0]) + (m[1 * 4 + 2] * n[3 * 4 + 1]) + (m[2 * 4 + 2] * n[3 * 4 + 2]) + (m[3 * 4 + 2] * n[3 * 4 + 3]),
				(m[0 * 4 + 3] * n[3 * 4 + 0]) + (m[1 * 4 + 3] * n[3 * 4 + 1]) + (m[2 * 4 + 3] * n[3 * 4 + 2]) + (m[3 * 4 + 3] * n[3 * 4 + 3]));
		}

		inline  Vector3 operator* (const Vector3& v) const {
			 float x = v.x * m[0] + v.y * m[4] + v.z * m[8]  + 1.0f * m[12];
			 float y = v.x * m[1] + v.y * m[5] + v.z * m[9]  + 1.0f * m[13];
			 float z = v.x * m[2] + v.y * m[6] + v.z * m[10] + 1.0f * m[14];
			 float w = v.x * m[3] + v.y * m[7] + v.z * m[11] + 1.0f * m[15];
			 return Vector3(x, y, z);
		}

		inline Vector4 operator* (const Vector4& v) const{
			float x  =  v.x * m[0] + v.y * m[4] + v.z * m[8]  + v.w * m[12];
			float y  =  v.x * m[1] + v.y * m[5] + v.z * m[9]  + v.w * m[13];
			float z  =  v.x * m[2] + v.y * m[6] + v.z * m[10] + v.w * m[14];
			float w  =  v.x * m[3] + v.y * m[7] + v.z * m[11] + v.w * m[15];
			return Vector4(x,y,z,w);
		}

		/// These allow me convert from type Matrix to const float * without issues
		inline operator float* (){
			return static_cast<float*>(&m[0]);
		}

		inline operator const float* () const{
			return static_cast<const float*>(&m[0]);
		}

	private:
		float m[16];
	};
}

#endif //!VAULT_MATH_MATRIX_4_H