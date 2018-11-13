#ifndef MERGE_SKY_BOX_H
#define MERGE_SKY_BOX_H

#include "Sky.h"
#include "SkyBoxResource.h"
#include "../LowLevel/VAO.h"
#include "../LowLevel/Buffer.h"

namespace PizzaBox{
	class MergeSkyBox : public Sky{
	public:
		explicit MergeSkyBox(std::string skyboxFile, std::string skyboxFile2, std::string shaderName = "MergeSkyBoxShader", float size = 1000.0f, float rotateSpeed_ = 0.0f);
		virtual ~MergeSkyBox() override;

		bool Initialize() override;
		void Destroy() override;

		void Render(Camera* camera) override;
		void BindTexture();
		GLuint GetSkyboxTexture() override;

	private:
		VAO vao;
		Buffer vbo;
		std::string fileName, fileName2;
		SkyBoxResource* file, *file2;
		float time;

		Uniform* blendFactorID;
		Uniform* skybox1ID;
		Uniform* skybox2ID;
	};
}
#endif //!MERGE_SKY_BOX_H