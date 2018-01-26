//Vector3.h
//3D Vector
#ifndef VAULT_MATH_VECTOR_3_H
#define VAULT_MATH_VECTOR_3_H

#include <fmod.h>

#include "Vector2.h"

namespace Vault{
	struct Vector3{
		//Vector components
		float x;
		float y;
		float z;

		explicit Vector3(const float x_ = 0.0f, const float y_ = 0.0f, const float z_ = 0.0f); //Constructor
		~Vector3(); //Destructor

		//Various operator overloads for performing math operations with Vectors
		Vector3 operator -() const;
		Vector3 operator +(const Vector2& v_) const;
		Vector3 operator +(const Vector3& v_) const;
		Vector3 operator -(const Vector2& v_) const;
		Vector3 operator -(const Vector3& v_) const;
		Vector3 operator *(const float s_) const;
		Vector3 operator /(const float s_) const;

		inline friend Vector3 operator *(const float s_, const Vector3& v_){
			return v_ * s_;
		}

		void operator +=(const Vector2& v_);
		void operator +=(const Vector3& v_);
		void operator -=(const Vector2& v_);
		void operator -=(const Vector3& v_);
		void operator *=(const float s_);
		void operator /=(const float s_);

		float Magnitude() const;
		static float Magnitude(const Vector3& v_);
		Vector3 Normalized() const;
		void Normalize();
		static Vector3 Normalized(const Vector3& v_);
		static float Dot(const Vector3& a, const Vector3& b);
		static Vector3 Cross(const Vector3& a, const Vector3& b);

		std::string ToString();

		//Type conversion operators, courtesy of Scott
		operator const float* () const;
		operator float* ();

		//Functions for converting to FMOD Vectors
		FMOD_VECTOR ConvertToFMOD() const;
		static FMOD_VECTOR ConvertToFMOD(Vector3& v_);
	};
}

#endif //!VAULT_MATH_VECTOR_3_H