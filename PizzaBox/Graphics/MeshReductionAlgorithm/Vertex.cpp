#include "Vertex.h"
#include <algorithm>

using namespace PizzaBox;

Vertex::Vertex() {
	Q = Matrix4(0.0f);
	Adjacent = std::vector<unsigned int>(); 
}

Vertex::Vertex(Vector3 position_, Vector3 normal_, Vector2 uvCoords_) : position(position_), normal(normal_), uvCoords(uvCoords_) {
	Q = Matrix4(0.0f); 
	Adjacent = std::vector<unsigned int>(); 
}

Vertex::Vertex(Vector3 position_, Vector3 normal_, Vector2 uvCoords_, Matrix4 Q_, std::vector<unsigned int> Adjacent_) : position(position_),
													normal(normal_), uvCoords(uvCoords_), Q(Q_), Adjacent(Adjacent_) {

}

Vertex::~Vertex() { 
	if (Adjacent.size() > 0) { 
		Adjacent.clear();
		Adjacent.shrink_to_fit();
	} 
	/*if (planes.size() > 0) {
		planes.clear();
		planes.shrink_to_fit();
	}*/
}

void Vertex::AddUniqueAdjacent(const unsigned int index) {
	// If index is not found, add it to adjacent
	if (std::find(Adjacent.begin(), Adjacent.end(), index) == Adjacent.end()) {
		Adjacent.push_back(index);
	}
}

float Vertex::evaluateCost() {
	return (Q[0] * (position.x * position.x)) + (2 * Q[4] * position.x * position.y) + (2 * Q[2] * position.x * position.z) + (2 * Q[3] * position.x)
		+ (Q[5] * (position.y * position.y)) + (2 * Q[6] * position.y * position.z) + (2 * Q[7]) + (Q[10] * (position.z * position.z)) + (2 * Q[11] * position.z) + Q[15];
}

Vertex Vertex::operator +(const Vertex& v1) const {
	Vector3 pos		= position + v1.position;
	Vector3 norm	= normal + v1.normal;
	Vector2 uv		= uvCoords + v1.uvCoords;
	Matrix4 newQ	= Q	+ v1.Q; 
	std::vector<unsigned int> newAdjacent;
	for (unsigned int index : Adjacent) {
		if (std::find(newAdjacent.begin(), newAdjacent.end(), index) == newAdjacent.end()) {
			newAdjacent.push_back(index);
		}
	}
	for (unsigned int index : v1.Adjacent) {
		if (std::find(newAdjacent.begin(), newAdjacent.end(), index) == newAdjacent.end()) {
			newAdjacent.push_back(index);
		}
	}  
	return Vertex(pos, norm, uv, newQ, newAdjacent);
}

Vertex Vertex::operator /(const float s) { 
	position	/= s; 
	uvCoords	/= s;
	return *this;
}

bool Vertex::operator ==(const Vertex v) const{
	if(this == &v)
		return true;
	return false;
}