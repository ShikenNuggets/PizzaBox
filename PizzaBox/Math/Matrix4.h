#ifndef VAULT_MATH_MATRIX_4_H
#define VAULT_MATH_MATRIX_4_H

#include "Vector4.h"

namespace PizzaBox{
	struct Euler; //Forward declaration

	//Column Major Order
	//[00][04][08][12]
	//[01][05][09][13]
	//[02][06][10][14]
	//[03][07][11][15]
	class Matrix4{
	public:
		Matrix4();
		Matrix4(const float x1, const float x2, const float x3, const float x4,
				const float y1, const float y2, const float y3, const float y4,
				const float z1, const float z2, const float z3, const float z4,
				const float w1, const float w2, const float w3, const float w4);
		explicit Matrix4(const float fillValue);
		~Matrix4();

		const float operator [](const int i) const; //This allows us to get elements
		float& operator [](const int i); //This allows us to set elements

		Matrix4 operator +(const Matrix4& m_) const;
		Matrix4 operator -(const Matrix4& m_) const;
		Matrix4 operator *(const float s) const;
		Matrix4 operator *(const Matrix4& m_) const;
		Vector3 operator *(const Vector3& v) const;
		Vector4 operator *(const Vector4& v) const;
		Matrix4 operator /(const float s) const;
		void operator +=(const Matrix4& m_);
		void operator -=(const Matrix4& m_);
		void operator *=(const float s);
		void operator *=(const Matrix4& m_);
		void operator /=(const float s);

		operator float*();
		operator const float*() const;

		static Matrix4 Identity();
		Matrix4 Transpose() const;
		static Matrix4 Transpose(const Matrix4& m_);
		Matrix4 Inverse() const;
		static Matrix4 Inverse(const Matrix4& m_);

		Euler ToEuler() const;
		Euler ToEuler(const Matrix4& m_);

	private:
		float m[16];
	};
}

#endif //!VAULT_MATH_MATRIX_4_H