#ifndef MATH_H
#define MATH_H

namespace PizzaBox{
	class Math{
	public:
		static inline constexpr float PI() {
			return 3.141592653589793238f;
		};

		static inline constexpr float ConvertToRadians(const float angle_){
			return angle_ * (PI() / 180.0f);
		}

		static inline constexpr float ConvertToDegrees(const float angle_){
			return angle_ * (180.0f / PI());
		}

		static inline float Pow(float base, int exponent) {
			float number = base;
			if (exponent < 0) {
				for (int i = 0; i >= exponent; i--) {
					number /= base;
				}
			}
			else if (exponent > 0) {
				for (int i = 1; i < exponent; i++) {
					number *= base;
				}
			}
			else {
				number = 1;
			}
			
			return number;
		}

		static inline constexpr float NearZero(){
			return 1e-7f;
		};

		static inline constexpr bool NearZero(const float s, float tolerance_ = NearZero()){
			_ASSERT(tolerance_ > 0.0f);
			if(s <= tolerance_ && s >= -tolerance_){
				return true;
			}else{
				return false;
			}
		}

		//Delete unwanted compiler-generated constructors, destructors, and assignment operators
		Math() = delete;
		Math(const Math&) = delete;
		Math(Math&&) = delete;
		Math& operator=(const Math&) = delete;
		Math& operator=(Math&&) = delete;
		~Math() = delete;
	};
}

#endif //!MATH_H