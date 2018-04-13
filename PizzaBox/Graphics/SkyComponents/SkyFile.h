#ifndef SKY_FILE_H
#define SKY_FILE_H

#include "../../Resource/Resource.h"
#include <vector>

namespace PizzaBox {
	class SkyFile : public Resource {
	public:
		explicit SkyFile(const std::string fileName_);
		~SkyFile();

		bool Load() override;
		void Unload() override;

		unsigned int textureID;
	private: 
	};

}
#endif //!SKY_FILE_H