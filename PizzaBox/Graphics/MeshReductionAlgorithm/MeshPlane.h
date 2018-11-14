#ifndef MESH_PLANE_H
#define MESH_PLANE_H

#include "../../Math/Vector.h"
#include "../../Math/Matrix.h"
#include <vector>

namespace PizzaBox {
	struct Vertex;
	struct MeshPlane {
		float a, b, c, d; 
		Vertex *v0, *v1, *v2;		//Pointers to vertices used to make plane

		MeshPlane();
		MeshPlane(Vertex& V0, Vertex& V1, Vertex& V2);
		MeshPlane(float _a, float _b, float _c, float _d);
		~MeshPlane();

		MeshPlane ConstructFromPointVectors(const Vector3 &Pt, const Vector3 &V1, const Vector3 &V2);
		MeshPlane ConstructFromPointNormal(const Vector3 &Pt, const Vector3 &Normal);
		MeshPlane ConstructFromPoints(const Vector3 &V1, const Vector3 &V2, const Vector3 &V3);
		Vertex* Contains(Vertex* v);
		Matrix4 ToMatrix();

		bool operator ==(const MeshPlane p);
	};
}
#endif //!MESH_PLANE_H