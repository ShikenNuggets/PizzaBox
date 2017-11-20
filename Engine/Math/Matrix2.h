#ifndef VAULT_MATH_MATRIX_2_H
#define VAULT_MATH_MATRIX_2_H

namespace Vault{
	//Column Major Order
	//[0][2]
	//[1][3]
	class Matrix2{
	public:
		Matrix2(const float x1 = 1.0f, const float x2 = 0.0f,
				const float y1 = 0.0f, const float y2 = 1.0f){
			m[0] = x1;
			m[1] = x2;
			m[2] = y1;
			m[3] = y2;
		}

		explicit Matrix2(const int fillValue){
			for(int i = 0; i < 4; i++){
				m[i] = static_cast<float>(fillValue);
			}
		}
		~Matrix2(){}

		static Matrix2 Identity() {
			return Matrix2(
				1.0f, 0.0f, 
				0.0f, 1.0f);
		}
	private:
		float m[4];
	};
}

#endif //!VAULT_MATH_MATRIX_2_H