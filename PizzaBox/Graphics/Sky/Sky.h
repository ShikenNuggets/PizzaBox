#ifndef SKY_H
#define SKY_H

#include "../Shader.h"
#include "../Camera.h"

namespace PizzaBox{
	class Sky{
	public:
		Sky(std::string shaderName_, float size_, float rotateSpeed_) : shaderName(shaderName_), shader(nullptr), size(size_), rotation(0.0f), rotateSpeed(rotateSpeed_){}
		virtual ~Sky(){}

		virtual bool Initialize() = 0;
		virtual void Destroy() = 0;

		virtual void Render(Camera* camera_) = 0;

		inline void EnableRotation(bool rotates_, float speed_ = 1.0f) {
			if (rotates_ == false) {
				rotateSpeed = 0.0f;
			} else {	//If rotates_ == ture
				rotateSpeed = speed_;
			}
		}
		virtual GLuint GetSkyboxTexture() = 0;
	protected:
		std::string shaderName;
		Shader* shader;
		float size; 
		float rotation;
		float rotateSpeed;
	};
}

#endif //!SKY_H