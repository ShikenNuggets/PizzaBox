#ifndef SKY_BOX_H
#define SKY_BOX_H

#include "Sky.h"
#include "SkyBoxResource.h"

namespace PizzaBox{
	class SkyBox : public Sky {
	public:
		explicit SkyBox(std::string skyboxFile, std::string shaderName = "SkyBoxShader", float size = 1000.0f, float rotateSpeed_ = 0.0f);
		~SkyBox();

		bool Initialize() override;
		void Destroy() override;

		void Render(Camera* camera) override; 
		GLuint GetSkyboxTexture() override;
	private:
		GLuint skyboxVAO, skyboxVBO;
		std::string fileName;
		SkyBoxResource* file;
	};
}

#endif //!SKY_BOX_H
