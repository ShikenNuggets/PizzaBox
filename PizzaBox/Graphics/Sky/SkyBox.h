#ifndef SKY_BOX_H
#define SKY_BOX_H

#include "Sky.h"
#include "SkyBoxResource.h"
#include "Graphics/LowLevel/VAO.h"
#include "Graphics/LowLevel/Buffer.h"

namespace PizzaBox{
	class SkyBox : public Sky{
	public:
		explicit SkyBox(std::string skyboxFile, float size = 1000.0f, float rotateSpeed_ = 0.0f, std::string shaderName = "SkyBoxShader");
		virtual ~SkyBox() override;

		bool Initialize() override;
		void Destroy() override;

		void Render(Camera* camera) override; 
		GLuint GetSkyboxTexture() override; 
	private: 
		std::string fileName;
		SkyBoxResource* file; 
	};
}

#endif //!SKY_BOX_H
