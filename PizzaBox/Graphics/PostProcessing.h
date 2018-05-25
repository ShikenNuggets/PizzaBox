#ifndef POST_PROCESSING_H
#define POST_PROCESSING_H
 
#include "Shader.h"
#include "Gaussian Blur\VerticalBlur.h"
#include "Gaussian Blur\HorizontalBlur.h"

namespace PizzaBox {
	class PostProcessing {
	public:
		static bool Initialize(std::string shaderName);
		static void Destroy();

		static void DoPostProcessing(unsigned int texture); 

		static void configResize();
	private:
		static Shader* screenShader;
		static std::string shadName;
		static unsigned int quadVAO, quadVBO;
		static HorizontalBlur*	hor, *hor2;
		static VerticalBlur*	ver, *ver2; 

		static void Start();
		static void End(); 
		static void CreateQuad();

		 
		//Delete unwanted compiler generated constructors, destructors and assignment operators
		PostProcessing() = delete;
		PostProcessing(const PostProcessing&) = delete;
		PostProcessing(PostProcessing&&) = delete;
		PostProcessing& operator=(const PostProcessing&) = delete;
		PostProcessing& operator=(PostProcessing&&) = delete;
		~PostProcessing() = delete; 
	}; 
}
#endif //!POST_PROCESSING_H