#ifndef MODEL_LOADER_H
#define MODEL_LOADER_H

#include <assimp/scene.h>
#include <assimp/Importer.hpp>
#include <assimp/postprocess.h>

#include "Mesh.h"

namespace PizzaBox{
	class ModelLoader{
	public:
		static std::vector<Mesh*> LoadSimpleModel(std::string filePath_);

	private:
		static void ProcessSimpleNode(const aiNode* node, const aiScene* scene, std::vector<Mesh*>& meshList_);
	};
}

#endif //!MODEL_LOADER_H