#ifndef CAMERA_H
#define CAMERA_H

#include <glew.h>

#include "../Math/VaultMath.h"
#include "../Object/GameObject.h"

namespace Vault{
	class Camera : public Component{
	public:
		Camera();
		~Camera();

		bool Initialize(GameObject* go_);
		void Destroy();

		//Getters
		Matrix4 GetProjectionMatrix();
		Matrix4 GetViewMatrix() const;
		Matrix4 GetPerspective() const;
		Matrix4 GetOrthographic() const;
		//Setters
		void SetRotation(const GLfloat yaw_, const GLfloat pitch_);
	private:
		const static Vector3 worldUpVector;

		Matrix4 projectionMatrix, perspective, orthographic;
		//Frustum
		GLfloat fieldOfView;
		GLfloat yaw, pitch;
		GLfloat nearPlane, farPlane;

		void UpdateCameraVectors();
	};
}

#endif //!CAMERA_H