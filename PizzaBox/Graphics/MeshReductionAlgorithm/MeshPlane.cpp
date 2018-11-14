#include "MeshPlane.h"
#include "Vertex.h"

using namespace PizzaBox; 

MeshPlane::MeshPlane() { }

MeshPlane::MeshPlane(Vertex& V0, Vertex& V1, Vertex& V2) {
	// Setup pointer to vertex for compare
	v0 = &V0; v1 = &V1; v2 = &V2; 

	//Set up Vertex Adjacent;
	v0->AddUniqueAdjacent(v1);			v0->AddUniqueAdjacent(v2);
	v1->AddUniqueAdjacent(v0);			v1->AddUniqueAdjacent(v2);
	v2->AddUniqueAdjacent(v0);			v2->AddUniqueAdjacent(v1);

	v0->planes.push_back(*this);
	v1->planes.push_back(*this);
	v2->planes.push_back(*this);
	 
	*this = ConstructFromPoints(V0.position, V1.position, V2.position);
}

MeshPlane::MeshPlane(float _a, float _b, float _c, float _d) : a(_a), b(_b), c(_c), d(_d) {  }

MeshPlane::~MeshPlane() { }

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

MeshPlane MeshPlane::ConstructFromPoints(const Vector3 &V1, const Vector3 &V2, const Vector3 &V3) {
	Vector3 Normal = Vector3::Cross(V2 - V1, V3 - V1).Normalized(); 
	return ConstructFromPointNormal(V1, Normal);
}

Matrix4 MeshPlane::ToMatrix() {
	Matrix4 Kp;// = Matrix4();
	Kp[0] = a * a;		Kp[4] = a * b;		Kp[8] = a * c;		Kp[12] = a * d;
	Kp[1] = a * b;		Kp[5] = b * b;		Kp[9] = b * c;		Kp[13] = b * d;
	Kp[2] = a * c;		Kp[6] = b * c;		Kp[10] = c * c;		Kp[14] = c * d;
	Kp[3] = a * d;		Kp[7] = b * d;		Kp[11] = c * d;		Kp[15] = d * d;
	return Kp;
}

Vertex* MeshPlane::Contains(Vertex* v) {
	if (v == v0) { return v0; }
	if (v == v1) { return v1; }
	if (v == v2) { return v2; }
	return nullptr;
}

bool MeshPlane::operator ==(const MeshPlane p) {
	if(v0 == p.v0 && v1 == p.v1 && v2 == p.v2)
		return true;
	return false;
}