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
	Vector3 side = VaultMath::Cross(forward, up).Normalized();
	up = VaultMath::Cross(side,forward);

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

	result[12] = -VaultMath::Dot(side,eye);	
	result[13] = -VaultMath::Dot(up,eye);
	result[14] =  VaultMath::Dot(forward,eye);
	result[15] = 1.0;

	return result;
}

Matrix4 MatrixMath::LookAt(const Vector3& eye, const Vector3& at, const Vector3& up) {
	return LookAt(eye.x, eye.y, eye.z, at.x, at.y, at.z, up.x, up.y, up.z);
}

Matrix4 MatrixMath::Rotate(const float angle_, const Vector3& v_) {
	float cosang, sinang, cosm, TempAngle;
	Vector3 rotAxis(v_.x, v_.y, v_.z);

	rotAxis = VaultMath::Normalize(rotAxis);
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

Matrix4 MatrixMath::Transpose(const Matrix4& m){
	return Matrix4(	m[0], m[4], m[8], m[12],
					m[1], m[5], m[9], m[13],
					m[2], m[6], m[10],m[14],
					m[3], m[7], m[11],m[15]);

}

Matrix4 MatrixMath::Inverse(const Matrix4& m){
	Matrix4 inverseM;
	float determinate;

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

	determinate = m[0] * inverseM[0] + m[1] * inverseM[4] + m[2] * inverseM[8] + m[3] * inverseM[12];

	#ifdef _DEBUG  /// If in debug mode let's worry about divide by zero or nearly zero!!! 
	if(fabs(determinate) < VaultMath::NearZero()){
		std::string errorMsg("Divide by nearly zero in MMath::inverse!");
		throw errorMsg;
	}
	#endif

	determinate = 1.0f / determinate;
	for(int i = 0; i < 16; i++){
		inverseM[i] *= determinate;
	}

	return inverseM;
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

Matrix3 MatrixMath::EulerToMatrix3(const Euler& e){
	return Matrix3(EulerToMatrix4(e));
}

Matrix4 MatrixMath::EulerToMatrix4(const Euler& e){
	return	MatrixMath::Rotate(e.z, Vector3(0.0f, 0.0f, 1.0f)) * 
			MatrixMath::Rotate(e.x, Vector3(1.0f, 0.0f, 0.0f)) * 
			MatrixMath::Rotate(e.y, Vector3(0.0f, 1.0f, 0.0f));
}

Euler MatrixMath::Matrix3ToEuler(const Matrix3& m){
	Euler e;
	e.x = atan2(m[5], m[8]);

	float cos1 = cos(e.x);
	float cos2 = sqrt((m[0] * m[0]) + (m[1] * m[1]));
	float sin1 = sin(e.x);

	e.y = atan2(-m[2], cos2);
	e.z = atan2(sin1 * m[6] - cos1 * m[3], cos1 * m[4] - sin1 * m[7]);

	e.x = VaultMath::ConvertToDegrees(e.x);
	e.y = VaultMath::ConvertToDegrees(e.y);
	e.z = VaultMath::ConvertToDegrees(e.z);
	return e;
}

Euler MatrixMath::Matrix4ToEuler(const Matrix4& m){
	return Matrix3ToEuler(Matrix3(m));
}