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
		// Find closes face to origin
		Face closeFace = FindClosestFace();
		Plane p = Plane(closeFace.a, closeFace.b, closeFace.c);
		// Find new point based on normal from closest face
		Vector3 newPoint = col->simplex->Support(p.point, col->simplex->points);
		// Do dot product comparison to see if newPoint is one of the ones in the face already POSSIBLY CAUSE OF INFINITE LOOP
		if (!(newPoint == closeFace.a) && !(newPoint == closeFace.b) && !(newPoint == closeFace.c)) {
			//Add new point to list
			col->simplex->points.push_back(newPoint);
			std::vector<Edge> fromRemovedFace;
			//Remove any face with a normal pointing in the direction of the new point, keep edges from removed faces for future use
			for (Face f : faces) {
				Plane testPlane = Plane(f.a, f.b, f.c);
				if (Vector3::Dot(testPlane.point, newPoint) > 0) {
					fromRemovedFace.push_back(f.ab);
					fromRemovedFace.push_back(f.bc);
					fromRemovedFace.push_back(f.ca);
					faces.erase(std::remove(faces.begin(), faces.end(), f), faces.end());
				}
			}
			// determine which verticies from the removed faces can be used for generating new faces while maintaining convexivity
			std::vector<Vector3> usable = UsableVerticies(UniqueVerticiesInEdges(fromRemovedFace));
			// make faces using said verticies and the new point
			MakeFaces(usable, newPoint);
		}
		else {
			// IF no more new points can be found, exit and return the collision normal and contact point (normal of contacted face on object 1 and where it happened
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
	int indexOfClose = 0;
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
	// copy all verticies in removed edges that are unique
	for (Edge e : removed) {
		for (int i = 0; i < u.size(); i++) {
			if (e.one == u[i]) {
				addOne = false;
			}
			if (e.two == u[i]) {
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
	// Find all unique verticies in faces and keep them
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

std::vector<Vector3> PizzaBox::EPA::UsableVerticies(std::vector<Vector3> inEdges) {
	// determine which verticies from the list are still connected to the simplex, fully disconnected ones are discarded
	std::vector<Vector3> faceVerts = UniqueVerticiesInFaces();
	std::vector<Vector3> removeThese;
	for (Vector3 edgeV : inEdges) {
		removeThese.push_back(edgeV);
	}
	for (Vector3 f : removeThese) {
		for (Vector3 faceV : faceVerts) {
			if (!(f == faceV)) {
				removeThese.erase(std::remove(removeThese.begin(), removeThese.end(), f), removeThese.end());
			}
		}
	}
	for (Vector3 f : removeThese) {
		inEdges.erase(std::remove(inEdges.begin(), inEdges.end(), f), inEdges.end());
	}
	return inEdges;
}

void EPA::MakeFaces(std::vector<Vector3> use, Vector3 newPoint) {
	// Make new faces using the usbale verticies from Usable Verticies and the new point.
	std::vector<Vector3> notThese;
	for (int i = 0; i < use.size(); i) {
		Face newFace = Face(use[i], use[(i + 1) % use.size()], newPoint);
		Plane p = Plane(newFace.a, newFace.b, newFace.c);
		Vector3 temp = Simplex::FarthestPoint(use, p.point, notThese);
		if (temp == newFace.a) {
			notThese.push_back(temp);
			continue;
		}
		else if (temp == newFace.b) {
			notThese.push_back(temp);
			continue;
		}
		else if (temp == newFace.c) {
			notThese.push_back(temp);
			continue;
		}
		else {
			faces.push_back(newFace);
			i++;
		}
	}
}

