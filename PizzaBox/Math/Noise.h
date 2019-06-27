#ifndef PERLIN_NOISE_H
#define PERLIN_NOISE_H

#include <glew.h>

namespace PizzaBox{
	class Vector2;
	class Vector3;
	class Noise{
	public:
		static GLuint CreateNoise3D();

	private:
		
		static GLuint Init3DNoiseTexture(int texSize, GLubyte* texPtr);
		static void Make3DNoiseTexture();
		static void SetNoiseFrequency(int frequency);

		static float Noise1(float arg);
		static float Noise2(const Vector2& vec);
		static float Noise3(const Vector3& vec);
		static float PerlinNoise2D(const Vector2& v, float alpha, float beta, int n);
		static float PerlinNoise3D(const Vector3& v, float alpha, float beta, int n);
		static void InitNoise();
	private:
		static bool start;
		static int B;
		static int BM;

		static int p[514];
		static float g1[514];
		static Vector2 g2[514];
		static Vector3 g3[514];

		static constexpr int noiseTextureSize = 128;
		static GLubyte* Noise3DTexPtr;

		static constexpr float SCurve(float t_);
		static constexpr float Lerp(float t_, float a_, float b_);
		static const void Setup(float& t_, float vec, int& b0, int& b1, float& r0, float& r1);
	};
}

#endif //!PERLIN_MATERIAL_H