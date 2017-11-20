#ifndef SHADER_H
#define SHADER_H

namespace Vault{
	class Shader{
	public:
		Shader(const char *vsFilename, const char *fsFilename, int numAttributes, ...);
		~Shader();
		unsigned int Program();
		void Use();
	private:
		Shader(const Shader&) = delete;
		Shader(Shader&&) = delete;
		Shader& operator = (const Shader&) = delete;
		Shader& operator = (Shader&&) = delete;

		char* ReadTextFile(const char *fileName);
		void ReadCompileAttach(const char *vsFilename, const char *fsFilename);
		void Link();

		void ExploreUniforms();

		unsigned int shader;
		unsigned int vertShader;
		unsigned int fragShader;
	};
}

#endif //!SHADER_H