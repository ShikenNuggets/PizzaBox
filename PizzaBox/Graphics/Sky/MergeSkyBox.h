#ifndef MERGE_SKY_BOX_H
#define MERGE_SKY_BOX_H

#include "Sky.h"
#include "SkyBoxResource.h"

namespace PizzaBox {
	class MergeSkyBox : public Sky {
	public:
		explicit MergeSkyBox(std::string skyboxFile, std::string skyboxFile2, std::string shaderName = "MergeSkyBoxShader", float size = 1000.0f);
		~MergeSkyBox();

		bool Initialize() override;
		void Destroy() override;

		void Render(Camera* camera) override;
		void BindTexture();

		inline void EnableRotation(bool rotates_, float speed_ = 1.0f) {
			if (rotates_ == false) {
				rotateSpeed = 0.0f;
			}
			else {	//If rotates_ == ture
				rotateSpeed = speed_;
			}
		}

	private:
		GLuint skyboxVAO, skyboxVBO;
		std::string fileName, fileName2;
		SkyBoxResource* file, *file2;
		float time; 
		float rotation;
		float rotateSpeed;
	};
}
#endif //!MERGE_SKY_BOX_H