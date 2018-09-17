#ifndef SIMPLEX_H
#define SIMPLEX_H

#include "..\Math\Vector.h"
#include <vector>
#include "..\Graphics\Mesh.h"

namespace PizzaBox {
	class Simplex {
	public:
		Simplex();
		~Simplex();

		void Add(Vector3* point_);
		Vector3 Support(Mesh* a, Mesh* b, Vector3 d);
		Vector3 FarthestPoint(Mesh* a, Vector3 d);
	private:
		std::vector<Vector3*> points;
		Vector3* lastAdded;
	};
}
#endif //!SIMPLEX_H