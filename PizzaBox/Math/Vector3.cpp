//Vector3.cpp
//Source code for Vector3 class
#include "Vector.h"
#include "Math.h"
#include <iostream>

#include "../Tools/Debug.h"
#include "Plane.h"
#include "Sphere.h"

//We're in the PizzaBox namespace so it's safe to include this
using namespace PizzaBox;
//Constructor
//Initialize all Vector components
Vector3::Vector3(const float x_, const float y_, const float z_) : x(x_), y(y_), z(z_){}

//Destructor
//The Vector3 class has no pointers so this doesn't need to do anything
Vector3::~Vector3(){}

Vector3 Vector3::operator -() const{
	return Vector3(-x, -y, -z);
}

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
	if(s_ <= Math::NearZero() && s_ >= -Math::NearZero()){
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

bool PizzaBox::Vector3::operator==(const Vector3 & v_){
	bool xIs, yIs, zIs;
	xIs = Math::NearZero(x - v_.x, 0.001f);
	yIs = Math::NearZero(y - v_.y, 0.001f);
	zIs = Math::NearZero(z - v_.z, 0.001f);
	return xIs && yIs && zIs;
}

Vector3 Vector3::TripleCross(const Vector3 b, const Vector3 c) {
	Vector3 a = Vector3(x, y, z);
	Vector3 temp1 = b * (Dot(a, c));
	Vector3 temp2 = c * (Dot(a, b));
	return temp1-temp2;
}
float Vector3::Magnitude() const{
	return sqrt((x * x) + (y * y) + (z * z));
}

float Vector3::Magnitude(const Vector3& v_){
	return v_.Magnitude();
}

Vector3 Vector3::Normalized() const{
	const float magnitude = Magnitude();

	if(Math::NearZero(magnitude)){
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

Vector3 Vector3::Rotate(const Vector3& n, const float theta, const Vector3& v){
	return v * cos(theta) + Vector3::Dot(v, n) * n * (1.0f - cos(theta)) + Vector3::Cross(n, v) * sin(theta);
}

Vector3 Vector3::Reflect(const Vector3& v, const Vector3& n){
	return ((2.0f * Vector3::Dot(v, n)) * n - v);
}

Vector3 Vector3::Reflect(const Vector3& v, const Plane& n){
	return ((2.0f * Vector3::Dot(v, n.point)) * n.point - v);
}

float Vector3::Distance(const Vector3& a, const Vector3& b){
	return Vector3::Magnitude(a - b);
}

float Vector3::Distance(const Vector3& v, const Plane& p){
	return Vector3::Dot(v, p.point) - p.d;
}

float Vector3::Distance(const Sphere& s, const Plane& p){
	return Distance(s.point, p.point) - s.radius;
}

std::string Vector3::ToString() {
	std::string results = std::to_string(x);
	results += ", " + std::to_string(y);
	results += ", " + std::to_string(z);
	return results;
}

float Vector3::Dot(const Vector3& a, const Vector3& b){
	return(a.x * b.x + a.y * b.y + a.z * b.z);
}

Vector3 Vector3::Cross(const Vector3& a, const Vector3& b){
	return Vector3(	a.y * b.z - a.z * b.y,
					a.z * b.x - a.x * b.z,
					a.x * b.y - a.y * b.x);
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