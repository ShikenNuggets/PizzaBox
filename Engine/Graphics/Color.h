#ifndef COLOR_H
#define COLOR_H

#include "../Math/Vector4.h"

namespace Vault{

	struct Color{
		static const Color Red;
		static const Color Green;
		static const Color Blue;
		static const Color Yellow;
		static const Color Orange;
		static const Color Purple;
		static const Color Black;
		static const Color White;
		static const Color Brown;
		static const Color Gray;

		float r, g, b, a;

		Color(const float r_, const float g_, const float b_, const float a_ = 1.0f);
		explicit Color(const Vector3& rgb);
		explicit Color(const Vector4& rgba);
		~Color();

		//Type conversion operators, courtesy of Scott
		operator const float* () const;
		operator float* ();

		
	};
}

#endif // !COLOR_H