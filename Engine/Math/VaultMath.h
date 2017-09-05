#ifndef VAULT_MATH_VAULT_MATH_H
#define VAULT_MATH_VAULT_MATH_H

#include "VectorMath.h"
#include "MatrixMath.h"

namespace Vault{
	class VaultMath{
	public:
		static const double PI;

		static inline float ConvertToRadians(float angle_){
			return angle_ * (PI / 180.0f);
		}

		static inline float ConvertToDegrees(float angle_){
			return angle_ * (180.0f / PI);
		}
	};

	const double VaultMath::PI = 3.14159265358979323846264338327950;
}

#endif //!VAULT_VAULT_MATH_H