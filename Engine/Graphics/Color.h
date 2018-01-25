#ifndef COLOR_H
#define COLOR_H

#include "../Math/Vector4.h"

namespace Vault{

	struct Color{
		enum Colour {
			Red,
			Green,
			Blue,
			Yellow,
			Orange,
			Purple,
			Black,
			White,
			Brown,
			Gray,
		};
		float r, g, b, a;

		Color(const float r_, const float g_, const float b_, const float a_ = 1.0f);
		explicit Color(const Vector3& rgb);
		explicit Color(const Vector4& rgba);
		Color(Colour prefab);
		~Color();

		//Type conversion operators, courtesy of Scott
		operator const float* () const;
		operator float* ();

		
	};
}

#endif // !COLOR_H