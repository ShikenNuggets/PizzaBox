#ifndef SHADOWS_BOX_H
#define SHADOWS_BOX_H

#include "Math/Vector.h"
#include "Math/Matrix.h"
#include <vector>

namespace PizzaBox {
	class ShadowBox {
	public:
		ShadowBox();
		~ShadowBox();
		
		void UpdateBox(const class Camera* cam);
		Vector3 GetCenter();
		 
		inline float GetWidth()  { return maxX - minX; }
		inline float GetHeight() { return maxY - minY; }
		inline float GetLength() { return maxZ - minZ; }

		inline void SetLightSpaceMatrix(Matrix4 lspm) { lightSpaceMatrix = lspm; }
	private:
		const float offset;  const float shadowDistance;
		const Vector4 up;  const Vector4 forward;
		float farHeight, farWidth, nearHeight, nearWidth;
		float maxX, minX, maxY, minY, maxZ, minZ;
		Matrix4 lightSpaceMatrix;

		std::vector<Vector4> CalculateFrustumVertices(Matrix4 rot, Vector3 forward, Vector3 Near, Vector3 Far);
		Vector4 CalculateLightSpaceFrustumCorner(Vector3 startPoint, Vector3 direction, float width);
		Matrix4 CalculateCameraRotationMatrix(const class Camera* cam);
	}; 
}
#endif //!SHADOWS_BOX_H

