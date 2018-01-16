#ifndef EULER_H
#define EULER_H

#include "Vector3.h"

namespace Vault{
	struct Euler{
		float x, y, z;

		explicit Euler(const float x_ = 0.0f, const float y_ = 0.0f, const float z_ = 0.0f);
		explicit Euler(const Vector3& v);
		~Euler();

		Euler operator +(const Euler& e) const;
		Euler operator *(const float f) const;

		void operator +=(const Euler& e);
		void operator *=(const float f);

		std::string ToString();
	};
}

#endif //!EULER_H