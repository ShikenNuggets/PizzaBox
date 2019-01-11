#include "Simplex.h"
#include "../Core/GameManager.h"
using namespace PizzaBox;

Simplex::Simplex(GameObject* aObject, GameObject* bObject){
	Matrix4 aTransform = aObject->GetTransform()->GetTransformation();
	Matrix4 bTransform = bObject->GetTransform()->GetTransformation();

	a = aObject->GetComponent<MeshRender>()->GetModel()->combinedVertexList;
	b = bObject->GetComponent<MeshRender>()->GetModel()->combinedVertexList;
	aCenter = aTransform * aObject->GetComponent<MeshRender>()->GetModel()->center;
	bCenter = bTransform * bObject->GetComponent<MeshRender>()->GetModel()->center;

	for(Vector3& v : a){
		v = aTransform * v;
	}

	for(Vector3& v : b){
		v = bTransform * v;
	}
}

Simplex::~Simplex(){
}
//Adds new point to simplex, remembers last point for future reference
bool Simplex::Add(Vector3 d){
	Vector3 point_ = Support(d);
	points.push_back(point_);
	float returner = Vector3::Dot(d, point_);
	return returner >= 0;
}

Vector3 Simplex::Support(Vector3 d){
	//find furthest points in direction d for both objects (negative for second one for minkowski purposes)
	Vector3 p1 = Simplex::FarthestPoint(a, d);
	Vector3 p2 = Simplex::FarthestPoint(b, -d);
	//subtract points from eachother to convert them to a point in minkowski space and returns
	return p1 - p2;
}

//Figure out how to return a unique support point
Vector3 Simplex::Support(Vector3 d, std::deque<Vector3> notThese) {
	//find furthest points in direction d for both objects (negative for second one for minkowski purposes)
	Vector3 p1 = Simplex::FarthestPoint(a, d);
	Vector3 p2 = Simplex::FarthestPoint(b, -d);
	//subtract points from eachother to convert them to a point in minkowski space and returns
	Vector3 isThisIt = p1 - p2;
	auto it = std::find(notThese.begin(), notThese.end(), isThisIt);
	if (it == notThese.end()) {
		return isThisIt;
	}
	std::vector<WeightedPoint> expandedSimplexSearch;
	std::vector<Vector3> expandedMeshSearchA, expandedMeshSearchB;
	expandedMeshSearchA.push_back(p1);
	expandedMeshSearchB.push_back(p2);
	expandedSimplexSearch.push_back(WeightedPoint(isThisIt, d));
	while (true) {
		expandedMeshSearchA.push_back(FarthestPoint(a, d, expandedMeshSearchA));
		expandedMeshSearchB.push_back(FarthestPoint(b, -d, expandedMeshSearchB));
		for (Vector3 vA : expandedMeshSearchA) {
			for (Vector3 vB : expandedMeshSearchB) {
				WeightedPoint newPoint = WeightedPoint(vA - vB, d);
				auto it = std::find(expandedSimplexSearch.begin(), expandedSimplexSearch.end(), newPoint);
				if (it == expandedSimplexSearch.end())
					expandedSimplexSearch.push_back(newPoint);
			}
		}
		std::sort(expandedSimplexSearch.begin(), expandedSimplexSearch.end(), [](const WeightedPoint pr1, const WeightedPoint pr2) {return pr1.weightedDistance > pr2.weightedDistance; });
		for (WeightedPoint po : expandedSimplexSearch) {
			auto it = std::find(notThese.begin(), notThese.end(), po.position);
			if (it == notThese.end()) {
				return po.position;
			}
		}
	}
	return Vector3();
}

Vector3 Simplex::FarthestPoint(std::vector<Vector3> temp, Vector3 d) {
	Vector3 big;
	float bigNum = -std::numeric_limits<float>::infinity();
	//Loop through all verticies in mesh and find farthest point in direction
	for (Vector3 vec : temp) {
		//farthest point in direction would be largest value from dot product
		float dot = Vector3::Dot(vec, d);
		if (bigNum < dot * vec.Magnitude()) {
			bigNum = dot * vec.Magnitude();
			big = vec;
		}
	}
	//returns the furthest point found from mesh
	return big;
}

Vector3 Simplex::FarthestPoint(std::vector<Vector3> temp, Vector3 d, std::vector<Vector3> notThese) {
	Vector3 big;
	float bigNum = -std::numeric_limits<float>::infinity();
	//Loop through all verticies in mesh and find farthest point in direction
	for (Vector3 vec : temp) {
		auto it = std::find(notThese.begin(), notThese.end(), vec);
		if (it != notThese.end()) {
			continue;
		}
		//farthest point in direction would be largest value from dot product
		float dot = Vector3::Dot(vec, d);
		if (bigNum < dot * vec.Magnitude()) {
			bigNum = dot * vec.Magnitude();
			big = vec;
		}
	}
	//returns the furthest point found from mesh
	return big;
}

bool Simplex::gjkCheckCollision() {
	Vector3 d;
	Vector3 ab, aO, temp, ac, da, db, dc, d0, abdNorm, bcdNorm, cadNorm;
	bool finished = false;
	int iteration = 0;
	do{
		switch (points.size()) {
		case 0:
			//Compare centers for first direction
			d = bCenter - aCenter;
			break;
		case 1:
			//Use opposeite of last direction for next point
			d *= -1;
			break;
		case 2:
			//Find normal of current 'line' to make a triangle
			ab = points[1] - points[0];
			aO = -points[0];

			temp = ab.TripleCross(aO, Vector3(1.0f, 1.0f, 1.0f));
			d = temp.TripleCross(ab, d);
			break;
		case 3:
			//Find normal of current 'triangle' to make a tetrahedron
			ac = points[2] - points[0];
			ab = points[1] - points[0];
			d = ac.TripleCross(ab, Vector3(1.0f, 1.0f, 1.0f));

			aO = -points[0];
			//Check if new direction is towards the origin
			if (Vector3::Dot(d, aO) < 0) {
				d *= -1;
			}
			break;
		case 4:
			//Check polygon if origin is inside, if it is then return true otherwise keep making new tetrahedrons
			//until you run out of points in the direction of the origin
			//make lines
			da = points[3] - points[0];
			db = points[3] - points[1];
			dc = points[3] - points[2];
			//line to origin from newest point
			d0 = -points[3];
			//make normals from triangles
			abdNorm = Vector3::Cross(da, db);
			bcdNorm = Vector3::Cross(db, dc);
			cadNorm = Vector3::Cross(dc, da);
			//check the normals
			//if origin is anywhere outside these triangles then delete point opposite from triangle to make a new one
			if (Vector3::Dot(abdNorm, d0) > 0) {
				points.erase(points.begin() + 2);
				d = abdNorm;
			}
			else if (Vector3::Dot(bcdNorm, d0) > 0) {
				points.erase(points.begin());
				d = abdNorm;
			}
			else if (Vector3::Dot(cadNorm, d0) > 0) {
				points.erase(points.begin() + 1);
				d = abdNorm;
			}
			else {
				//it's inside
				Debug::Log("Hit!");
				return true;
			}
			break;
		default:
			Debug::DisplayFatalErrorMessage("Fatal Collision Error", "Simplex cannot contain more points than 4 or less than 0. It currently contains: " + points.size());
			GameManager::Stop();
			break;
		}
		finished = Add(d);
		iteration++;

		if(iteration >= 20){
			Debug::Log("Also Hit!");
			return true;
		}

	} while (finished == true/* && iteration < 20*/);
	return false;
}

Vector3 Simplex::GetCenter1() {
	return aCenter;
}

Vector3 Simplex::GetCenter2() {
	return bCenter;
}