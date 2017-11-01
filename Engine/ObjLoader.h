#ifndef OBJ_LOADER_H
#define OBJ_LOADER_H

#include <vector>

#include "Math/Vector3.h"

namespace Vault{
	class ObjLoader{
	public:
		static std::vector<Vector3> vertices;
		static std::vector<Vector3> normals;
		static std::vector<Vector2> uvCoords;
		
		static bool LoadOBJ(std::string path_);
	private:
		static std::string previousLoadedFile;

		static Vector3 ReadVertex(std::string vertexLine_);
		static Vector3 ReadNormal(std::string normalLine_);
		static Vector2 ReadUV(std::string uvLine_);
		static void ReadIndices(std::string indexLine_);
	};
}

#endif //OBJ_LOADER_H