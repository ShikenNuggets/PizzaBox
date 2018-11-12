#include "MeshPlane.h"

using namespace PizzaBox;

std::vector<unsigned int> MeshPlane::ids;

MeshPlane::MeshPlane() {

}

MeshPlane::MeshPlane(float _a, float _b, float _c, float _d) : a(_a), b(_b), c(_c), d(_d) { 

}

MeshPlane::~MeshPlane() {

}

MeshPlane MeshPlane::ConstructFromPointVectors(const Vector3 &Pt, const Vector3 &V1, const Vector3 &V2) {
	Vector3 Normal = Vector3::Cross(V1, V2);
	return ConstructFromPointNormal(Pt, Normal);
}

MeshPlane MeshPlane::ConstructFromPointNormal(const Vector3 &Pt, const Vector3 &Normal) {
	MeshPlane Result;
	Vector3 NormalizedNormal = Normal.Normalized();
	Result.a = NormalizedNormal.x;
	Result.b = NormalizedNormal.y;
	Result.c = NormalizedNormal.z;
	Result.d = -Vector3::Dot(Pt, NormalizedNormal);
	return Result;
}

MeshPlane MeshPlane::ConstructFromPoints(const Vertex &V0, const Vertex &V1, const Vertex &V2) {
	Vector3 Normal = Vector3::Cross(V1.position - V0.position, V2.position - V0.position).Normalized();
	ids.push_back(V0.id);
	ids.push_back(V1.id);
	ids.push_back(V2.id);
	return ConstructFromPointNormal(V0.position, Normal);
}

Matrix4 MeshPlane::ToMatrix() {
	Matrix4 Kp;// = Matrix4();
	Kp[0] = a * a;		Kp[4] = a * b;		Kp[8] = a * c;		Kp[12] = a * d;
	Kp[1] = a * b;		Kp[5] = b * b;		Kp[9] = b * c;		Kp[13] = b * d;
	Kp[2] = a * c;		Kp[6] = b * c;		Kp[10] = c * c;		Kp[14] = c * d;
	Kp[3] = a * d;		Kp[7] = b * d;		Kp[11] = c * d;		Kp[15] = d * d;
	return Kp;
}