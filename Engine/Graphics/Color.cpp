#include "Color.h"
#include "../Tools/Debug.h"
using namespace Vault;

const Color Red    = Color(255.0f, 0.0f, 0.0f, 1.0f);
const Color Green  = Color(0.0f, 255.0f, 0.0f, 1.0f);
const Color Blue   = Color(0.0f, 0.0f, 255.0f, 1.0f);
const Color Yellow = Color(255.0f, 255.0f, 0.0f, 1.0f);
const Color Orange = Color(255.0f, 128.0f, 0.0f, 1.0f);
const Color Purple = Color(102.0f, 0.0f, 204.0f, 1.0f);
const Color Black  = Color(0.0f, 0.0f, 0.0f, 1.0f);
const Color White  = Color(255.0f, 255.0f, 255.0f, 1.0f);
const Color Brown  = Color(102.0f, 51.0f, 0.0f, 1.0f);
const Color Gray   = Color(128.0f, 128.0f, 128.0f, 1.0f);

Color::Color(const float r_, const float g_, const float b_, const float a_) : r(r_), g(g_), b(b_), a(a_){ }
Color::Color(const Vector3& rgb) : r(rgb.x), g(rgb.y), b(rgb.z), a(1.0f){ }
Color::Color(const Vector4& rgba) :  r(rgba.x), g(rgba.y), b(rgba.z), a(rgba.w){ }


Color::~Color(){
}

Color::operator const float* () const{
	return static_cast<const float*>(&r);
}

Color::operator float* (){
	return static_cast<float*>(&r);
}