#include "../Math/VaultMath.h"

using namespace Vault;

Matrix4 MatrixMath::Translate(const Vector3& v_){
	return Matrix4(	1.0f, 0.0f, 0.0f, 0.0f,
					0.0f, 1.0f, 0.0f, 0.0f,
					0.0f, 0.0f, 1.0f, 0.0f,
					v_.x, v_.y, v_.z, 1.0f);
}

Matrix4 MatrixMath::LookAt(	float eyeX, float eyeY, float eyeZ,
							float atX, float atY, float atZ,
							float upX, float upY, float upZ) {

	Vector3 at(atX,atY,atZ);
	Vector3 up(upX,upY,upZ);
	Vector3 eye(eyeX,eyeY,eyeZ);

	Matrix4 result;

	Vector3 forward = (at - eye).Normalized();
	up.Normalize();
	Vector3 side = Vector3::Cross(forward, up).Normalized();
	up = Vector3::Cross(side,forward);

	result[0] = side.x;
	result[1] = side.y;
	result[2] = side.z;
	result[3] = 0.0;

	result[4] = up.x;
	result[5] = up.y;
	result[6] = up.z;
	result[7] = 0.0;

	result[8]  = -forward.x;
	result[9]  = -forward.y;
	result[10] = -forward.z;
	result[11] = 0.0;

	result[12] = -Vector3::Dot(side,eye);	
	result[13] = -Vector3::Dot(up,eye);
	result[14] =  Vector3::Dot(forward,eye);
	result[15] = 1.0;

	return result;
}

Matrix4 MatrixMath::LookAt(const Vector3& eye, const Vector3& at, const Vector3& up) {
	return LookAt(eye.x, eye.y, eye.z, at.x, at.y, at.z, up.x, up.y, up.z);
}

Matrix4 MatrixMath::Rotate(const float angle_, const Vector3& v_) {
	float cosang, sinang, cosm, TempAngle;
	Vector3 rotAxis(v_.x, v_.y, v_.z);

	rotAxis.Normalize();
	TempAngle = VaultMath::ConvertToRadians(angle_);
	cosang = cos(TempAngle);
	sinang = sin(TempAngle);
	cosm = (1.0f - cosang);

	Matrix4 m;

	m[0] = (rotAxis.x * rotAxis.x * cosm) + cosang;
	m[1] = (rotAxis.x * rotAxis.y * cosm) + (rotAxis.z * sinang);
	m[2] = (rotAxis.x * rotAxis.z * cosm) - (rotAxis.y * sinang);
	m[3] = 0.0;
	m[4] = (rotAxis.x * rotAxis.y * cosm) - (rotAxis.z * sinang);
	m[5] = (rotAxis.y * rotAxis.y * cosm) + cosang;
	m[6] = (rotAxis.y * rotAxis.z * cosm) + (rotAxis.x * sinang);
	m[7] = 0.0;
	m[8] = (rotAxis.x * rotAxis.z * cosm) + (rotAxis.y * sinang);
	m[9] = (rotAxis.y * rotAxis.z * cosm) - (rotAxis.x * sinang);
	m[10] = (rotAxis.z * rotAxis.z * cosm) + cosang;
	m[11] = 0.0;
	m[12] = 0.0;
	m[13] = 0.0;
	m[14] = 0.0;
	m[15] = 1.0;
	return m;
}

Matrix4 MatrixMath::Scale(const Vector3& v_){
	return Matrix4(	v_.x, 0.0f, 0.0f, 0.0f,
					0.0f, v_.y, 0.0f, 0.0f,
					0.0f, 0.0f, v_.z, 0.0f,
					0.0f, 0.0f, 0.0f, 1.0f);
}

Matrix4 MatrixMath::Orthographic(const float left_, const float right_, const float bottom_, const float top_) {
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

Matrix4 MatrixMath::Orthographic(const float left_, const float right_, const float bottom_, const float top_, const float near_, const float far_) {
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

//The orthographic projection matrix is linear and affine but nothing else so there is has no inverse
//Therefore, it is labeled singular or non-invertable.
//I would still like to back transform from screen space to world space though
//Here's my unOrtho - It undoes what the orthographic matrix creates
//Multiply screen coordinates by this matrix and you should get x and y world coordinates
Matrix4 MatrixMath::UnOrtho(const Matrix4& ortho){
	Matrix4 m;
	m[0] = 1.0f / ortho[0];
	m[5] = 1.0f/ ortho[5];
	m[10] = 1.0f / ortho[10];
	m[12] = -ortho[12] * m[0];
	m[13] = -ortho[13] * m[5];
	m[14] = -ortho[14] * m[10];
	m[15] = 1.0f;
	return m;
}

//Courtesy of Scott
Matrix4 MatrixMath::Perspective(const float fov_, const float aspect_, const float nearPlane_, const float farPlane_){
	float cot = 1.0f / tan(VaultMath::ConvertToRadians(fov_* 0.5f));
	//Don't forget, this looks row centric but it really is a column matrix - right-hand rule rules
	Matrix4 result(cot/aspect_, 0.0f,   0.0f,                             0.0f,
		0.0f,		  cot,	  0.0f, 	                        0.0f,
		0.0f,       0.0f,   (nearPlane_ + farPlane_)/(nearPlane_ - farPlane_),       -1.0,
		0.0,        0.0,    (2.0f*nearPlane_*farPlane_)/(nearPlane_-farPlane_),   0.0);
	return result;

	//Old one by Carter which probably doesn't work
	/*
	const float tanHalfFovy = tan(fov_ / 2.0f);

	Matrix4 perspective(0);
	perspective[0] = 1.0f / (aspect_ * tanHalfFovy);
	perspective[5] = 1.0f / (tanHalfFovy);
	perspective[10] = - (farPlane_ + nearPlane_) / (farPlane_ - nearPlane_);
	perspective[14] = - 1.0f;
	perspective[11] = - (2.0f * farPlane_ * nearPlane_) / (farPlane_ - nearPlane_);
	return perspective;
	*/
}

Matrix4 MatrixMath::ViewportNDC(const int w, const int h){
	float minZ = 0.0f;
	float maxZ = 1.0f;

	Matrix4 m;
	Matrix4 m1 = Scale(Vector3(1.0f, -1.0f, 1.0f));
	Matrix4 m2 = Scale(Vector3(float(w) / 2.0f, float(h) / 2.0f, maxZ - minZ));
	Matrix4 m3 = Translate(Vector3(float(w) / 2.0f, float(h) / 2.0f, minZ));
	m = m3 * m2 * m1;

	///This is the slightly faster way but who cares we do it rarely 
	/***
	m[0] = float(w)/2.0f;
	m[5] = -float(h)/2.0f; 
	m[10] =  maxZ - minZ;
	m[12] = float(w)/2.0f;
	m[13] = float(h)/2.0f;
	m[14] = minZ;
	m[15] = 1.0f; ***/

	return m;
}