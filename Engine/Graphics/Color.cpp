#include "Color.h"

using namespace Vault;

Color::Color(const float r_, const float g_, const float b_, const float a_) : r(r_), g(g_), b(b_), a(a_){
}

Color::Color(const Vector3& rgb) : r(rgb.x), g(rgb.y), b(rgb.z), a(1.0f){
}

Color::Color(const Vector4& rgba) :  r(rgba.x), g(rgba.y), b(rgba.z), a(rgba.w){
}
Color::Color(Colour prefab) {
	if (prefab == Colour::Red) {
		r = 255.0f; g = 0.0f; b = 0.0f; a = 1.0f;
	}
	if (prefab == Colour::Green) {
		r = 0.0f; g = 255.0f; b = 0.0f; a = 1.0f;
	}
	if (prefab == Colour::Blue) {
		r = 0.0f; g = 0.0f; b = 255.0f; a = 1.0f;
	}
	if (prefab == Colour::Yellow) {
		r = 255.0f; g = 255.0f; b = 0.0f; a = 1.0f;
	}
	if (prefab == Colour::Orange) {
		r = 255.0f; g = 128.0f; b = 0.0f; a = 1.0f;
	}
	if (prefab == Colour::Purple) {
		r = 102.0f; g = 0.0f; b = 204.0f; a = 1.0f;
	}
	if (prefab == Colour::Black) {
		r = 0.0f; g = 0.0f; b = 0.0f; a = 1.0f;
	}
	if (prefab == Colour::White) {
		r = 255.0f; g = 255.0f; b = 255.0f; a = 1.0f;
	}
	if (prefab == Colour::Brown) {
		r = 102.0f; g = 51.0f; b = 0.0f; a = 1.0f;
	}
	if (prefab == Colour::Gray) {
		r = 128.0f; g = 128.0f; b = 128.0f; a = 1.0f;
	}
}
Color::~Color(){
}

Color::operator const float* () const{
	return static_cast<const float*>(&r);
}

Color::operator float* (){
	return static_cast<float*>(&r);
}