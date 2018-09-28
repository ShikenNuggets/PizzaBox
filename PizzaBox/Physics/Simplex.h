#ifndef SIMPLEX_H
#define SIMPLEX_H

#include "..\Math\Vector.h"
#include <vector>
#include "../Object/GameObject.h"
#include "../Graphics/Mesh.h"

namespace PizzaBox {
	class Simplex {
	public:
		Simplex(Mesh a_, Mesh b_, GameObject* aObject, GameObject* bObject);
		~Simplex();

		void Add(Vector3 point_);
		Vector3 Support(Vector3 d);
		Vector3 FarthestPoint(Mesh temp, Vector3 d);
		bool gjkCheckCollision();

		Vector3 lastAdded;
	private:
		std::vector<Vector3> points;
		Mesh a, b;
	};
}
#endif //!SIMPLEX_H