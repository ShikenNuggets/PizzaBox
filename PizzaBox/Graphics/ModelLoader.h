#ifndef MODEL_LOADER_H
#define MODEL_LOADER_H

#include "Mesh.h"

namespace PizzaBox{
	class ModelLoader{
	public:
		static std::vector<Mesh*> LoadSimpleModel(std::string filePath_);
	};
}

#endif //!MODEL_LOADER_H