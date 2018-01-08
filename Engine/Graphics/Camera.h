#ifndef CAMERA_H
#define CAMERA_H

#include <glew.h>

#include "../Math/Matrix4.h"
#include "../Object/GameObject.h"

namespace Vault{
	class Camera : public Component{
	public:
		enum RenderMode{
			Orthographic,
			Perspective
		};

		Camera();
		~Camera();

		bool Initialize(GameObject* go_) override;
		void Destroy() override;

		//Getters
		Matrix4& GetProjectionMatrix();
		Matrix4 GetViewMatrix() const;
		Matrix4 GetPerspective() const;
		Matrix4 GetOrthographic() const;
		//Setters
		void SetRenderMode(RenderMode switchMode);
	private:
		const static Vector3 worldUpVector;

		Matrix4 projectionMatrix, perspective, orthographic;
		//Frustum
		GLfloat fieldOfView, nearPlane, farPlane;

		RenderMode renderMode;
	};
}

#endif //!CAMERA_H