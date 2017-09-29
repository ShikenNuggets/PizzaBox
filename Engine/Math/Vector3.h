//Vector3.h
//3D Vector
//Contributors: Carter Rennick
#ifndef VAULT_MATH_VECTOR_3_H
#define VAULT_MATH_VECTOR_3_H

#include "Vector2.h"

namespace Vault{
	struct Vector3{
		//Used with division operators to test for division by zero
		static const float nearZero;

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

		void Normalize();
		Vector3 Normalized() const;
		static Vector3 Normalized(const Vector3& v_);

		///
		/// Type conversion operators 
		///
		inline operator const float* () const {
			return static_cast<const float*>(&x);
		}

		inline operator float* () {
			return static_cast<float*>(&x);
		}
	};
}

#endif //!VAULT_MATH_VECTOR_3_H