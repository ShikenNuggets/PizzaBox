#ifndef VAULT_MATH_MATRIX_4_H
#define VAULT_MATH_MATRIX_4_H

namespace Vault{
	//Column Major Order
	//[00][04][08][12]
	//[01][05][09][13]
	//[02][06][10][14]
	//[03][07][11][15]
	class Matrix4{
	public:
		Matrix4(const float x1_ = 1.0f, const float x2_ = 0.0f, const float x3_ = 0.0f, const float x4_ = 0.0f,
				const float y1_ = 0.0f, const float y2_ = 1.0f, const float y3_ = 0.0f, const float y4_ = 0.0f,
				const float z1_ = 0.0f, const float z2_ = 0.0f, const float z3_ = 1.0f, const float z4_ = 0.0f,
				const float w1_ = 0.0f, const float w2_ = 0.0f, const float w3_ = 0.0f, const float w4_ = 1.0f);
		Matrix4(const int fillValue_);
		~Matrix4();

		Matrix4 operator +(Matrix4 m_);
		void operator +=(Matrix4 m_);

		const float Matrix4::operator [](const int i_) const; //This allows us to get the element
		float& Matrix4::operator [](const int i_); //This allows us to set the element
	private:
		float m[16];
	};
}

#endif //!VAULT_MATH_MATRIX_4_H