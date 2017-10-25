#ifndef CAMERA_H
#define CAMERA_H

#include <glew.h>
#include "../Math/VaultMath.h"
#include "../Object/GameObject.h"
namespace Vault{
	class Camera : public Component {
	public:
		enum RenderMode
		{
			Orthographic,
			Perspective
		};
		Camera();
		~Camera();
		bool Initialize(GameObject* go_);
		void Destroy();

		//Setters
		void SetRotation(const GLfloat yaw_, const GLfloat pitch_);
		void SetRenderMode(RenderMode switchMode);
		//Getters
		Matrix4 GetViewMatrix() const;
		Matrix4 GetPerspective() const;
		Matrix4 GetOrthographic() const;
		Matrix4& GetProjectionMatrix();
	private:
		const static Vector3 worldUpVector;

		Matrix4 projectionMatrix, perspective, orthographic;
		//Frustum
		GLfloat fieldOfView, nearPlane, farPlane;
		GLfloat yaw, pitch;

		RenderMode renderMode;

		void UpdateCameraVectors();
	};
}

#endif //!CAMERA_H