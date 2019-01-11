#ifndef SIMPLEX_H
#define SIMPLEX_H

#include "..\Math\Vector.h"
#include <deque>
#include "../Object/GameObject.h"
#include "../Graphics/Mesh.h"
#include "../Graphics/MeshRender.h"


namespace PizzaBox {
	struct WeightedPoint {
		Vector3 position;
		float weightedDistance;
		WeightedPoint(Vector3 pos_, Vector3 d) : position(pos_){
			float dot = Vector3::Dot(pos_, d);
			weightedDistance = dot * pos_.Magnitude();
		}
		bool operator==(WeightedPoint p2) {
			return position == p2.position;
		}
	};

	class Simplex {
	public:
		Simplex(GameObject* aObject, GameObject* bObject);
		~Simplex();

		bool gjkCheckCollision();
		Vector3 Support(Vector3 d);
		Vector3 Support(Vector3 d, std::deque<Vector3> notThese);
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