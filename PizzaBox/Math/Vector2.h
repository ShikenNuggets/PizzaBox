//Vector2.h
//2D Vector
#ifndef VECTOR_2_H
#define VECTOR_2_H

#include <iostream>
#include <string>

namespace PizzaBox{
	struct Vector2{
		//Vector components
		float x;
		float y;

		explicit Vector2(const float x_ = 0.0f, const float y_ = 0.0f); //Constructor
		~Vector2(); //Destructor

		//Operator overloads for performing various math operations with Vectors
		Vector2 operator -() const;
		Vector2 operator +(const Vector2& v_) const;
		Vector2 operator -(const Vector2& v_) const;
		Vector2 operator *(const float s_) const;
		friend Vector2 operator *(const float s_, const Vector2& v_);
		Vector2 operator /(const float s_) const;

		inline friend Vector2 operator *(const float s_, const Vector2& v_){
			return v_ * s_;
		}

		void operator +=(const Vector2& v_);
		void operator -=(const Vector2& v_);
		void operator *=(const float s_);
		void operator /=(const float s_);

		float Magnitude() const;
		static float Magnitude(const Vector2& v_);
		Vector2 Normalized() const;
		void Normalize();
		static Vector2 Normalized(const Vector2& v_);
		static float Dot(const Vector2& a, const Vector2& b);

		std::string ToString();

		//Type conversion operators, courtesy of Scott
		operator const float* () const;
		operator float* ();
	};
}

#endif //!VECTOR_2_H