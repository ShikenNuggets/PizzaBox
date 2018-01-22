#ifndef VAULT_MATH_H
#define VAULT_MATH_H

#include "VectorMath.h"
#include "MatrixMath.h"
#include "../Tools/Debug.h"

namespace Vault{
	class VaultMath{
	public:
		static inline float ConvertToRadians(const float angle_){
			return angle_ * static_cast<float>((PI() / 180.0L));
		}

		static inline float ConvertToDegrees(const float angle_){
			return angle_ * static_cast<float>((180.0L / PI()));
		}

		inline static float Dot(const Vector3& a, const Vector3& b){
			return(a.x * b.x + a.y * b.y + a.z * b.z);
		}

		//Calulate the Cross product
		inline static const Vector3 Cross(const Vector3 &a, const Vector3 &b) {
			return Vector3(a.y * b.z - a.z * b.y,
				a.z * b.x - a.x * b.z,
				a.x * b.y - a.y * b.x);
		}

		//Return a normalized Vec3
		inline static Vector3 Normalize(const Vector3 &a){
			float magnitude;
			Vector3 result;
			magnitude = float(sqrt((a.x * a.x) + (a.y * a.y) + (a.z * a.z)));
			#ifdef _DEBUG  //If in debug mode let's worry about divide by zero or nearly zero!!! 
				if (magnitude < NearZero()) {
					std::string errorMsg("Divide by nearly zero!");
					Debug::LogWarning(errorMsg, __FILE__, __LINE__);
					//return Vector3(0.0f, 0.0f, 0.0f);
					throw errorMsg;
				}
			#endif
			result.x = a.x / magnitude;
			result.y = a.y / magnitude;
			result.z = a.z / magnitude;
			return result;
		}

		inline static const long double PI(){
			return 3.141592653589793238;
		};

		inline static const float NearZero() {
			return 1e-7f;
		};

	private:
		VaultMath() = delete;
		VaultMath(const VaultMath&) = delete;
		VaultMath(VaultMath&&) = delete;
		VaultMath& operator=(const VaultMath&) = delete;
		VaultMath& operator=(VaultMath&&) = delete;
		~VaultMath() = delete;
	};
}

#endif //!VAULT_MATH_H