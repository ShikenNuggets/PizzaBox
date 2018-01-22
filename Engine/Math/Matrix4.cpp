#include "Matrix4.h"

#include "../Tools/Debug.h"

using namespace Vault;

Matrix4::Matrix4(	const float x1_, const float x2_, const float x3_, const float x4_,
					const float y1_, const float y2_, const float y3_, const float y4_,
					const float z1_, const float z2_, const float z3_, const float z4_,
					const float w1_, const float w2_, const float w3_, const float w4_){
	m[0] = x1_; m[4] = y1_; m[8] = z1_;  m[12] = w1_;
	m[1] = x2_; m[5] = y2_; m[9] = z2_;  m[13] = w2_;
	m[2] = x3_; m[6] = y3_; m[10] = z3_; m[14] = w3_;
	m[3] = x4_; m[7] = y4_; m[11] = z4_; m[15] = w4_;
}

Matrix4::Matrix4(const int fillValue_){
	for(int i = 0; i < 16; i++){
		m[i] = static_cast<float>(fillValue_);
	}
}

Matrix4::~Matrix4(){}

Matrix4 Matrix4::operator +(Matrix4& m_){
	Matrix4 result = Matrix4(0);
	result += *this;
	result += m_;
	return result;
}

void Matrix4::operator +=(Matrix4& m_){
	for(int i = 0; i < 16; i++){
		m[i] += m_[i];
	}
}

const float Matrix4::operator [](const int i_) const{
	if(i_ < 0 || i_ >= 16){
		Debug::LogError("Attempted access outside of array boundaries!", __FILE__, __LINE__);
		throw 1;
	}

	return m[i_];
}

float& Matrix4::operator [](const int i_){
	if(i_ < 0 || i_ >= 16){
		Debug::LogError("Attempted access outside of array boundaries!", __FILE__, __LINE__);
		throw 1;
	}

	return m[i_];
}