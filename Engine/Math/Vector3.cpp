//Vector3.cpp
//Source code for Vector3 class
#include "Vector3.h"
#include "VaultMath.h"
#include <iostream>

#include "../Tools/Debug.h"

//We're in the Vault namespace so it's safe to include this
using namespace Vault;
//Constructor
//Initialize all Vector components
Vector3::Vector3(const float x_, const float y_, const float z_) : x(x_), y(y_), z(z_){}

//Destructor
//The Vector3 class has no pointers so this doesn't need to do anything
Vector3::~Vector3(){}

//Add a this Vector3 to a Vector2 and return the result
Vector3 Vector3::operator +(const Vector2& v_) const{
	return Vector3(x + v_.x, y + v_.y, z);
}

//Add a this Vector3 to another Vector3 and return the result
Vector3 Vector3::operator +(const Vector3& v_) const{
	return Vector3(x + v_.x, y + v_.y, z + v_.z);
}

//Subtract a Vector2 from this Vector3 and return the result
Vector3 Vector3::operator -(const Vector2& v_) const{
	return Vector3(x - v_.x, y - v_.y, z);
}

//Subtract another Vector3 from this Vector3 and return the result
Vector3 Vector3::operator -(const Vector3& v_) const{
	return Vector3(x - v_.x, y - v_.y, z - v_.z);
}

//Multiply this Vector by a scalar and return the result
Vector3 Vector3::operator *(const float s_) const{
	return Vector3(x * s_, y * s_, z * s_);
}

//Divide this Vector by a scalar and return the result
//Modified: 2017-07-03 || Tested: Never
Vector3 Vector3::operator /(const float s_) const{
	if(s_ <= VaultMath::NearZero() && s_ >= -VaultMath::NearZero()){
		Debug::LogWarning("Attempted division by zero or near-zero! Returning a zero vector", __FILE__, __LINE__);
		return Vector3(0.0f, 0.0f, 0.0f);
	}

	return Vector3(x / s_, y / s_, z / s_);
}

//Add a Vector2 to this
void Vector3::operator +=(const Vector2& v_){
	*this = *this + v_;
}

//Add another Vector3 to this
void Vector3::operator +=(const Vector3& v_){
	*this = *this + v_;
}

//Subtract a Vector2 from this
void Vector3::operator -=(const Vector2& v_){
	*this = *this - v_;
}

//Subtract another Vector3 from this
void Vector3::operator -=(const Vector3& v_){
	*this = *this - v_;
}

//Multiply this with a scalar
void Vector3::operator *=(const float s_){
	*this = *this * s_;
}

//Divide this by a scalar
void Vector3::operator /=(const float s_){
	//This doesn't need to check for nearZero because the division operator already does
	//If this is changed to not use the / operator then make sure it checks for nearZero
	*this = *this / s_;
}

Vector3 Vector3::Normalized() const{
	const float magnitude = sqrt((x * x) + (y * y) + (z * z));

	if(magnitude <= VaultMath::NearZero() && magnitude >= -VaultMath::NearZero()){
		Debug::LogWarning("Division by near zero attempted!", __FILE__, __LINE__);
		return Vector3(0.0f, 0.0f, 0.0f);
	}

	return Vector3(x / magnitude, y / magnitude, z / magnitude);
}

void Vector3::Normalize(){
	*this = Normalized();
}

Vector3 Vector3::Normalized(const Vector3& v_){
	return v_.Normalized();
}

Vector3 Vector3::RotateOnX(float angle, Vector3 v_){
	float vCos = cos(VaultMath::ConvertToRadians(angle));
	float vSin = sin(VaultMath::ConvertToRadians(angle));
	v_.y = (v_.y * vCos) - (v_.z * vSin);
	v_.z = (v_.z * vCos) - (v_.y * vSin);
	return v_;
}

Vector3 Vector3::RotateOnY(float angle, Vector3 v_){
	float vCos = cos(VaultMath::ConvertToRadians(angle));
	float vSin = sin(VaultMath::ConvertToRadians(angle));
	v_.x = (v_.x * vCos) - (v_.z * vSin);
	v_.z = (v_.z * vCos) - (v_.x * vSin);
	return v_;
}

Vector3 Vector3::RotateOnZ(float angle, Vector3 v_){
	float vCos = cos(VaultMath::ConvertToRadians(angle));
	float vSin = sin(VaultMath::ConvertToRadians(angle));
	v_.x = (v_.x * vCos) - (v_.y * vSin);
	v_.y = (v_.y * vCos) - (v_.x * vSin);
	return v_;
}

std::string Vector3::ToString() {
	std::string results = std::to_string(x);
	results += ", " + std::to_string(y);
	results += ", " + std::to_string(z);
	return results;
}

Vector3::operator const float* () const{
	return static_cast<const float*>(&x);
}

Vector3::operator float* (){
	return static_cast<float*>(&x);
}

FMOD_VECTOR Vector3::ConvertToFMOD() const{
	return FMOD_VECTOR { x, y, z };
}

FMOD_VECTOR Vector3::ConvertToFMOD(Vector3& v_){
	return FMOD_VECTOR { v_.x, v_.y, v_.z };
}