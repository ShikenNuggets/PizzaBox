#include "Vertex.h"
#include <algorithm>
using namespace PizzaBox;


Vertex::Vertex(unsigned int id_, Vector3 position_, Vector3 normal_, Vector2 uvCoords_) : id(id_), position(position_),  normal(normal_), uvCoords(uvCoords_) {
	Q = Matrix4(0.0f);
	error = 0.0f;
}

Vertex::~Vertex() { 

}

void Vertex::calculateError() {
	error = (Q[0] * (position.x * position.x))
		+ (2 * Q[4] * position.x * position.y) + (2 * Q[2] * position.x * position.z) + (2 * Q[3] * position.x)
		+ (Q[5] * (position.y * position.y)) + (2 * Q[6] * position.y * position.z) + (2 * Q[7])
		+ (Q[10] * (position.z * position.z)) + (2 * Q[11] * position.z) + Q[15];
}

bool Vertex::operator ==(const Vertex& v1) {
	if (id == v1.id) {
		return true;
	}
	return false;
}