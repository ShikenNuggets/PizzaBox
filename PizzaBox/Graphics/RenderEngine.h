#ifndef RENDER_ENGINE_H
#define RENDER_ENGINE_H

#include <vector>

#include "../Core/Window.h"
#include "Color.h" 
#include "FBO/MultisampleFBO.h"
#include "FBO/MainFBO.h"
#include "Camera.h"
#include "MeshRender.h"
#include "Text/TextRender.h"
#include "Lighting/DirectionalLight.h"
#include "Lighting/PointLight.h"
#include "Lighting/SpotLight.h"
#include "../Particles/ParticleSystem.h"
namespace PizzaBox{ 
	class RenderEngine{
	public:
		static bool Initialize();
		static void Destroy();

		static void RegisterCamera(Camera* cam_);
		static void RegisterMeshRender(MeshRender* mr_);
		static void RegisterTextRender(TextRender* tr_);
		static void RegisterDirectionalLight(DirectionalLight* dir_);
		static void RegisterPointLight(PointLight* point_);
		static void RegisterSpotLight(SpotLight* spot_);
		static void RegisterParticleSystem(ParticleSystem* sys_);

		static void UnregisterCamera(Camera* cam_);
		static void UnregisterMeshRender(MeshRender* mr_);
		static void UnregisterTextRender(TextRender* tr_);
		static void UnregisterDirectionalLight(DirectionalLight* dir_);
		static void UnregisterPointLight(PointLight* point_);
		static void UnregisterSpotLight(SpotLight* spot_);
		static void UnregisterParticleSystem(ParticleSystem* sys_);

		static void Render();

		static ScreenCoordinate ScreenSize();
		static Color baseAmbient;

		static void OnResize(const int, const int);
		static bool GetWindowFullscreen();
		static void SetWindowFullscreen(bool fullscreen_);
		static void SetWindowResolution(ScreenCoordinate sc_);
		static void SetWindowResolution(unsigned int w_, unsigned int h_);
		static void SetWindowBorderless(bool borderless_);

		static void ShowCursor(bool show_);

	private:
		static std::vector<Camera*> cams;
		static std::vector<MeshRender*> mrs;
		static std::vector<TextRender*> trs;
		static std::vector<DirectionalLight*> dirs;
		static std::vector<PointLight*> points;
		static std::vector<SpotLight*> spots;
		static std::vector<ParticleSystem*> pSystems;

		//Delete unwanted compiler generated constructors, destructors and assignment operators
		RenderEngine() = delete;
		RenderEngine(const RenderEngine&) = delete;
		RenderEngine(RenderEngine&&) = delete;
		RenderEngine& operator=(const RenderEngine&) = delete;
		RenderEngine& operator=(RenderEngine&&) = delete;
		~RenderEngine() = delete;

		static Window* window;
		static ScreenCoordinate screenSize; 

		static void ClearScreen();
		static void SetClearColor(Color color);
		 
		static MultisampleFBO* MSfbo;	//Multisampling FBO
		static MainFBO* fbo;	//Post-Processing FBO
	};
}

#endif //!RENDER_ENGINE_H