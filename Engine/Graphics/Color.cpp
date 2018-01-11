#include "Color.h"

using namespace Vault;

Color::Color(const float r_, const float g_, const float b_, const float a_) : r(r_), g(g_), b(b_), a(a_){
}

Color::Color(const Vector3& rgb) : r(rgb.x), g(rgb.y), b(rgb.z), a(1.0f){
}

Color::Color(const Vector4& rgba) :  r(rgba.x), g(rgba.y), b(rgba.z), a(rgba.w){
}

Color::~Color(){
}

Color::operator const float* () const{
	return static_cast<const float*>(&r);
}

Color::operator float* (){
	return static_cast<float*>(&r);
}