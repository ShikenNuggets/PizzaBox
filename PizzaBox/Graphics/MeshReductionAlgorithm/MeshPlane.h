#include "MeshPlane.h"
#include "Vertex.h"

using namespace PizzaBox;

MeshPlane::MeshPlane() { }

MeshPlane::MeshPlane(Vertex* V0, Vertex* V1, Vertex* V2, unsigned int index1, unsigned int index2, unsigned int index3) {
	// Setup pointer to vertex for compare
	v0 = std::make_pair(V0, index1); v1 = std::make_pair(V1, index2); v2 = std::make_pair(V2, index3);

	// Create the plane
	ConstructFromPoints(v0.first->position, v1.first->position, v2.first->position);
}

MeshPlane::MeshPlane(float _a, float _b, float _c, float _d) : a(_a), b(_b), c(_c), d(_d) {  }

MeshPlane::~MeshPlane() { }

void MeshPlane::ConstructFromPointVectors(const Vector3 &Pt, const Vector3 &V1, const Vector3 &V2) {
	Vector3 Normal = Vector3::Cross(V1, V2);
	ConstructFromPointNormal(Pt, Normal);
}

void MeshPlane::ConstructFromPointNormal(const Vector3 &Pt, const Vector3 &Normal) {
	Vector3 NormalizedNormal = Normal.Normalized();
	a = NormalizedNormal.x;
	b = NormalizedNormal.y;
	c = NormalizedNormal.z;
	d = -Vector3::Dot(Pt, NormalizedNormal);
}

void MeshPlane::ConstructFromPoints(const Vector3 &V1, const Vector3 &V2, const Vector3 &V3) {
	Vector3 Normal = Vector3::Cross(V2 - V1, V3 - V1).Normalized();
	ConstructFromPointNormal(V1, Normal);
}

Matrix4 MeshPlane::ToMatrix() {
	Matrix4 Kp;
	Kp[0] = a * a;		Kp[4] = a * b;		Kp[8] = a * c;		Kp[12] = a * d;
	Kp[1] = a * b;		Kp[5] = b * b;		Kp[9] = b * c;		Kp[13] = b * d;
	Kp[2] = a * c;		Kp[6] = b * c;		Kp[10] = c * c;		Kp[14] = c * d;
	Kp[3] = a * d;		Kp[7] = b * d;		Kp[11] = c * d;		Kp[15] = d * d;
	return Kp;
}

Vertex* MeshPlane::Contains(const Vertex* v) {
	if (v0.first == v) { return v0.first; }
	if (v1.first == v) { return v1.first; }
	if (v2.first == v) { return v2.first; }
	return nullptr;
}

bool MeshPlane::operator ==(const MeshPlane& p) {
	if (this == &p)
		return true;
	return false;
}

bool MeshPlane::operator !=(const MeshPlane& p) {
	if (this != &p)
		return false;
	return true;
}