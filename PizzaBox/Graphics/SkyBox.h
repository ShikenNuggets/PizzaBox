#ifndef SKY_BOX_H
#define SKY_BOX_H

#include "Shader.h"
#include "Camera.h"
#include <vector>

using namespace std;

namespace PizzaBox {
	class SkyBox {
	public:
		SkyBox();
		~SkyBox();

		bool Initialize(float size);
		void Destroy();

		void Render(Camera* camera);

	private:
		Shader* skyboxShader;
		vector<string> faces;
		unsigned int cubemapTexture, skyboxVAO, skyboxVBO;

		unsigned int SetUpCubeMap(vector<string> faces_);
	};
}

#endif //!SKY_BOX_H
