#ifndef COLOR_H
#define COLOR_H

#include "../Math/Vector4.h"

namespace Vault{
	struct Color{
		float r, g, b, a;

		Color(const float r_, const float g_, const float b_, const float a_ = 0.0f);
		explicit Color(const Vector3& rgb);
		explicit Color(const Vector4& rgba);
		~Color();
	};
}

#endif // !COLOR_H