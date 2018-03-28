//Vector4.h
//4D Vector
#ifndef VAULT_MATH_VECTOR_4_H
#define VAULT_MATH_VECTOR_4_H

#include "Vector3.h"

namespace PizzaBox{
	struct Vector4{
		//Vector Components
		float x;
		float y;
		float z;
		float w;

		explicit Vector4(const float x_ = 0.0f, const float y_ = 0.0f, const float z_ = 0.0f, const float w_ = 0.0f); //Constructor
		~Vector4(); //Destructor

		//Various operator overloads for performing math operations with Vectors
		Vector4 operator -() const;
		Vector4 operator +(const Vector2& v_) const;
		Vector4 operator +(const Vector3& v_) const;
		Vector4 operator +(const Vector4& v_) const;
		Vector4 operator -(const Vector2& v_) const;
		Vector4 operator -(const Vector3& v_) const;
		Vector4 operator -(const Vector4& v_) const;
		Vector4 operator *(const float s_) const;
		Vector4 operator /(const float s_) const;

		inline friend Vector4 operator *(const float s_, const Vector4& v_){
			return v_ * s_;
		}

		void operator +=(const Vector2& v_);
		void operator +=(const Vector3& v_);
		void operator +=(const Vector4& v_);
		void operator -=(const Vector2& v_);
		void operator -=(const Vector3& v_);
		void operator -=(const Vector4& v_);
		void operator *=(const float s_);
		void operator /=(const float s_);

		float Magnitude() const;
		static float Magnitude(const Vector4& v_);
		Vector4 Normalized() const;
		void Normalize();
		static Vector4 Normalized(const Vector4& v_);
		static float Dot(const Vector4& a, const Vector4& b);

		std::string ToString();

		//Type conversion operators, courtesy of Scott
		inline operator const float* () const;
		inline operator float* ();
	};
}

#endif //!VAULT_MATH_VECTOR_4_H