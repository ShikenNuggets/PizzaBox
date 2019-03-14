#ifndef MERGE_SKY_BOX_H
#define MERGE_SKY_BOX_H

#include "Sky.h"
#include "SkyBoxResource.h"
#include "../LowLevel/VAO.h"
#include "../LowLevel/Buffer.h"

namespace PizzaBox{
	class MergeSkyBox : public Sky{
	public:
		explicit MergeSkyBox(std::string skyboxFile, std::string skyboxFile2, float size = 1000.0f, float rotateSpeed_ = 0.0f, std::string shaderName = "MergeSkyBoxShader");
		virtual ~MergeSkyBox() override;

		bool Initialize() override;
		void Destroy() override;

		void Render(Camera* camera) override; 
		GLuint GetSkyboxTexture() override;

	private: 
		std::string fileName, fileName2;
		SkyBoxResource* file, *file2;
		float time;

		Uniform* blendFactorID;
		Uniform* skybox1ID;
		Uniform* skybox2ID;

		void BindTexture();
	};
}
#endif //!MERGE_SKY_BOX_H