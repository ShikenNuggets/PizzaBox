#ifndef MESH_PLANE_H
#define MESH_PLANE_H

#include "../../Math/Vector.h"
#include "../../Math/Matrix.h"
#include <vector>
#include "Vertex.h"
namespace PizzaBox {
	struct MeshPlane {
		float a, b, c, d;
		static std::vector<unsigned int> ids;

		MeshPlane();											
		MeshPlane(float _a, float _b, float _c, float _d);
		~MeshPlane();

		static MeshPlane ConstructFromPointVectors(const Vector3 &Pt, const Vector3 &V1, const Vector3 &V2);
		static MeshPlane ConstructFromPointNormal(const Vector3 &Pt, const Vector3 &Normal);
		static MeshPlane ConstructFromPoints(const Vertex &V0, const Vertex &V1, const Vertex &V2);
		Matrix4 ToMatrix();
	};
}
#endif //!MESH_PLANE_H