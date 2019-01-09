#ifndef SIMPLEX_H
#define SIMPLEX_H

#include "..\Math\Vector.h"
#include <deque>
#include "../Object/GameObject.h"
#include "../Graphics/Mesh.h"
#include "../Graphics/MeshRender.h"


namespace PizzaBox {
	class Simplex {
	public:
		Simplex(GameObject* aObject, GameObject* bObject);
		~Simplex();

		bool gjkCheckCollision();
		Vector3 Support(Vector3 d);
		Vector3 Support(Vector3 d, std::vector<Vector3> notThese);
		std::deque<Vector3> points;

		static Vector3 FarthestPoint(std::vector<Vector3> temp, Vector3 d);
		static Vector3 FarthestPoint(std::vector<Vector3> temp, Vector3 d, std::vector<Vector3> notThese);
		Vector3 GetCenter1();
		Vector3 GetCenter2();
	private:
		std::vector<Vector3> a, b;
		Vector3 aCenter, bCenter;

		bool Add(Vector3 d);
	};
}
#endif //!SIMPLEX_H