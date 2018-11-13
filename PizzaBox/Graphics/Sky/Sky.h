#ifndef SKY_H
#define SKY_H

#include "../Shader.h"
#include "../Camera.h"
#include "../LowLevel/Uniform.h"

namespace PizzaBox{
	class Sky{
	public:
		Sky(std::string shaderName_, float size_, float rotateSpeed_) : shaderName(shaderName_), shader(nullptr), size(size_), rotation(0.0f), rotateSpeed(rotateSpeed_), projectionMatrixID(nullptr), viewMatrixID(nullptr){}
		virtual ~Sky(){}

		virtual bool Initialize() = 0;
		virtual void Destroy() = 0;

		virtual void Render(Camera* camera_) = 0;

		inline void EnableRotation(bool rotates_, float speed_ = 1.0f){
			if(rotates_ == false){
				rotateSpeed = 0.0f;
			}else{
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

		Uniform* projectionMatrixID;
		Uniform* viewMatrixID;
	};
}

#endif //!SKY_H