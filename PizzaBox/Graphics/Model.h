#ifndef MODEL_HM
#define MODEL_H

#include "../Resource/Resource.h"
#include "Mesh.h"

namespace PizzaBox{
	class Model : public Resource {
	public:
		explicit Model(const std::string filePath_);
		~Model();

		std::vector<Mesh*> meshList;

		std::vector<Vector3> combinedVertexList;
		Vector3 center;
		bool Load() override;
		void Unload() override;
	};
}

#endif //!MODEL_H