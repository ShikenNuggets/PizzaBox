#ifndef OBJ_LOADER_H
#define OBJ_LOADER_H

#include <vector>

#include "../Graphics/Mesh.h"
#include "../Math/Vector3.h"

namespace PizzaBox{
	class ObjLoader{
	public:
		static bool Load(const std::string path_, std::vector<Mesh*>* meshList_);
	private:
		static Vector3 CalculateNormal(const Vector3& v0, const Vector3& v1, const Vector3& v2);
	};
}

#endif //OBJ_LOADER_H