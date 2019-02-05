#ifndef SHADOW_H
#define SHADOW_H

#include "../Shader.h"
#include "../FBO/ShadowFBO.h"
namespace PizzaBox {
	class Shadow
	{
	public:

		Shadow(std::string shaderName_);
		~Shadow();

		bool Initialize();
		void Destroy();

		void DoShadowProcessing(const std::vector<DirectionalLight*>& dirLights_, const Camera* camera_, GLuint diffuseTexture_, GLuint shadowMapTexture_);
		void OnResize();
	private:
		Shader * shader;
		ShadowFBO* fbo;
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

