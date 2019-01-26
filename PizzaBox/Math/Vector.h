#ifndef VECTOR_H
#define VECTOR_H

#include <iostream>
#include <string>

#include <assimp/vector3.h>
#include <fmod.h>

namespace PizzaBox{
	struct Vector2;
	struct Vector3;
	struct Vector4;
	struct Plane;
	struct Sphere;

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

		inline static Vector2 Zero(){ return Vector2(0.0f, 0.0f); }
	};

	struct Vector3{
		//Vector components
		float x;
		float y;
		float z;

		explicit Vector3(const float x_ = 0.0f, const float y_ = 0.0f, const float z_ = 0.0f); //Constructor
		explicit Vector3(const aiVector3D& v_);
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
		static Vector3 Lerp(const Vector3& a_, const Vector3& b_, float t_);

		static Vector3 Rotate(const Vector3& n, const float theta, const Vector3& v);
		//Reflect off a normal  
		static Vector3 Reflect(const Vector3& v, const Vector3 &p);
		//Reflect a normalized direction Vec3 off a plane 
		static Vector3 Reflect(const Vector3& v, const Plane& p);
		//Get the distance between two Vec3s 
		static float Distance(const Vector3& a, const Vector3& b);
		//Get the distance between a point (Vec3) and a plane 
		static float Distance(const Vector3& v, const Plane& p);
		//Get the distance between a sphere and a plane
		static float Distance(const Sphere& s, const Plane& p);

		std::string ToString();

		//Type conversion operators, courtesy of Scott
		operator const float* () const;
		operator float* ();

		//Functions for converting to FMOD Vectors
		FMOD_VECTOR ConvertToFMOD() const;
		static FMOD_VECTOR ConvertToFMOD(Vector3& v_);

		inline static Vector3 Zero(){ return Vector3(0.0f, 0.0f, 0.0f); }
	};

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

		inline static Vector4 Zero(){ return Vector4(0.0f, 0.0f, 0.0f, 0.0f); }
	};
}

#endif //!VECTOR_H