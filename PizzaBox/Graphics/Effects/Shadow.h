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

		void Update();
		void OnResize();
	private:
		Shader * shader;
		ShadowFBO* fbo;
		std::string shaderName;

	};
}
#endif //!SHADOW_H

