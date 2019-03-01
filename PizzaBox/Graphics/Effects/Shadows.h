#ifndef SHADOWS_H
#define SHADOWS_H

#include "../FBO/ShadowFBO.h"
#include "../LowLevel/Uniform.h"

namespace PizzaBox {
	class Shadows {
	public:
		Shadows(std::string shaderName_, std::string shadowShaderName_);
		~Shadows();

		bool Initialize();
		void Destroy();

		GLuint Render(std::vector<class Camera*> cams, std::vector<class MeshRender*> mrs, GLuint texture); 
	private:
		ShadowFBO* fbo;
		Uniform* modelMatrixID;
		Uniform* lightSpaceMatrixID;
		class Shader* depthShader, *shadowShader;
		std::string depthShaderName, shadowShaderName;

	};

} 
#endif //!SHADOWS_H