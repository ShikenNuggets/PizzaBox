//Vector2.cpp
//Source code for Vector2 class
#include "Vector2.h"

#include "VaultMath.h"
#include "../Tools/Debug.h"

using namespace PizzaBox;
//Constructor
//Initialize the vector components
Vector2::Vector2(const float x_, const float y_) : x(x_), y(y_){}

//Destructor
//This class has no pointers so this doesn't need to do anything
Vector2::~Vector2(){}

Vector2 Vector2::operator -() const{
	return Vector2(-x, -y);
}

//Add this Vector2 to another Vector2 and return the result
Vector2 Vector2::operator +(const Vector2& v_) const{
	return Vector2(x + v_.x, y + v_.y);
}

//Subtract another Vector2 from this Vector2 and return the result
Vector2 Vector2::operator -(const Vector2& v_) const{
	return Vector2(x - v_.x, y - v_.y);
}

//Multiply a Vector2 by a scalar and return the result
Vector2 Vector2::operator *(const float s_) const{
	return Vector2(x * s_, y * s_);
}

//Divide a Vector2 by a scalar and return the result
Vector2 Vector2::operator /(const float s_) const{
	if(s_ <= VaultMath::NearZero() && s_ >= -VaultMath::NearZero()){
		Debug::LogWarning("Attempted division by zero or near-zero! Returning a zero vector", __FILE__, __LINE__);
		return Vector2(0.0f, 0.0f);
	}

	return Vector2(x / s_, y / s_);
}

//Add another Vector2 to this Vector2
void Vector2::operator +=(const Vector2& v_){
	*this = *this + v_;
}

//Subtract another Vector2 from this Vector2
void Vector2::operator -=(const Vector2& v_){
	*this = *this - v_;
}

//Multiply this Vector2 by a scalar
void Vector2::operator *=(const float s_){
	*this = *this * s_;
}

//Divide this Vector2 by a scalar
void Vector2::operator /=(const float s_){
	//This doesn't need to check for nearZero because the division operator already does
	//If this is changed to not use the / operator then make sure it checks for nearZero
	*this = *this / s_;
}

float Vector2::Magnitude() const{
	return sqrt((x * x) + (y * y));
}

float Vector2::Magnitude(const Vector2& v){
	return v.Magnitude();
}

Vector2 Vector2::Normalized() const{
	const float magnitude = Magnitude();

	if(VaultMath::NearZero(magnitude)){
		Debug::LogWarning("Division by near zero attempted!", __FILE__, __LINE__);
		return Vector2(0.0f, 0.0f);
	}

	return Vector2(x / magnitude, y / magnitude);
}

void Vector2::Normalize(){
	*this = Normalized();
}

Vector2 Vector2::Normalized(const Vector2& v_){
	return v_.Normalized();
}

float Vector2::Dot(const Vector2& a, const Vector2& b){
	return (a.x * b.x) + (a.y * b.y);
}

std::string Vector2::ToString() {
	std::string result = std::to_string(x);
	result += ", " + std::to_string(y);
	return result;
}

Vector2::operator const float* () const{
	return static_cast<const float*>(&x);
}

Vector2::operator float* (){
	return static_cast<float*>(&x);
}