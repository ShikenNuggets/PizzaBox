#ifndef VECTOR_MATH_H
#define VECTOR_MATH_H

#include "Vector4.h"

namespace Vault{
	class VectorMath{
	private:
		VectorMath() = delete;
		VectorMath(const VectorMath&) = delete;
		VectorMath(VectorMath&&) = delete;
		VectorMath& operator=(const VectorMath&) = delete;
		VectorMath& operator=(VectorMath&&) = delete;
		~VectorMath() = delete;
	};
}

#endif //!VECTOR_MATH_H