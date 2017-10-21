#ifndef CAMERA_H
#define CAMERA_H

#include <glew.h>
#include "../Math/VaultMath.h"
#include "../Object/GameObject.h"
namespace Vault{
	class Camera : public Component {
	public:
		Camera();
		~Camera();
		bool Initialize(GameObject* go_);
		void Destroy();

		//Setters
		void SetRotation(const GLfloat yaw_, const GLfloat pitch_);
		//Getters
		Matrix4 GetViewMatrix() const;
		Matrix4 GetPerspective() const;
		Matrix4 GetOrthographic() const;

		Matrix4& GetProjectionMatrix();

		Vector3 position;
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