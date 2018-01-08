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

		Vector3(const float x_ = 0.0f, const float y_ = 0.0f, const float z_ = 0.0f); //Constructor
		~Vector3(); //Destructor

		//Various operator overloads for performing math operations with Vectors
		Vector3 operator +(const Vector2& v_) const;
		Vector3 operator +(const Vector3& v_) const;
		Vector3 operator -(const Vector2& v_) const;
		Vector3 operator -(const Vector3& v_) const;
		Vector3 operator *(const float s_) const;
		Vector3 operator /(const float s_) const;

		void operator +=(const Vector2& v_);
		void operator +=(const Vector3& v_);
		void operator -=(const Vector2& v_);
		void operator -=(const Vector3& v_);
		void operator *=(const float s_);
		void operator /=(const float s_);

		Vector3 Normalized() const;
		void Normalize();
		static Vector3 Normalized(const Vector3& v_);

		std::string ToString();

		static Vector3 RotateOnX(float angle, Vector3 v_);
		static Vector3 RotateOnY(float angle, Vector3 v_);
		static Vector3 RotateOnZ(float angle, Vector3 v_);

		//Type conversion operators, courtesy of Scott
		operator const float* () const;
		operator float* ();

		//Functions for converting to FMOD Vectors
		FMOD_VECTOR ConvertToFMOD() const;
		static FMOD_VECTOR ConvertToFMOD(Vector3& v_);
	};
}

#endif //!VAULT_MATH_VECTOR_3_H