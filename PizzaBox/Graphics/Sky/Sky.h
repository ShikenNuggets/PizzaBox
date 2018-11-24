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
		inline void SetSize(float size_) { size = size_; }

		virtual GLuint GetSkyboxTexture() = 0;
	protected:
		std::string shaderName;
		Shader* shader;
		float size; 
		float rotation;
		float rotateSpeed;

		Uniform* projectionMatrixID;
		Uniform* viewMatrixID;

		float skyboxVertices[108] = {
			// Positions          
			-1.0f,  1.0f, -1.0f,					//Vertex 1
			-1.0f, -1.0f, -1.0f,					//Vertex 2
			1.0f, -1.0f, -1.0f,						//Vertex 3
			1.0f, -1.0f, -1.0f,						//Vertex 3
			1.0f,  1.0f, -1.0f,						//Vertex 4
			-1.0f,  1.0f, -1.0f,					//Vertex 1

			-1.0f, -1.0f,  1.0f,					//Vertex 5
			-1.0f, -1.0f, -1.0f,					//Vertex 2
			-1.0f,  1.0f, -1.0f,					//Vertex 1
			-1.0f,  1.0f, -1.0f,					//Vertex 1
			-1.0f,  1.0f,  1.0f,					//Vertex 6
			-1.0f, -1.0f,  1.0f,					//Vertex 5

			1.0f, -1.0f, -1.0f,						//Vertex 3
			1.0f, -1.0f,  1.0f,						//Vertex 7
			1.0f,  1.0f,  1.0f,						//Vertex 8
			1.0f,  1.0f,  1.0f,						//Vertex 8
			1.0f,  1.0f, -1.0f,						//Vertex 4
			1.0f, -1.0f, -1.0f,						//Vertex 3

			-1.0f, -1.0f,  1.0f,					//Vertex 5
			-1.0f,  1.0f,  1.0f,					//Vertex 6
			1.0f,  1.0f,  1.0f,						//Vertex 8
			1.0f,  1.0f,  1.0f,						//Vertex 8
			1.0f, -1.0f,  1.0f,						//Vertex 7
			-1.0f, -1.0f,  1.0f,					//Vertex 5

			-1.0f,  1.0f, -1.0f,					//Vertex 1
			1.0f,  1.0f, -1.0f,						//Vertex 4
			1.0f,  1.0f,  1.0f,						//Vertex 8
			1.0f,  1.0f,  1.0f,						//Vertex 8
			-1.0f,  1.0f,  1.0f,					//Vertex 6
			-1.0f,  1.0f, -1.0f,					//Vertex 1

			-1.0f, -1.0f, -1.0f,					//Vertex 2
			-1.0f, -1.0f,  1.0f,					//Vertex 5
			1.0f, -1.0f, -1.0f,						//Vertex 3
			1.0f, -1.0f, -1.0f,						//Vertex 3
			-1.0f, -1.0f,  1.0f,					//Vertex 5
			1.0f, -1.0f,  1.0f					    //Vertex 7
		};
	};
}

#endif //!SKY_H