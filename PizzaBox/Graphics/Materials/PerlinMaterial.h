#ifndef PERLIN_MATERIAL_H
#define PERLIN_MATERIAL_H

#include "MeshMaterial.h"
#include "../Texture.h"
namespace PizzaBox {
	class PerlinMaterial : public MeshMaterial {

	public:
		PerlinMaterial(const std::string diffMap_, const std::string specMap_ = "", const std::string normalMap_ = "", float shiny_ = 32.0f,float speedMult_ = 5.0f,float offsetMult_ = 25.0f,bool textureIsMoving_ = true);

		virtual ~PerlinMaterial() override;

		virtual bool Initialize() override;
		virtual void Destroy() override;
		virtual void Render(const Camera* camera_, const Matrix4& model_, const std::vector<DirectionalLight*>& dirLights, const std::vector<PointLight*>& pointLights, const std::vector<SpotLight*>& spotLights) const;

		void Update() override;


		GLuint CreateNoise3D();
		GLuint Init3DNoiseTexture(int texSize, GLubyte* texPtr);
		
		double Noise1(double arg);
		double Noise2(double vec[2]);
		double Noise3(double vec[3]);
		double PerlinNoise2D(double x, double y, double alpha, double beta, int n);
		double PerlinNoise3D(double x, double y, double z, double alpha, double beta, int n);
		void Normalize2(double v[2]);
		void Normalize3(double v[3]);
		void InitNoise();
		void Make3DNoiseTexture();
		void SetNoiseFrequency(int frequency);

	private:
		float shininess;
		float time;
		float speedMult;
		float offsetMult;
		std::string diffuseMapName;
		std::string specularMapName;
		std::string normalMapName;
		Texture* diffuseMap;
		Texture* specularMap;
		Texture* normalMap;
		Vector3 noisePosition;
		bool textureIsMoving;
	};


}
#endif
