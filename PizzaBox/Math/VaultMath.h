#ifndef VAULT_MATH_H
#define VAULT_MATH_H

#include "VectorMath.h"
#include "MatrixMath.h"
#include "../Tools/Debug.h"

namespace PizzaBox{
	class VaultMath{
	public:
		static inline constexpr float ConvertToRadians(const float angle_){
			return angle_ * (PI() / 180.0f);
		}

		static inline constexpr float ConvertToDegrees(const float angle_){
			return angle_ * (180.0f / PI());
		}

		inline static constexpr float PI(){
			return 3.141592653589793238f;
		};

		inline static constexpr float NearZero(){
			return 1e-7f;
		};

		inline static constexpr bool NearZero(const float s){
			if(s <= NearZero() && s >= -NearZero()){
				return true;
			}else{
				return false;
			}
		}

		//Delete unwanted compiler-generated constructors, destructors, and assignment operators
		VaultMath() = delete;
		VaultMath(const VaultMath&) = delete;
		VaultMath(VaultMath&&) = delete;
		VaultMath& operator=(const VaultMath&) = delete;
		VaultMath& operator=(VaultMath&&) = delete;
		~VaultMath() = delete;
	};
}

#endif //!VAULT_MATH_H