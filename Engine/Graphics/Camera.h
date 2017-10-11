#ifndef CAMERA_H
#define CAMERA_H

#include <glew.h>
#include "../Math/VaultMath.h"
#include "../Object/GameObject.h"
namespace Vault{
	class Camera : public Component {
	public:
		Camera(const Vector2& screenSize_);
		~Camera();
		bool Initialize(GameObject* go_);
		void Destroy();

		//Setters
		void SetPosition(const Vector3& position_);
		void SetRotation(const GLfloat yaw_, const GLfloat pitch_);
		//Getters
		Matrix4 GetViewMatrix() const;
		Matrix4 GetPerspective() const;
		Matrix4 GetOrthographic() const;

		Matrix4& GetProjectionMatrix();

		Vector3 position;
	private:
		const static Vector3 worldUpVector;

		Matrix4 projectionMatrix;
		
		Matrix4 perspective;
		Matrix4 orthographic;
		//Frustum
		GLfloat fieldOfView;
		GLfloat yaw;
		GLfloat pitch;
		GLfloat nearPlane;
		GLfloat farPlane;
		//Camera vectors
		Vector3 forwardVector;
		Vector3 upVector;
		Vector3 rightVector;

		Vector2 screenSize;

		void UpdateCameraVectors();
	};
}

#endif //!CAMERA_H