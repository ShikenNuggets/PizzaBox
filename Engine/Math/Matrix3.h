#ifndef VAULT_MATH_MATRIX_3_H
#define VAULT_MATH_MATRIX_3_H

#include "Matrix4.h"

namespace Vault{
	//Column Major Order
	//[0][3][6]
	//[1][4][7]
	//[2][5][8]
	class Matrix3{
	public:
		Matrix3(const float x1_ = 1.0f, const float x2_ = 0.0f, const float x3_ = 0.0f,
				const float y1_ = 0.0f, const float y2_ = 1.0f, const float y3_ = 0.0f,
				const float z1_ = 0.0f, const float z2_ = 0.0f, const float z3_ = 1.0f){
			m[0] = x1_; m[3] = y1_; m[6] = z1_;
			m[1] = x2_; m[4] = y2_; m[7] = z2_;
			m[2] = x3_; m[5] = y3_; m[8] = z3_;
		}

		explicit Matrix3(const int fillValue){
			for(int i = 0; i < 9; i++){
				m[i] = static_cast<float>(fillValue);
			}
		}

		~Matrix3(){}

		static Matrix3 Identity(){
			return Matrix3(
				1.0f, 0.0f, 0.0f,
				0.0f, 1.0f, 0.0f,
				0.0f, 0.0f, 1.0f);
		}

		inline Matrix3& operator = (const Matrix4 &m_){
			this->m[0] = m_[0]; this->m[1] = m_[1]; this->m[2] = m_[2];
			this->m[3] = m_[4]; this->m[4] = m_[5]; this->m[5] = m_[6];
			this->m[6] = m_[8]; this->m[7] = m_[9]; this->m[8] = m_[10];
			return *this;
		}

		//Extracts the inner 3x3 from a 4x4 matrix
		Matrix3(const Matrix4 &m_){
			this->m[0] = m_[0]; this->m[1] = m_[1]; this->m[2] = m_[2];
			this->m[3] = m_[4]; this->m[4] = m_[5]; this->m[5] = m_[6];
			this->m[6] = m_[8]; this->m[7] = m_[9]; this->m[8] = m_[10];
		}

		inline operator float* (){
			return static_cast<float*>(&m[0]);
		}

		inline operator const float* () const{
			return static_cast<const float*>(&m[0]);
		}
	private:
		float m[9];
	};
}

#endif //!VAULT_MATH_MATRIX_3_H