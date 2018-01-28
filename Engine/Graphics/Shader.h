#ifndef SHADER_H
#define SHADER_H
#include "../Resource/Resource.h"
#include <string>
#include <vector>
namespace Vault{
	class Shader : public Resource{
	public:
		Shader(const std::string vsFilename, const std::string fsFilename, int numAttributes, ...);
		~Shader();

		bool Load() override;
		void Unload() override;

		unsigned int Program();
		void Use();
	private:
		const char* ReadTextFile(const char* fileName);
		void ReadCompileAttach(const std::string vsFilename, const std::string fsFilename);
		void Link();

		void ExploreUniforms();

		unsigned int shader;
		unsigned int vertShader;
		unsigned int fragShader;

		std::string fragmentFileName;

		std::vector<int> indexList;
		std::vector<char*> names;

		Shader(const Shader&) = delete;
		Shader(Shader&&) = delete;
		Shader& operator = (const Shader&) = delete;
		Shader& operator = (Shader&&) = delete;
	};
}

#endif //!SHADER_H