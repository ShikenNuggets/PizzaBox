#ifndef VERTEX_H
#define VERTEX_H

#include "../../Math/Vector.h" 
#include "../../Math/Matrix.h" 
#include "MeshPlane.h"

namespace PizzaBox {
	struct Vertex {
	public:
		Vector3 position;
		Vector3 normal;
		Vector2 uvCoords;

		Matrix4 Q;
		std::vector<Vertex*> Adjacent;
		std::vector<MeshPlane*> planes;

		Vertex();			//   <----- this is just for VertPair 
		Vertex(Vector3 position_, Vector3 normal_, Vector2 uvCoords_);
		Vertex(Vector3 position_, Vector3 normal_, Vector2 uvCoords_, Matrix4 Q_);
		Vertex(Vector3 position_, Vector3 normal_, Vector2 uvCoords_, Matrix4 Q_, std::vector<Vertex*> Adjacent_);
		~Vertex();

		inline void SetQ(Matrix4 Q_) { Q = Q_; }

		void AddUniqueAdjacent(Vertex* v_);
		float evaluateCost();
		Vertex operator +(const Vertex& v1) const;
		Vertex operator /(const float s);

		bool operator !=(const Vertex* v);
		bool operator ==(const Vertex* v);
	};
}

#endif //!VERTEX_H