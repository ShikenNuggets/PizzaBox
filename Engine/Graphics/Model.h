#ifndef MODEL_HM
#define MODEL_H
#include "Mesh.h"
#include "../Resource/Resource.h"

namespace Vault {
	class Model : public Resource {
	public:
		std::vector<Mesh*> subMesh;
		int i = 1;
		Model(std::string filePath);
		~Model();
		void Load();
		void Unload();
	private:
		
	};
}
#endif //!MODEL_H

