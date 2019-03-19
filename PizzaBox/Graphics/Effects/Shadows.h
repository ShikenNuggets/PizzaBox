#ifndef SHADOWS_H
#define SHADOWS_H

#include "ShadowBox.h"
#include "Graphics/FBO/ShadowFBO.h"
#include "Graphics/FBO/MainFBO.h"
#include "Graphics/LowLevel/Uniform.h"
#include "Math/Matrix.h"

namespace PizzaBox{
	//Forward declarations
	class Camera;
	class MeshRender;
	class AnimMeshRender;
	class DirectionalLight;
	class Shader;

	struct ShadowInfo{
		Matrix4 lightSpaceMatrix;
		GLuint depthMap;
	};

	class Shadows{
	public:
		Shadows(const std::string& shaderName_, unsigned int resolution_ = 1024);
		~Shadows();

		bool Initialize();
		void Destroy();

		void Render(ShadowInfo& info_, const std::vector<Camera*>& cams_, const std::vector<MeshRender*>& mrs_, const std::vector<AnimMeshRender*>& amrs_, const std::vector<DirectionalLight*>& dirs_);

	private:
		unsigned int shadowResolution;
		ShadowBox* box;

		ShadowFBO* depthFBO;

		Shader* animDepthShader;
		Shader* depthShader;
		std::string animDepthShaderName;
		std::string depthShaderName;
	};
} 

#endif //!SHADOWS_H