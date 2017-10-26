//Vector2.h
//2D Vector
#ifndef VAULT_MATH_VECTOR_2_H
#define VAULT_MATH_VECTOR_2_H

#include <iostream>
#include <string>

namespace Vault{
	struct Vector2{
		//Used with division operators to test for division by zero
		static const float nearZero;

		//Vector components
		float x;
		float y;

		Vector2(const float x_ = 0.0f, const float y_ = 0.0f); //Constructor
		~Vector2(); //Destructor

		//Operator overloads for performing various math operations with Vectors
		Vector2 operator +(const Vector2& v_) const;
		Vector2 operator -(const Vector2& v_) const;
		Vector2 operator *(const float s_) const;
		Vector2 operator /(const float s_) const;

		void operator +=(const Vector2& v_);
		void operator -=(const Vector2& v_);
		void operator *=(const float s_);
		void operator /=(const float s_);

		void Normalize();
		Vector2 Normalized() const;
		static Vector2 Normalized(const Vector2& v_);

		std::string ToString();

		//Type conversion operators - courtesy of Scott
		inline operator const float* () const;
		inline operator float* ();
	};
}

#endif //!VAULT_MATH_VECTOR_2_H