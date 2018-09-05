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

		inline void EnableRotation(bool rotates_, float speed_ = 1.0f){
			if (rotates_ == false){
				rotateSpeed = 0.0f;
			} else {	//If rotates_ == ture
				rotateSpeed = speed_;
			}
		}

	private:
		GLuint skyboxVAO, skyboxVBO;
		std::string fileName;
		SkyBoxResource* file;
		float rotation;
		float rotateSpeed;
	};
}

#endif //!SKY_BOX_H
