#ifndef MODEL_H
#define MODEL_H

#include "Mesh.h"

namespace Vault {
	class Model {
	public:
		Model();
		virtual ~Model();

		void Render(Camera* camera_, GLuint shader_);
		void AddMesh(Mesh* mesh_);

		//Setters
		void SetPosition(Vector3 position_);
		//Setting the axis of rotation
		void SetRotation(Vector3 rotation_);
		//Setting the angle of rotation
		void SetAngle(float angle_);
		void SetScale(Vector3 scale_);

		//Getters
		Vector3 GetPosition() const;
		Vector3 GetRotation() const;
		float GetAngle() const;
		Vector3 GetScale() const;

	protected:
		std::vector<Mesh*> subMeshes;
		Vector3 position;
		Vector3 rotation;
		float angle;
		Vector3 scale;

		Vault::Matrix4 CalculateTransform();
	};
}
#endif // !MODEL_H
