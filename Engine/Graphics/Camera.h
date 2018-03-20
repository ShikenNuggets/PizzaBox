#ifndef CAMERA_H
#define CAMERA_H

#include <glew.h>

#include "../Math/Matrix4.h"
#include "../Object/GameObject.h"
#include "ViewportRect.h"

namespace Vault{
	class Camera : public Component{
	public:
		enum class RenderMode{
			Orthographic,
			Perspective
		};

		Camera();
		~Camera();

		bool Initialize(GameObject* go_) override;
		void Destroy() override;

		void Reset();

		//Getters
		Matrix4& GetProjectionMatrix();
		Matrix4 GetViewMatrix() const;
		Matrix4 GetPerspective() const;
		Matrix4 GetOrthographic() const;
		ViewportRect GetViewportRect() const;
		//Setters
		void SetRenderMode(const RenderMode switchMode);
		void SetViewportRect(const ViewportRect& vr_);
	private:
		Matrix4 perspective, orthographic;
		Matrix4& projectionMatrix;
		//Frustum
		GLfloat fieldOfView, nearPlane, farPlane;

		RenderMode renderMode;
		ViewportRect viewportRect;
	};
}

#endif //!CAMERA_H