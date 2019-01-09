#ifndef RAY_MANAGER_H
#define RAY_MANAGER_H

#include <vector>
#include "../Graphics/LowLevel/Uniform.h"
#include "../Graphics/LowLevel/Buffer.h"
#include "../Graphics/LowLevel/VAO.h"
#include "../Graphics/Shader.h"
#include "../Graphics/Camera.h"

namespace PizzaBox {
	struct RayCastRender {
		Vector3 rayStart, rayEnd;
		Color rayColor;
		// constructor
		RayCastRender(Vector3 startPoint, Vector3 endPoint, Color color_) : rayStart(startPoint), rayEnd(endPoint), rayColor(color_) {  }
	};

	class RayManager {
	public:
		RayManager();
		~RayManager();

		bool Initialize();
		void Destroy();

		void Render(Camera* cam);
		void AddRay(RayCastRender ray_);

		//Delete unwanted compiler generated constructors, destructor and assignment operators
		/*RayManager() = delete;
		RayManager(const RayManager&) = delete;
		RayManager(RayManager&&) = delete;
		RayManager& operator=(const RayManager&) = delete;
		RayManager& operator=(RayManager&&) = delete;
		~RayManager() = delete;*/
	private:
		Uniform *projectionMatrixID, *viewMatrixID, *colorID;
		std::vector<RayCastRender> rays;
		Shader* rayShader;
		std::string rayShaderName;
		VAO vao;
		Buffer vbo;
	};
}
#endif //!RAY_MANAGER_H