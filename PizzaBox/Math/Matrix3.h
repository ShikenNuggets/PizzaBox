#ifndef VAULT_MATH_MATRIX_3_H
#define VAULT_MATH_MATRIX_3_H

#include "Matrix4.h"

namespace PizzaBox{
	struct Euler; //Forward declaration

	//Column Major Order
	//[0][3][6]
	//[1][4][7]
	//[2][5][8]
	class Matrix3{
	public:
		Matrix3();
		Matrix3(const float x1, const float x2, const float x3,
				const float y1, const float y2, const float y3,
				const float z1, const float z2, const float z3);
		explicit Matrix3(const float fillValue);
		Matrix3(const Matrix4& m_);
		~Matrix3();

		Matrix3& operator =(const Matrix4& m_);

		const float operator [](const int i) const; //This allows us to get elements
		float& operator [](const int i); //This allows us to set elements
		
		Matrix3 operator +(const Matrix3& m_) const;
		Matrix3 operator -(const Matrix3& m_) const;
		Matrix3 operator *(const float s) const;
		Matrix3 operator *(const Matrix3& m_) const;
		Matrix3 operator /(const float s) const;
		void operator +=(const Matrix3& m_);
		void operator -=(const Matrix3& m_);
		void operator *=(const float s);
		void operator *=(const Matrix3& m_);
		void operator /=(const float s);

		operator float*();
		operator const float*() const;

		static Matrix3 Identity();
		Matrix3 Transpose() const;
		static Matrix3 Transpose(const Matrix3& m_);
		Matrix3 Inverse() const;
		static Matrix3 Inverse(const Matrix3& m_);

		Euler ToEuler() const;
		static Euler ToEuler(const Matrix3& m_);

	private:
		float m[9];
	};
}

#endif //!VAULT_MATH_MATRIX_3_H