#ifndef OBJ_LOADER_H
#define OBJ_LOADER_H

#include <vector>
#include "Math\Vector3.h"

namespace Vault{
	class ObjLoader{
	public:
		static std::vector<Vector3> vertices;
		static std::vector<Vector2> uvCoords;
		static std::vector<Vector3> normals;
		
		static bool LoadOBJ(std::string path_);
	private:
		static std::string previousLoadedFile;
	};
}

#endif //OBJ_LOADER_H