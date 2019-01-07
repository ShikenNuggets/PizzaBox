#ifndef EPA_H
#define EPA_H

#include "Collider.h"
#include "../Math/Plane.h"
#include <algorithm>
#include "../Math/Math.h"

namespace PizzaBox {

	struct Edge {
		Vector3 one, two;
		Edge(Vector3 o, Vector3 t) : one(o), two(t) {};
		void Reverse();
		Vector3 GetVector3();
		bool operator==(const Edge e_) {
			return one == e_.one && two == e_.two;
		}
	};

	struct Face {
		Edge ab, bc, ca;
		Vector3 a, b, c;
		Face(Edge one, Edge two, Edge three);
		Face(Vector3 a_, Vector3 b_, Vector3 c_);
		Vector3 GetNormal();
		bool operator==(const Face f_){
			return ab == f_.ab && bc == f_.bc && ca == f_.ca;
		}
	};

	class EPA {
	public:
		~EPA();
		void DoEPA(colInfo* col);
		Face FindClosestFace();

		std::vector<Vector3> UniqueVerticiesInEdges(std::vector<Edge> removed);
		std::vector<Vector3> UniqueVerticiesInFaces();
		std::vector<Vector3> UsableVerticies(std::vector<Vector3> inEdges);
		void MakeFaces(std::vector<Vector3> use, Vector3 newPoint);

		std::vector<Face> faces;
	};
}
#endif // !EPA_H