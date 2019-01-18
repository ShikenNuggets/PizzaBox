#ifndef EPA_H
#define EPA_H

#include "Collider.h" 


namespace PizzaBox {
	struct Edge {
		Vector3 points[2];

		Edge(const Vector3 &a, const Vector3 &b);
		Edge Reverse();
		inline bool operator == (const Edge& e) {
			return points[0] == e.points[0] && points[1] == e.points[1];
		}
	};

	struct Face { 
		Vector3 points[3];
		Vector3 n;					// Normal
		float d;					// Distance
		Face() {};
		Face(const Vector3 &a, const Vector3 &b, const Vector3 &c);
		inline bool operator == (const Face& f) {
			return points[0] == f.points[0] && points[1] == f.points[1] && points[2] == f.points[2];
		}
	};

	class EPA {
	public:
		~EPA();

		void DoEPA(colInfo* col);
		Face FindClosestFace();

	private:
		std::vector<Face> vec_Faces;
		std::vector<Edge> vec_Edges;
		std::vector<int> deq_Edge;

		void AddFace(Face face);
	};
}
#endif // !EPA_H