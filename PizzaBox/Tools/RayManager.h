#ifndef RAY_MANAGER_H
#define RAY_MANAGER_H


#include "../Graphics/LowLevel/Uniform.h"
#include "../Graphics/LowLevel/Buffer.h"
#include "../Graphics/LowLevel/VAO.h"
#include "../Graphics/Shader.h"
#include "../Graphics/Camera.h"
#include <map>
#include <vector>
namespace PizzaBox {
	struct RayCastRender {
		Vector3 vertices[2];		// air quotes "vertices"
		Color rayColor;
		// constructor
		RayCastRender(Vector3 startPoint, Vector3 endPoint, Color color_) : rayColor(color_) {
			vertices[0] = startPoint; 
			vertices[1] = endPoint;
		}
	};
	 
	class RayManager {
	public:
		RayManager();
		~RayManager();

		bool Initialize();
		void Destroy();

		void Render(Camera* cam);
		void AddRay(RayCastRender ray_, RayMode mode);
		void ClearPermanent();
		/*//Delete unwanted compiler generated constructors, destructor and assignment operators
		RayManager() = delete;
		RayManager(const RayManager&) = delete;
		RayManager(RayManager&&) = delete;
		RayManager& operator=(const RayManager&) = delete;
		RayManager& operator=(RayManager&&) = delete;
		~RayManager() = delete;*/
	private:
		Uniform *projectionMatrixID, *viewMatrixID, *colorID; 
		Shader* rayShader;
		std::string rayShaderName;
		VAO vao;
		Buffer vbo;

		std::map<RayMode, std::vector<RayCastRender>> rays;
	};
}
#endif //!RAY_MANAGER_H