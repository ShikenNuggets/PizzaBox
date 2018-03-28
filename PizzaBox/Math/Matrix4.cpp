#include "Matrix4.h"

#include "VaultMath.h"
#include "Euler.h"
#include "Matrix3.h"
#include "../Tools/Debug.h"

using namespace PizzaBox;

Matrix4::Matrix4(){
	*this = Identity();
}

Matrix4::Matrix4(	const float x1_, const float x2_, const float x3_, const float x4_,
					const float y1_, const float y2_, const float y3_, const float y4_,
					const float z1_, const float z2_, const float z3_, const float z4_,
					const float w1_, const float w2_, const float w3_, const float w4_){
	m[0] = x1_; m[4] = y1_; m[8] = z1_;  m[12] = w1_;
	m[1] = x2_; m[5] = y2_; m[9] = z2_;  m[13] = w2_;
	m[2] = x3_; m[6] = y3_; m[10] = z3_; m[14] = w3_;
	m[3] = x4_; m[7] = y4_; m[11] = z4_; m[15] = w4_;
}

Matrix4::Matrix4(const float fillValue){
	for(unsigned int i = 0; i < 16; i++){
		m[i] = fillValue;
	}
}

Matrix4::~Matrix4(){
}

const float Matrix4::operator [](const int i) const{
	_ASSERT(i > 0 || i < 16);
	return m[i];
}

float& Matrix4::operator [](const int i){
	_ASSERT(i > 0 || i < 16);
	return m[i];
}

Matrix4 Matrix4::operator +(const Matrix4& m_) const{
	Matrix4 result = Matrix4(0.0f);
	for(int i = 0; i < 16; i++){
		result[i] = m[i] + m_[i];
	}

	return result;
}

Matrix4 Matrix4::operator -(const Matrix4& m_) const{
	Matrix4 result = Matrix4(0.0f);
	for(int i = 0; i < 16; i++){
		result[i] = m[i] - m_[i];
	}

	return result;
}

Matrix4 Matrix4::operator *(const float s) const{
	return Matrix4(	m[0] * s, m[1] * s, m[2] * s, m[3] * s,
					m[4] * s, m[5] * s, m[6] * s, m[7] * s,
					m[8] * s, m[9] * s, m[10] * s, m[11] * s,
					m[12] * s, m[13] * s, m[14] * s, m[15] * s
	);
}

Matrix4 Matrix4::operator*(const Matrix4& m_) const{
	return Matrix4(
		(m[0 * 4 + 0] * m_[0 * 4 + 0]) + (m[1 * 4 + 0] * m_[0 * 4 + 1]) + (m[2 * 4 + 0] * m_[0 * 4 + 2]) + (m[3 * 4 + 0] * m_[0 * 4 + 3]),
		(m[0 * 4 + 1] * m_[0 * 4 + 0]) + (m[1 * 4 + 1] * m_[0 * 4 + 1]) + (m[2 * 4 + 1] * m_[0 * 4 + 2]) + (m[3 * 4 + 1] * m_[0 * 4 + 3]),
		(m[0 * 4 + 2] * m_[0 * 4 + 0]) + (m[1 * 4 + 2] * m_[0 * 4 + 1]) + (m[2 * 4 + 2] * m_[0 * 4 + 2]) + (m[3 * 4 + 2] * m_[0 * 4 + 3]),
		(m[0 * 4 + 3] * m_[0 * 4 + 0]) + (m[1 * 4 + 3] * m_[0 * 4 + 1]) + (m[2 * 4 + 3] * m_[0 * 4 + 2]) + (m[3 * 4 + 3] * m_[0 * 4 + 3]),
		(m[0 * 4 + 0] * m_[1 * 4 + 0]) + (m[1 * 4 + 0] * m_[1 * 4 + 1]) + (m[2 * 4 + 0] * m_[1 * 4 + 2]) + (m[3 * 4 + 0] * m_[1 * 4 + 3]),
		(m[0 * 4 + 1] * m_[1 * 4 + 0]) + (m[1 * 4 + 1] * m_[1 * 4 + 1]) + (m[2 * 4 + 1] * m_[1 * 4 + 2]) + (m[3 * 4 + 1] * m_[1 * 4 + 3]),
		(m[0 * 4 + 2] * m_[1 * 4 + 0]) + (m[1 * 4 + 2] * m_[1 * 4 + 1]) + (m[2 * 4 + 2] * m_[1 * 4 + 2]) + (m[3 * 4 + 2] * m_[1 * 4 + 3]),
		(m[0 * 4 + 3] * m_[1 * 4 + 0]) + (m[1 * 4 + 3] * m_[1 * 4 + 1]) + (m[2 * 4 + 3] * m_[1 * 4 + 2]) + (m[3 * 4 + 3] * m_[1 * 4 + 3]),
		(m[0 * 4 + 0] * m_[2 * 4 + 0]) + (m[1 * 4 + 0] * m_[2 * 4 + 1]) + (m[2 * 4 + 0] * m_[2 * 4 + 2]) + (m[3 * 4 + 0] * m_[2 * 4 + 3]),
		(m[0 * 4 + 1] * m_[2 * 4 + 0]) + (m[1 * 4 + 1] * m_[2 * 4 + 1]) + (m[2 * 4 + 1] * m_[2 * 4 + 2]) + (m[3 * 4 + 1] * m_[2 * 4 + 3]),
		(m[0 * 4 + 2] * m_[2 * 4 + 0]) + (m[1 * 4 + 2] * m_[2 * 4 + 1]) + (m[2 * 4 + 2] * m_[2 * 4 + 2]) + (m[3 * 4 + 2] * m_[2 * 4 + 3]),
		(m[0 * 4 + 3] * m_[2 * 4 + 0]) + (m[1 * 4 + 3] * m_[2 * 4 + 1]) + (m[2 * 4 + 3] * m_[2 * 4 + 2]) + (m[3 * 4 + 3] * m_[2 * 4 + 3]),
		(m[0 * 4 + 0] * m_[3 * 4 + 0]) + (m[1 * 4 + 0] * m_[3 * 4 + 1]) + (m[2 * 4 + 0] * m_[3 * 4 + 2]) + (m[3 * 4 + 0] * m_[3 * 4 + 3]),
		(m[0 * 4 + 1] * m_[3 * 4 + 0]) + (m[1 * 4 + 1] * m_[3 * 4 + 1]) + (m[2 * 4 + 1] * m_[3 * 4 + 2]) + (m[3 * 4 + 1] * m_[3 * 4 + 3]),
		(m[0 * 4 + 2] * m_[3 * 4 + 0]) + (m[1 * 4 + 2] * m_[3 * 4 + 1]) + (m[2 * 4 + 2] * m_[3 * 4 + 2]) + (m[3 * 4 + 2] * m_[3 * 4 + 3]),
		(m[0 * 4 + 3] * m_[3 * 4 + 0]) + (m[1 * 4 + 3] * m_[3 * 4 + 1]) + (m[2 * 4 + 3] * m_[3 * 4 + 2]) + (m[3 * 4 + 3] * m_[3 * 4 + 3]));
}

Vector3 Matrix4::operator *(const Vector3& v) const{
	float x = v.x * m[0] + v.y * m[4] + v.z * m[8]  + 1.0f * m[12];
	float y = v.x * m[1] + v.y * m[5] + v.z * m[9]  + 1.0f * m[13];
	float z = v.x * m[2] + v.y * m[6] + v.z * m[10] + 1.0f * m[14];
	return Vector3(x, y, z);
}

Vector4 Matrix4::operator *(const Vector4& v) const{
	float x  =  v.x * m[0] + v.y * m[4] + v.z * m[8]  + v.w * m[12];
	float y  =  v.x * m[1] + v.y * m[5] + v.z * m[9]  + v.w * m[13];
	float z  =  v.x * m[2] + v.y * m[6] + v.z * m[10] + v.w * m[14];
	float w  =  v.x * m[3] + v.y * m[7] + v.z * m[11] + v.w * m[15];
	return Vector4(x, y, z, w);
}

Matrix4 Matrix4::operator /(const float s) const{
	if(VaultMath::NearZero(s)){
		Debug::LogWarning("Attempted division by zero or near-zero! Returning a zero matrix!", __FILE__, __LINE__);
		return Matrix4(0.0f);
	}

	return Matrix4(	m[0] / s, m[1] / s, m[2] / s, m[3] / s,
					m[4] / s, m[5] / s, m[6] / s, m[7] / s,
					m[8] / s, m[9] / s, m[10] / s, m[11] / s,
					m[12] / s, m[13] / s, m[14] / s, m[15] / s
	);
}

void Matrix4::operator +=(const Matrix4& m_){
	*this = *this + m_;
}

void Matrix4::operator -=(const Matrix4& m_){
	*this = *this - m_;
}

void Matrix4::operator *=(const float s){
	*this = *this * s;
}

void Matrix4::operator *=(const Matrix4& m_){
	*this = *this * m_;
}

void Matrix4::operator /=(const float s){
	*this = *this / s;
}

Matrix4::operator float*(){
	return static_cast<float*>(&m[0]);
}

Matrix4::operator const float*() const{
	return static_cast<const float*>(&m[0]);
}

Matrix4 Matrix4::Identity(){
	return Matrix4(	1.0f, 0.0f, 0.0f, 0.0f,
					0.0f, 1.0f, 0.0f, 0.0f,
					0.0f, 0.0f, 1.0f, 0.0f,
					0.0f, 0.0f, 0.0f, 1.0f);
}

Matrix4 Matrix4::Transpose() const{
	return Matrix4(	m[0], m[4], m[8], m[12],
					m[1], m[5], m[9], m[13],
					m[2], m[6], m[10], m[14],
					m[3], m[7], m[11], m[15]);

}

Matrix4 Matrix4::Transpose(const Matrix4& m_){
	return m_.Transpose();
}

Matrix4 Matrix4::Inverse() const{
	Matrix4 inverseM;
	inverseM[0] =  m[5] * m[10] * m[15] - m[5] * m[11] * m[14] - m[9] * m[6] * m[15] + m[9] * m[7] * m[14] + m[13] * m[6] * m[11] - m[13] * m[7] * m[10];
	inverseM[1] = -m[1] * m[10] * m[15] + m[1] * m[11] * m[14] + m[9] * m[2] * m[15] - m[9] * m[3] * m[14] - m[13] * m[2] * m[11] + m[13] * m[3] * m[10];
	inverseM[2] =  m[1] * m[6] * m[15] - m[1] * m[7] * m[14] - m[5] * m[2] * m[15] + m[5] * m[3] * m[14] + m[13] * m[2] * m[7] - m[13] * m[3] * m[6];
	inverseM[3] = -m[1] * m[6] * m[11] + m[1] * m[7] * m[10] + m[5] * m[2] * m[11] - m[5] * m[3] * m[10] - m[9] * m[2] * m[7] + m[9] * m[3] * m[6];
	inverseM[4] = -m[4] * m[10] * m[15] + m[4] * m[11] * m[14] + m[8] * m[6] * m[15] - m[8] * m[7] * m[14] - m[12] * m[6] * m[11] + m[12] * m[7] * m[10];
	inverseM[5] =  m[0] * m[10] * m[15] - m[0] * m[11] * m[14] - m[8] * m[2] * m[15] + m[8] * m[3] * m[14] + m[12] * m[2] * m[11] - m[12] * m[3] * m[10];
	inverseM[6] = -m[0] * m[6] * m[15] + m[0] * m[7] * m[14] + m[4] * m[2] * m[15] - m[4] * m[3] * m[14] - m[12] * m[2] * m[7] + m[12] * m[3] * m[6];
	inverseM[7] =  m[0] * m[6] * m[11] - m[0] * m[7] * m[10] - m[4] * m[2] * m[11] + m[4] * m[3] * m[10] + m[8] * m[2] * m[7] - m[8] * m[3] * m[6];
	inverseM[8] =  m[4] * m[9] * m[15] - m[4] * m[11] * m[13] - m[8] * m[5] * m[15] + m[8] * m[7] * m[13] + m[12] * m[5] * m[11] - m[12] * m[7] * m[9];
	inverseM[9] = -m[0] * m[9] * m[15] + m[0] * m[11] * m[13] + m[8] * m[1] * m[15] - m[8] * m[3] * m[13] - m[12] * m[1] * m[11] + m[12] * m[3] * m[9];
	inverseM[10] = m[0] * m[5] * m[15] - m[0] * m[7] * m[13] - m[4] * m[1] * m[15] + m[4] * m[3] * m[13] + m[12] * m[1] * m[7] - m[12] * m[3] * m[5];
	inverseM[11] = -m[0] * m[5] * m[11] + m[0] * m[7] * m[9] + m[4] * m[1] * m[11] - m[4] * m[3] * m[9] - m[8] * m[1] * m[7] + m[8] * m[3] * m[5];
	inverseM[12] = -m[4] * m[9] * m[14] + m[4] * m[10] * m[13] + m[8] * m[5] * m[14] - m[8] * m[6] * m[13] - m[12] * m[5] * m[10] + m[12] * m[6] * m[9];
	inverseM[13] =  m[0] * m[9] * m[14] - m[0] * m[10] * m[13] - m[8] * m[1] * m[14] + m[8] * m[2] * m[13] + m[12] * m[1] * m[10] - m[12] * m[2] * m[9];
	inverseM[14] = -m[0] * m[5] * m[14] + m[0] * m[6] * m[13] + m[4] * m[1] * m[14] - m[4] * m[2] * m[13] - m[12] * m[1] * m[6] + m[12] * m[2] * m[5];
	inverseM[15] =  m[0] * m[5] * m[10] - m[0] * m[6] * m[9] - m[4] * m[1] * m[10] + m[4] * m[2] * m[9] + m[8] * m[1] * m[6] - m[8] * m[2] * m[5];

	float determinant = m[0] * inverseM[0] + m[1] * inverseM[4] + m[2] * inverseM[8] + m[3] * inverseM[12];

	inverseM /= determinant;

	return inverseM;
}

Matrix4 Matrix4::Inverse(const Matrix4& m_){
	return m_.Inverse();
}

Euler Matrix4::ToEuler() const{
	return Matrix3::ToEuler(Matrix3(*this));
}

Euler Matrix4::ToEuler(const Matrix4& m_){
	return m_.ToEuler();
}