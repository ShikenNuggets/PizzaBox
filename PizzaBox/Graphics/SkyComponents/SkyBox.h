#ifndef SKY_BOX_H
#define SKY_BOX_H

#include "Sky.h"
#include <vector>

using namespace std;

namespace PizzaBox {
	class SkyBox : public Sky {
	public:
		SkyBox(string skyboxFile);
		~SkyBox();

		bool Initialize(float size = 1000.0f, string shaderName = "SkyBoxShader") override;
		void Destroy() override;

		void Render(Camera* camera) override;

		

	private:
		unsigned int cubemapTexture, skyboxVAO, skyboxVBO;
	};
}

#endif //!SKY_BOX_H
