#ifndef MATH_H
#define MATH_H

namespace PizzaBox{
	class Math{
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
		Math() = delete;
		Math(const Math&) = delete;
		Math(Math&&) = delete;
		Math& operator=(const Math&) = delete;
		Math& operator=(Math&&) = delete;
		~Math() = delete;
	};
}

#endif //!MATH_H