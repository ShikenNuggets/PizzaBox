#ifndef VAULT_MATH_MATRIX_2_H
#define VAULT_MATH_MATRIX_2_H

namespace PizzaBox{
	//Column Major Order
	//[0][2]
	//[1][3]
	class Matrix2{
	public:
		Matrix2();
		Matrix2(const float x1, const float x2, const float y1, const float y2);
		explicit Matrix2(const float fillValue);
		~Matrix2();

		const float operator [](const int i) const; //This allows us to get elements
		float& operator [](const int i); //This allows us to set elements

		Matrix2 operator +(const Matrix2& m_) const;
		Matrix2 operator -(const Matrix2& m_) const;
		Matrix2 operator *(const float s_) const;
		Matrix2 operator *(const Matrix2& m_) const;
		Matrix2 operator /(const float s) const;
		void operator +=(const Matrix2& m_);
		void operator -=(const Matrix2& m_);
		void operator *=(const float s);
		void operator *=(const Matrix2& m_);
		void operator /=(const float s);

		operator float*();
		operator const float*() const;

		static Matrix2 Identity();
		Matrix2 Transpose() const;
		static Matrix2 Transpose(const Matrix2& m_);
		Matrix2 Inverse() const;
		static Matrix2 Inverse(const Matrix2& m_);

	private:
		float m[4];
	};
}

#endif //!VAULT_MATH_MATRIX_2_H