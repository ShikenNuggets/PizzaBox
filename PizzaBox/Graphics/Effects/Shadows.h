#ifndef SHADOWS_H
#define SHADOWS_H

#include <list>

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
	class SpotLight;
	class Shader;

	class Shadows{
	public:
		Shadows(const std::string& shaderName_, unsigned int resolution_ = 1024);
		~Shadows();

		bool Initialize();
		void Destroy();

		void Render(const std::vector<Camera*>& cams_, const std::vector<MeshRender*>& mrs_, const std::vector<AnimMeshRender*>& amrs_, const std::vector<DirectionalLight*>& dirs_, const std::vector<SpotLight*>& spots_);

	private:
		unsigned int shadowResolution;
		ShadowBox* box;

		//ShadowFBO* depthFBO;

		std::list<ShadowFBO*> depthFBOs;

		Shader* animDepthShader;
		Shader* depthShader;
		std::string animDepthShaderName;
		std::string depthShaderName;

		void ReserveFBOs(size_t numFBOs_);
	};
} 

#endif //!SHADOWS_H