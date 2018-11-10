#ifndef VERTEX_H
#define VERTEX_H

#include "../../Math/Vector.h" 
#include "../../Math/Matrix.h"

namespace PizzaBox{
	struct Vertex{ 
	public:
		Vector3 position;
		Vector3 normal;
		Vector2 uvCoords;  
		unsigned int id; 
		Matrix4 Q;
		float error;

		Vertex(unsigned int id_, Vector3 position, Vector3 normal, Vector2 uvCoords);
		~Vertex();
		
		void calculateError();
		bool operator ==(const Vertex& v1);
	};
}

#endif //!VERTEX_H