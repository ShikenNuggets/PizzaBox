#ifndef SKY_BOX_H
#define SKY_BOX_H

#include "Sky.h"
#include "SkyFile.h"

namespace PizzaBox{
	class SkyBox : public Sky{
	public:
		explicit SkyBox(std::string skyboxFile, std::string shaderName = "SkyBoxShader", float size = 1000.0f);
		~SkyBox();

		bool Initialize() override;
		void Destroy() override;

		void Render(Camera* camera) override;

	private:
		GLuint skyboxVAO, skyboxVBO;
		std::string fileName;
		SkyFile* file;
	};
}

#endif //!SKY_BOX_H
