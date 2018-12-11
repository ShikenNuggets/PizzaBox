#ifndef GRASS_SIMULATION_H


#define GRASS_SIMULATION_H

#include "../../Graphics/Materials/MeshMaterial.h"
namespace PizzaBox {
	class GrassSimulation :public Component
	{
	public:
		GrassSimulation(const std::string diffMap_ = "GrassTexture", const std::string specMap_ = "", const std::string normalMap_ = "", const int grassAmount_ = 1, const float shiny_ = 32.0f, const float x_sway_ = 0.5f, const float y_sway_ = 0.3f, const float z_sway_ = 0.1f, const float frequency_ = 0.025f);
		virtual ~GrassSimulation() override;
		virtual bool Initialize(class GameObject* go_) override;
		virtual void Destroy() override;
		void GenerateField();

	private:
		float x_sway;
		float y_sway;
		float z_sway;
		float frequency;
		float shininess;
		int grassAmount;
		std::string diffuseMapName;
		std::string specularMapName;
		std::string normalMapName;
		GameObject* grassField;
	};

	

}
#endif // !GRASS_SIMULATION_H