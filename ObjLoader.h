#pragma once
#include <vector>
#include "Engine\Math\Vector3.h"
/*
This file will read the file path of an OBJ file and then write the data out in vertices/uvs and normals
*/

namespace Vault {
	class ObjLoader
	{
	public:
		ObjLoader& operator=(const ObjLoader&) = delete; /// Move constructor
		ObjLoader& operator=(ObjLoader&&) = delete;      /// Move operator
		static std::vector<Vector3> vertices;
		static std::vector<Vector2> uvCoords;
		static std::vector<Vector3> normals;
		static bool loadOBJ(const char* path);
	};
}
