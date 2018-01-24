#ifndef OBJ_LOADER_H
#define OBJ_LOADER_H

#include <vector>

#include "../Math/Vector3.h"

namespace Vault{
	class ObjLoader{
	public:
		static std::vector<Vector3> vertices;
		static std::vector<Vector3> normals;
		static std::vector<Vector2> uvCoords;

		static bool LoadOBJ(const std::string path_);
	private:
		static std::string previousLoadedFile;

		static Vector3 CalculateNormal(const Vector3& v0, const Vector3& v1, const Vector3& v2);
	};
}

#endif //OBJ_LOADER_H