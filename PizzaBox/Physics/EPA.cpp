#include "EPA.h"

using namespace PizzaBox;

#undef max

EPA::~EPA() {
	faces.clear();
	faces.shrink_to_fit();
}
void EPA::DoEPA(colInfo* col) {
	// Make Edges and Faces in already made simplex.
	Edge e1 = Edge(col->simplex->points[0], col->simplex->points[1]);
	Edge e2 = Edge(col->simplex->points[0], col->simplex->points[2]);
	Edge e3 = Edge(col->simplex->points[0], col->simplex->points[3]);
	Edge e4 = Edge(col->simplex->points[1], col->simplex->points[2]);
	Edge e5 = Edge(col->simplex->points[1], col->simplex->points[3]);
	Edge e6 = Edge(col->simplex->points[2], col->simplex->points[3]);
	faces.push_back(Face(e1, e2, e3));
	faces.push_back(Face(e2, e3, e4));
	faces.push_back(Face(e3, e4, e5));
	faces.push_back(Face(e4, e5, e6));
	// Faces = Planes. Distance to planes, go direction = closest
	while (true) {
		Face closeFace = FindClosestFace();
		Plane p = Plane(closeFace.a, closeFace.b, closeFace.c);
		Vector3 newPoint = col->simplex->Support(p.point);
		// Do dot product comparison to see if newPoint is one of the ones in the face already
		if (Vector3::Dot(newPoint, closeFace.a) != 0 && Vector3::Dot(newPoint, closeFace.b) != 0 && Vector3::Dot(newPoint, closeFace.c) != 0) {
			col->simplex->points.push_back(newPoint);
			std::vector<Edge> fromRemovedFace;
			for (Face f : faces) {
				Plane testPlane = Plane(f.a, f.b, f.c);
				if (Vector3::Dot(testPlane.point, newPoint) > 0) {
					fromRemovedFace.push_back(f.ab);
					fromRemovedFace.push_back(f.bc);
					fromRemovedFace.push_back(f.ca);
					faces.erase(std::remove(faces.begin(), faces.end(), f), faces.end());
				}
			}
			std::vector<Vector3> usable = UsableVerticies(UniqueVerticiesInEdges(fromRemovedFace));
			MakeFaces(usable, newPoint);
		}
		else {
			col->collisionNormal = p.point;
			col->contactPoint = p.point * p.d;
			break;
		}
	}
}

Vector3 Face::GetNormal(){
	Vector3 normal = Vector3::Cross(ab.GetVector3(), bc.GetVector3());
	if (Vector3::Dot(normal, Vector3(0, 0, 0)) < 0) {
		normal *= -1;
	}
	return normal;
}

Face::Face(Edge one, Edge two, Edge three) : ab(one), bc(two), ca(three){
	a = one.one;
	if (!(Math::NearZero(ca.one.x - a.x) && Math::NearZero(ca.one.y - a.y) && Math::NearZero(ca.one.z - a.z)))
		c = ca.one;
	else
		c = ca.two;
	if (!(Math::NearZero(bc.one.x - a.x) && Math::NearZero(bc.one.y - a.y) && Math::NearZero(bc.one.z - a.z)) &&
	!(Math::NearZero(bc.one.x - c.x) && Math::NearZero(bc.one.y - c.y) && Math::NearZero(bc.one.z - c.z)))
		b = bc.one;
	else
		b = bc.two;
}
Face::Face(Vector3 a_, Vector3 b_, Vector3 c_) : ab(Edge(a_, b_)), bc(Edge(b_, c_)), ca(Edge(c_, a_)) {
	a = a_;
	b = b_;
	c = c_;
}

void Edge::Reverse() {
	Vector3 temp = one;
	one = two;
	two = temp;
}

Vector3 Edge::GetVector3() {
	return two - one;
}

Face EPA::FindClosestFace() {
	Plane p = Plane(Vector3(), std::numeric_limits<float>().max());
	int indexOfClose;
	for (int i = 0; i < faces.size(); i++) {
		// Make plane out of face
		Plane closePlane = Plane(faces[i].a, faces[i].b, faces[i].c);
		if (closePlane.d < p.d) {
			p = closePlane;
			indexOfClose = i;
		}
	}
	Face faceToReturn = faces[indexOfClose];
	return faceToReturn;
}

std::vector<Vector3> PizzaBox::EPA::UniqueVerticiesInEdges(std::vector<Edge> removed){
	std::vector<Vector3> u;
	bool addOne = true, addTwo = true;
	for (Edge e : removed) {
		for (int i = 0; i < u.size(); i++) {
			if ((Math::NearZero(e.one.x - u[i].x) && Math::NearZero(e.one.y - u[i].y) && Math::NearZero(e.one.z - u[i].z))) {
				addOne = false;
			}
			if ((Math::NearZero(e.two.x - u[i].x) && Math::NearZero(e.two.y - u[i].y) && Math::NearZero(e.two.z - u[i].z))) {
				addTwo = false;
			}
		}
		if (addOne)
			u.push_back(e.one);
		if (addTwo)
			u.push_back(e.two);
	}
	return u;
}

std::vector<Vector3> PizzaBox::EPA::UniqueVerticiesInFaces(){
	std::vector<Vector3> u;
	bool addA = true, addB = true, addC = true;
	for (Face e : faces) {
		for (int i = 0; i < u.size(); i++) {
			if (!(Math::NearZero(e.a.x - u[i].x) && Math::NearZero(e.a.y - u[i].y) && Math::NearZero(e.a.z - u[i].z))) {
				addA = false;
			}
			if (!(Math::NearZero(e.b.x - u[i].x) && Math::NearZero(e.b.y - u[i].y) && Math::NearZero(e.b.z - u[i].z))) {
				addB = false;
			}
			if (!(Math::NearZero(e.c.x - u[i].x) && Math::NearZero(e.c.y - u[i].y) && Math::NearZero(e.c.z - u[i].z))) {
				addC = false;
			}
		}
		if (addA)
			u.push_back(e.a);
		if (addB)
			u.push_back(e.b);
		if (addC)
			u.push_back(e.c);
	}
	return u;
}
// TODO: LOOK AT AND FIX

std::vector<Vector3> PizzaBox::EPA::UsableVerticies(std::vector<Vector3> inEdges) {
	std::vector<Vector3> faceVerts = UniqueVerticiesInFaces();
	std::vector<Vector3> removeThese;
	for (Vector3 faceV : faceVerts) {
		for (Vector3 edgeV : inEdges) {
			if ((Math::NearZero(edgeV.x - faceV.x) && Math::NearZero(edgeV.y - faceV.y) && Math::NearZero(edgeV.z - faceV.z)))
				removeThese.push_back(edgeV);
		}
	}
	for (Vector3 f : removeThese) {
		inEdges.erase(std::remove(inEdges.begin(), inEdges.end(), f), inEdges.end());
	}
	return inEdges;
}

void EPA::MakeFaces(std::vector<Vector3> use, Vector3 newPoint) {
	for (int i = 0; i < use.size(); i++) {
		Face newFace = Face(use[i], use[(i + 1) % use.size()], newPoint);
		Plane p = Plane(newFace.a, newFace.b, newFace.c);
		Vector3 temp = Simplex::FarthestPoint(use, p.point);
		if ((Math::NearZero(temp.x - newFace.a.x) && Math::NearZero(temp.y - newFace.a.y) && Math::NearZero(temp.z - newFace.a.z)))
			continue;
		if ((Math::NearZero(temp.x - newFace.b.x) && Math::NearZero(temp.y - newFace.b.y) && Math::NearZero(temp.z - newFace.b.z)))
			continue;
		if ((Math::NearZero(temp.x - newFace.c.x) && Math::NearZero(temp.y - newFace.c.y) && Math::NearZero(temp.z - newFace.c.z)))
			continue;
		faces.push_back(newFace);
	}
}

