#ifndef OBJ_LOADER_H
#define OBJ_LOADER_H

#include <vector>

#include "Engine\Math\Vector3.h"

namespace Vault{
	class ObjLoader{
	public:
		static std::vector<Vector3> vertices;
		static std::vector<Vector2> uvCoords;
		static std::vector<Vector3> normals;
		
		static bool LoadOBJ(const char* path);
	private:
		ObjLoader& operator=(const ObjLoader&) = delete; /// Move constructor
		ObjLoader& operator=(ObjLoader&&) = delete;      /// Move operator
	};
}

#endif //OBJ_LOADER_H