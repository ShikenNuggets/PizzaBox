#ifndef POST_PROCESSING_H
#define POST_PROCESSING_H


#include "Shader.h"

namespace PizzaBox {
	class PostProcessing {
	public:
		static void Initialize(std::string shaderName);
		static void Destroy();

		static void DoPostProcessing(unsigned int texture);
		static void CreateQuad();

		static Shader* screenShader;
	private:
		static void Start();
		static void End();
		 
		static std::string shadName;
		static unsigned int quadVAO, quadVBO;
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