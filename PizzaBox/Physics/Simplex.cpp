#include "Simplex.h"
using namespace PizzaBox;

Simplex::Simplex(Mesh a_, Mesh b_, GameObject* aObject, GameObject* bObject) : a(a_), b(b_){
	for (Vector3 vec : a.vertexList) {
		vec = aObject->GetTransform()->GetTransformation() * vec;
	}

	for (Vector3 vec : b.vertexList) {
		vec = bObject->GetTransform()->GetTransformation() * vec;
	}
}

Simplex::~Simplex(){
}
//Adds new point to simplex, remembers last point for future reference
void Simplex::Add(Vector3 point_){
	lastAdded = point_;
	points.push_back(point_);
}

Vector3 Simplex::Support(Vector3 d){
	//find furthest points in direction d for both objects (negative for second one for minkowski purposes)
	Vector3 p1 = FarthestPoint(a, d);
	Vector3 p2 = FarthestPoint(b, -d);
	//subtract points from eachother to convert them to a point in minkowski space and returns
	return p1 - p2;
}

Vector3 Simplex::FarthestPoint(Mesh temp, Vector3 d) {
	Vector3 big;
	float bigNum = 0;
	//Loop through all verticies in mesh and find farthest point in direction
	for (Vector3 vec : temp.vertexList) {
		//farthest point in direction would be largest value from dot product
		float dot = Vector3::Dot(vec, d);
		if (bigNum < dot) {
			bigNum = dot;
			big = vec;
		}
	}
	//returns the furthest point found from mesh
	return big;
}

bool Simplex::gjkCheckCollision() {
	switch (points.size()) {
	case 0:
		
	}
}