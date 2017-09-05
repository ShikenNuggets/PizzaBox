#include "MatrixMath.h"

using namespace Vault;

Matrix4 MatrixMath::Translate(const Matrix4& m_, const Vector3& v_){
	Matrix4 translation = Matrix4();

	translation[12] = v_.x;
	translation[13] = v_.y;
	translation[14] = v_.z;

	translation += m_;
	return translation;
}

//TODO
//This almost definitely doesn't work
Matrix4 MatrixMath::Rotate(const Matrix4& m_, const float angle_, const Vector3& v_){
	const float c = cos(angle_);
	const float s = sin(angle_);

	Vector3 axis(v_.Normalized());
	Vector3 temp(axis * (1.0f - c));

	Matrix4 rotation(0);
	rotation[0] = c + temp.x * axis.x;
	rotation[4] = 0 + temp.x * axis.y + s * axis.z;
	rotation[8] = 0 + temp.x * axis.z - s * axis.y;

	rotation[1] = 0 + temp.y * axis.x - s * axis.y;
	rotation[5] = c + temp.y * axis.y;
	rotation[9] = 0 + temp.y * axis.z + s * axis.x;

	rotation[2] = 0 + temp.z * axis.x + s * axis.y;
	rotation[6] = 0 + temp.z * axis.y - s * axis.x;
	rotation[10] = c + temp.z * axis.z;

	Matrix4 result(0);
	result[0] = m_[0] * rotation[0] + m_[1] * rotation[4] + m_[2] * rotation[8];
	result[1] = m_[0] * rotation[1] + m_[1] * rotation[5] + m_[2] * rotation[9];
	result[2] = m_[0] * rotation[2] + m_[1] * rotation[6] + m_[2] * rotation[10];
	result[3] = m_[3];
	return result;
}

Matrix4 MatrixMath::Scale(const Matrix4& m_, const Vector3& v_){
	Matrix4 scale = Matrix4();

	scale[0] = v_.x;
	scale[5] = v_.y;
	scale[15] = v_.z;

	scale += m_;
	return scale;
}

Matrix4 MatrixMath::Orthographic(const float left_, const float right_, const float bottom_, const float top_){
	Matrix4 ortho = Matrix4(0);

	ortho[0] = 2.0f / (right_ - left_);
	ortho[5] = 2.0f / (top_ - bottom_);
	ortho[10] = -2.0f / (1.0f - (-1.0f));
	ortho[12] = -(right_ + left_) / (right_ - left_);
	ortho[13] = -(top_ + bottom_) / (top_ - bottom_);
	ortho[14] = -(1.0f + -1.0f) / (1.0f - (-1.0f));
	ortho[15] = 1.0f;

	return ortho;
}

Matrix4 MatrixMath::Orthographic(const float left_, const float right_, const float bottom_, const float top_, const float near_, const float far_){
	Matrix4 ortho = Matrix4(0);

	ortho[0] = 2.0f / (right_ - left_);
	ortho[5] = 2.0f / (top_ - bottom_);
	ortho[10] = -2.0f / (far_ - near_);
	ortho[12] = -(right_ + left_) / (right_ - left_);
	ortho[13] = -(top_ + bottom_) / (top_ - bottom_);
	ortho[14] = -(far_ + near_) / (far_ - near_);
	ortho[15] = 1.0f;

	return ortho;
}

//TODO
//This probably doesn't work either
Matrix4 MatrixMath::Perspective(const float fov_, const float aspect_, const float nearPlane_, const float farPlane_){
	const float tanHalfFovy = tan(fov_ / 2.0f);

	Matrix4 perspective(0);
	perspective[0] = 1.0f / (aspect_ * tanHalfFovy);
	perspective[5] = 1.0f / (tanHalfFovy);
	perspective[10] = - (farPlane_ + nearPlane_) / (farPlane_ - nearPlane_);
	perspective[14] = - 1.0f;
	perspective[11] = - (2.0f * farPlane_ * nearPlane_) / (farPlane_ - nearPlane_);
	return perspective;
}