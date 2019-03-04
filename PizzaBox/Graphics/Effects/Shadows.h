#ifndef SHADOWS_H
#define SHADOWS_H

#include "../FBO/ShadowFBO.h"
#include "../FBO/MainFBO.h"
#include "../LowLevel/Uniform.h"

namespace PizzaBox {
	class Shadows {
	public:
		Shadows(std::string shaderName_);
		~Shadows();

		bool Initialize();
		void Destroy();

		GLuint Render(std::vector<class Camera*> cams, std::vector<class MeshRender*> mrs, std::vector<class AnimMeshRender*> amr, std::vector<class DirectionalLight*> dirs);
	private:
		ShadowFBO* depthFBO; 
		// depth shader uniforms
		Uniform* modelMatrixID, *lightSpaceMatrixID; 
		class Shader* depthShader;
		std::string depthShaderName;

	};

} 
#endif //!SHADOWS_H