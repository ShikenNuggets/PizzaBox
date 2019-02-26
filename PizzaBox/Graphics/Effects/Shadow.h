#ifndef SHADOW_H
#define SHADOW_H

#include "../Shader.h"
#include "../FBO/MainFBO.h"
namespace PizzaBox {
	class Shadow {
	public:

		Shadow(std::string shaderName_);
		~Shadow();

		bool Initialize();
		void Destroy();

		GLuint DoShadowProcessing(const std::vector<DirectionalLight*>& dirLights_, const Camera* camera_, GLuint diffuseTexture_, GLuint shadowMapTexture_);
	private:
		Shader * shader;
		MainFBO* fbo;
		std::string shaderName;

		Uniform* projectionMatrixID;
		Uniform* viewMatrixID;
		Uniform* lightSpaceMatrixID;
		Uniform* modelMatrixID;
		Uniform* viewPosID;
		std::vector<Uniform*> lightPosID;
		Uniform* dirLightCountID;
	};
}
#endif //!SHADOW_H

