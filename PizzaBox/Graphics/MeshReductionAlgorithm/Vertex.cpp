#include "Vertex.h"
#include <algorithm>

using namespace PizzaBox;

Vertex::Vertex() {

}

Vertex::Vertex(Vector3 position_, Vector3 normal_, Vector2 uvCoords_) : position(position_), normal(normal_), uvCoords(uvCoords_) {
	Q = Matrix4(0.0f);
}
Vertex::Vertex(Vector3 position_, Vector3 normal_, Vector2 uvCoords_, Matrix4 Q_) : position(position_),
normal(normal_), uvCoords(uvCoords_), Q(Q_) {

}
Vertex::Vertex(Vector3 position_, Vector3 normal_, Vector2 uvCoords_, Matrix4 Q_, std::vector<Vertex*> Adjacent_) : position(position_),
normal(normal_), uvCoords(uvCoords_), Q(Q_), Adjacent(Adjacent_) {

}

Vertex::~Vertex() {
	Adjacent.clear();
	Adjacent.shrink_to_fit();

	planes.clear();
	planes.shrink_to_fit();
}

void Vertex::AddUniqueAdjacent(Vertex* v_) {
	// If v_ is not found in
	if (std::find(Adjacent.begin(), Adjacent.end(), v_) == Adjacent.end()) {
		Adjacent.push_back(v_);
	}
}

float Vertex::evaluateCost() {
	return (Q[0] * (position.x * position.x)) + (2 * Q[4] * position.x * position.y) + (2 * Q[2] * position.x * position.z) + (2 * Q[3] * position.x)
		+ (Q[5] * (position.y * position.y)) + (2 * Q[6] * position.y * position.z) + (2 * Q[7]) + (Q[10] * (position.z * position.z)) + (2 * Q[11] * position.z) + Q[15];
}

Vertex Vertex::operator +(const Vertex& v1) const {
	Vector3 pos = position + v1.position;
	Vector3 norm = normal + v1.normal;
	Vector2 uv = uvCoords + v1.uvCoords;
	Matrix4 newQ = Q + v1.Q;
	return Vertex(pos, norm, uv, newQ);
}

Vertex Vertex::operator /(const float s) {
	Vector3 pos = position / s;
	Vector2 uv = uvCoords / s;
	return Vertex(pos, normal, uv, Q, Adjacent);
}

bool Vertex::operator !=(const Vertex* v) {
	if (this != v)
		return false;
	return true;
}

bool Vertex::operator ==(const Vertex* v) {
	if (this == v)
		return true;
	return false;
}

