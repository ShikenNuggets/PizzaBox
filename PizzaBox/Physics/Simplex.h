#ifndef SIMPLEX_H
#define SIMPLEX_H

#include "..\Math\Vector.h"
#include <deque>
#include "../Object/GameObject.h"
#include "../Graphics/Mesh.h"
#include "../Graphics/MeshRender.h"
#include "../Graphics/Vertex.h"

namespace PizzaBox {
	struct GJKResult{
		bool hit;
		Vector3 p0;
		Vector3 p1;
		float distanceSquared;
		int iterations;
	};

	enum class CollisionType{
		Point = 1,
		Line = 2,
		Triangle = 3,
		Tetrahedron = 4
	};

	class Simplex {
	public:
		Simplex(GameObject* aObject, GameObject* bObject);
		~Simplex();

		bool gjkCheckCollision(GJKResult& result_);

		Vector3 lastAdded;
	private:
		std::deque<Vector3> points;
		std::vector<Vector3> a, b;
		Vector3 aCenter, bCenter;

		bool Add(Vector3 d);
		Vector3 Support(Vector3 d);
		Vector3 FarthestPoint(std::vector<Vector3> temp, Vector3 d);

		int iterations;
		bool hit;
		CollisionType collisionType;
		Vector4 bc;
		
		Vector3 va;
		Vector3 vb;
		Vector3 vp;

		void gjkAnalyze(GJKResult& result_);
	};
}
#endif //!SIMPLEX_H