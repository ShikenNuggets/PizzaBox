#ifndef MODEL_HM
#define MODEL_H

#include "../Resource/Resource.h"
#include "Mesh.h"

namespace Vault{
	class Model : public Resource {
	public:
		explicit Model(const std::string filePath_);
		~Model();

		std::vector<Mesh*> meshList;

		bool Load() override;
		void Unload() override;
	};
}

#endif //!MODEL_H