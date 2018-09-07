#ifndef SKY_H
#define SKY_H

#include "../Shader.h"
#include "../Camera.h"

namespace PizzaBox{
	class Sky{
	public:
		Sky(std::string shaderName_, float size_) : shaderName(shaderName_), shader(nullptr), size(size_){}
		virtual ~Sky(){}

		virtual bool Initialize() = 0;
		virtual void Destroy() = 0;

		virtual void Render(Camera* camera_) = 0;

	protected:
		std::string shaderName;
		Shader* shader;
		float size;
	};
}

#endif //!SKY_H