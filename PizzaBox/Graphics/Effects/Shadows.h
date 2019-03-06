#ifndef SHADOWS_H
#define SHADOWS_H

#include "../FBO/ShadowFBO.h"
#include "../FBO/MainFBO.h"
#include "../LowLevel/Uniform.h"
#include "../../Math/Matrix.h"
#include "ShadowBox.h"

namespace PizzaBox {
	struct ShadowInfo{
		Matrix4 lightSpaceMatrix;
		GLuint depthMap;

	};
	class Shadows {
	public:
		Shadows(std::string shaderName_);
		~Shadows();

		bool Initialize();
		void Destroy();

		void Render(ShadowInfo& info, std::vector<class Camera*> cams, std::vector<class MeshRender*> mrs, std::vector<class AnimMeshRender*> amr, std::vector<class DirectionalLight*> dirs);

	private:
		ShadowBox* box;

		ShadowFBO* depthFBO; 
		// depth shader uniforms
		Uniform* modelMatrixID, *lightSpaceMatrixID; 

		class Shader* depthShader;
		std::string depthShaderName;
		 
	};

} 
#endif //!SHADOWS_H