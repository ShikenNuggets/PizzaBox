#ifndef SHADER_H
#define SHADER_H

#include <string>

namespace Vault{
	class Shader{
	public:
		Shader(const std::string vsFilename, const std::string fsFilename, int numAttributes, ...);
		~Shader();
		unsigned int Program();
		void Use();
	private:
		Shader(const Shader&) = delete;
		Shader(Shader&&) = delete;
		Shader& operator = (const Shader&) = delete;
		Shader& operator = (Shader&&) = delete;

		const char* ReadTextFile(const char* fileName);
		void ReadCompileAttach(const std::string vsFilename, const std::string fsFilename);
		void Link();

		void ExploreUniforms();

		unsigned int shader;
		unsigned int vertShader;
		unsigned int fragShader;
	};
}

#endif //!SHADER_H