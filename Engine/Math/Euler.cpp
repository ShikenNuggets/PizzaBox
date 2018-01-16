#include "Euler.h"

using namespace Vault;

Euler::Euler(const float x_, const float y_, const float z_) : x(x_), y(y_), z(z_){
}

Euler::Euler(const Vector3& v) : x(v.x), y(v.y), z(v.z){
}

Euler::~Euler(){
}

Euler Euler::operator +(const Euler& e) const{
	return Euler(x + e.x, y + e.y, z + e.z);
}

Euler Euler::operator *(const float f) const{
	return Euler(x * f, y * f, z * f);
}

void Euler::operator +=(const Euler& e){
	*this = *this + e;
}

void Euler::operator *=(const float f){
	*this = *this * f;
}

std::string Euler::ToString(){
	return std::string(std::to_string(x) + ", " + std::to_string(y) + ", " + std::to_string(z));
}