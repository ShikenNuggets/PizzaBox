#include "EPA.h"

#include "../Math/Math.h"
#include <algorithm>

using namespace PizzaBox;

#undef max 
#define TOLERANCE 0.00001f
Face::Face(const Vector3 &a, const Vector3 &b, const Vector3 &c) {
	points[0] = a;
	points[1] = b;
	points[2] = c;
	n = (Vector3::Cross((b - a), (c - a))).Normalized();
	d = Vector3::Dot(a, b);
}

Edge::Edge(const Vector3 &a, const Vector3 &b) {
	points[0] = a;
	points[1] = b;
};

Edge Edge::Reverse() { 
	std::swap(points[0], points[1]);
	return Edge(points[0], points[1]);
}

EPA::~EPA() {
	vec_Faces.clear();
	vec_Faces.shrink_to_fit();
	
	vec_Edges.clear();
	vec_Edges.shrink_to_fit();
}

void EPA::DoEPA(colInfo* col) { 
	Vector3 a = col->simplex->points[0];
	Vector3 b = col->simplex->points[1];
	Vector3 c = col->simplex->points[2];
	Vector3 d = col->simplex->points[3];
	
	vec_Faces.push_back(Face(a, b, c));
	vec_Faces.push_back(Face(a, c, d));
	vec_Faces.push_back(Face(a, d, b));
	vec_Faces.push_back(Face(b, d, c));
	
	vec_Edges.push_back(Edge(a, b));
	vec_Edges.push_back(Edge(a, c));
	vec_Edges.push_back(Edge(a, d));
	vec_Edges.push_back(Edge(b, c));
	vec_Edges.push_back(Edge(b, d));
	vec_Edges.push_back(Edge(c, d)); 

	// Extending the polytrope
	Face f = Face();
	Vector3 newPoint;

	// Extending the polytrope
	int MaxIteration = 20;
	for (int i = 0; i < MaxIteration; i++) {
		f = FindClosestFace();
		newPoint = col->simplex->Support(f.n);
		float projection = Vector3::Dot(newPoint, f.n);
		float check = projection - f.d;
		if (check < TOLERANCE) {
			col->contactPoint = newPoint;
			col->collisionNormal = f.n;
			col->penDepth = Vector3::Dot(newPoint, f.n);
			break;
		}
		else {
			for (Edge e : vec_Edges) {
				// Reverse edges account for winding order
				Edge edge = e.Reverse();
				auto it = std::find(vec_Edges.begin(), vec_Edges.end(), edge);
				if (it != vec_Edges.end()) {
					// The Reverse Edge was found in list
					deq_Edge.push_back(std::distance(vec_Edges.begin(), it));
				}
				else {
					vec_Edges.push_back(edge);
				}
			}
			std::sort(deq_Edge.begin(), deq_Edge.end(), [](const int &pr1, const int &pr2) { return pr1 > pr2; });
			auto last = std::unique(deq_Edge.begin(), deq_Edge.end());
			deq_Edge.erase(last, deq_Edge.end());
			//Remove Edges from vec_Edges
			for (int it : deq_Edge) {
				vec_Edges.erase(vec_Edges.begin() + it);
			}
			deq_Edge.clear();
			deq_Edge.shrink_to_fit();
			for (Edge e : vec_Edges) {
				// add to polytope
				AddFace(Face(e.points[0], e.points[1], newPoint));

			}
		}
	}
	col->contactPoint = newPoint;
	col->collisionNormal = f.n;
	col->penDepth = Vector3::Dot(newPoint, f.n);
}

Face EPA::FindClosestFace() {
	Face f = Face();
	f.d = std::numeric_limits<float>().max();
	int indexOfClose = 0;
	for (int i = 0; i < vec_Faces.size(); i++) {
		// Make plane out of face
		if (vec_Faces[i].d < f.d) {
			f = vec_Faces[i];
			indexOfClose = i;
		}
	}
	Face faceToReturn = vec_Faces[indexOfClose];
	return faceToReturn;
}

void EPA::AddFace(Face face_) {
	auto it = std::find(vec_Faces.begin(), vec_Faces.end(), face_); 
	if (it == vec_Faces.end()) {
		// The face was not found
		vec_Faces.push_back(face_);
	}
}