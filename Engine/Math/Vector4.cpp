//Vector4.cpp
//Source code for Vector4
#include "Vector4.h"
#include "VaultMath.h"

//We're in the Vault namespace
using namespace Vault;

//Constructor
//Initialize all Vector components
//Modified: 2017-07-03 || Tested: Never
Vector4::Vector4(const float x_, const float y_, const float z_, const float w_) : x(x_), y(y_), z(z_), w(w_){}

//Destructor
//This class has no pointers so this doesn't need to do anything
//Modified: 2017-07-03 || Tested: Never
Vector4::~Vector4(){}

//Add a Vector2 to this and return the result
//Modified: 2017-07-03 || Tested: Never
Vector4 Vector4::operator +(const Vector2& v_) const{
	return Vector4(x + v_.x, y + v_.y, z, w);
}

//Add a Vector3 to this and return the result
//Modified: 2017-07-03 || Tested: Never
Vector4 Vector4::operator +(const Vector3& v_) const{
	return Vector4(x + v_.x, y + v_.y, z + v_.z, w);
}

//Add another Vector4 to this and return the result
//Modified: 2017-07-03 || Tested: Never
Vector4 Vector4::operator +(const Vector4& v_) const{
	return Vector4(x + v_.x, y + v_.y, z + v_.z, w + v_.w);
}

//Subtract a Vector2 from this and return the result
//Modified: 2017-07-03 || Tested: Never
Vector4 Vector4::operator -(const Vector2& v_) const{
	return Vector4(x - v_.x, y - v_.y, z, w);
}

//Subtract a Vector3 from this and return the result
//Modified: 2017-07-03 || Tested: Never
Vector4 Vector4::operator -(const Vector3& v_) const{
	return Vector4(x - v_.x, y - v_.y, z - v_.z, w);
}

//Subtract another Vector4 from this and return the result
//Modified: 2017-07-03 || Tested: Never
Vector4 Vector4::operator -(const Vector4& v_) const{
	return Vector4(x - v_.x, y - v_.y, z - v_.z, w - v_.w);
}

//Multiply this by a scalar and return the result
//Modified: 2017-07-03 || Tested: Never
Vector4 Vector4::operator *(const float s_) const{
	return Vector4(x * s_, y * s_, z * s_, w * s_);
}

//Divide this by a scalar and return the result
//Modified: 2017-07-03 || Tested: Never
Vector4 Vector4::operator /(const float s_) const{
	if(s_ <= VaultMath::nearZero() || s_ >= -VaultMath::nearZero()){
		std::cout << "Warning: Attempted division by zero or near-zero! Returning original Vector3" << std::endl;
		return *this;
	}

	return Vector4(x / s_, y / s_, z / s_, w / s_);
}

//Add a Vector2 to this
//Modified: 2017-07-03 || Tested: Never
void Vector4::operator +=(const Vector2& v_){
	*this = *this + v_;
}

//Add a Vector3 to this
//Modified: 2017-07-03 || Tested: Never
void Vector4::operator +=(const Vector3& v_){
	*this = *this + v_;
}

//Add another Vector4 to this
//Modified: 2017-07-03 || Tested: Never
void Vector4::operator +=(const Vector4& v_){
	*this = *this + v_;
}

//Subtract a Vector2 from this
//Modified: 2017-07-03 || Tested: Never
void Vector4::operator -=(const Vector2& v_){
	*this = *this - v_;
}

//Subtract a Vector3 from this
//Modified: 2017-07-03 || Tested: Never
void Vector4::operator -=(const Vector3& v_){
	*this = *this - v_;
}

//Subtract another Vector4 from this
//Modified: 2017-07-03 || Tested: Never
void Vector4::operator -=(const Vector4& v_){
	*this = *this - v_;
}

//Multiply a scalar by this
//Modified: 2017-07-03 || Tested: Never
void Vector4::operator *=(const float s_){
	*this = *this * s_;
}

//Divide a scalar by this
//Modified: 2017-07-03 || Tested: Never
void Vector4::operator /=(const float s_){
	//This doesn't need to check for nearZero because the division operator already does
	//If this is changed to not use the division operator then make sure it checks for nearZero
	*this = *this * s_;
}

void Vector4::Normalize(){
	const float magnitude = sqrt((x * x) + (y * y) + (z * z) + (w * w));

	if(magnitude < VaultMath::nearZero() && magnitude > VaultMath::nearZero()){
		std::cout << "Error: Division by near zero attempted!" << std::endl;
		return;
	}

	x /= magnitude;
	y /= magnitude;
	z /= magnitude;
	w /= magnitude;
}

Vector4 Vector4::Normalized() const{
	const float magnitude = sqrt((x * x) + (y * y) + (z * z) + (w * w));

	if(magnitude < VaultMath::nearZero() && magnitude > VaultMath::nearZero()){
		std::cout << "Error: Division by near zero attempted!" << std::endl;
		return *this;
	}

	return Vector4(x / magnitude, y / magnitude, z / magnitude, w / magnitude);
}

Vector4 Vector4::Normalized(const Vector4& v_){
	const float magnitude = sqrt((v_.x * v_.x) + (v_.y * v_.y) + (v_.z * v_.z) + (v_.w * v_.w));

	if(magnitude < VaultMath::nearZero() && magnitude > VaultMath::nearZero()){
		std::cout << "Error: Division by near zero attempted!" << std::endl;
		return v_;
	}

	return Vector4(v_.x / magnitude, v_.y / magnitude, v_.z / magnitude);
}
std::string Vector4::ToString() {
	std::string results = std::to_string(x);
	results + ", " + std::to_string(y);
	results + ", " + std::to_string(z);
	results + ", " + std::to_string(w);
	return results;
}

Vector4::operator const float* () const{
	return static_cast<const float*>(&x);
}

Vector4::operator float* (){
	return static_cast<float*>(&x);
}