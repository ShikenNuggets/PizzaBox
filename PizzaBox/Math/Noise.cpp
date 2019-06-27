#include "Noise.h"

#include "Tools/Random.h"
#include "Tools/Debug.h"
#include "Vector.h"

using namespace PizzaBox;

GLuint Noise::CreateNoise3D(){
	Make3DNoiseTexture();
	return Init3DNoiseTexture(noiseTextureSize, Noise3DTexPtr);
}

GLuint Noise::Init3DNoiseTexture(int texSize, GLubyte* texPtr){
	GLuint texture;
	glGenTextures(1, &texture);

	glTexParameterf(GL_TEXTURE_3D, GL_TEXTURE_WRAP_S, GL_REPEAT);
	glTexParameterf(GL_TEXTURE_3D, GL_TEXTURE_WRAP_T, GL_REPEAT);
	glTexParameterf(GL_TEXTURE_3D, GL_TEXTURE_WRAP_R, GL_REPEAT);
	glTexParameterf(GL_TEXTURE_3D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	glTexParameterf(GL_TEXTURE_3D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	glTexImage3D(GL_TEXTURE_3D, 0, GL_RGBA, texSize, texSize, texSize, 0, GL_RGBA, GL_UNSIGNED_BYTE, texPtr);

	free(texPtr);

	return texture;
}

void Noise::SetNoiseFrequency(int frequency){
	start = true;
	B = frequency;
	BM = B - 1;
}

float Noise::Noise1(float arg){
	if(start){
		start = false;
		InitNoise();
	}

	int bx0, bx1;
	float rx0, rx1, t;

	Setup(t, arg, bx0, bx1, rx0, rx1);

	float sx = SCurve(rx0);
	float u = rx0 * g1[p[bx0]];
	float v = rx1 * g1[p[bx1]];

	return Lerp(sx, u, v);
}

float Noise::Noise2(const Vector2& vec){
	if(start){
		start = false;
		InitNoise();
	}

	int bx0, bx1, by0, by1;
	float rx0, rx1, ry0, ry1, t;

	Setup(t, vec.x, bx0, bx1, rx0, rx1);
	Setup(t, vec.y, by0, by1, ry0, ry1);

	int b00 = p[p[bx0] + by0];
	int b10 = p[p[bx1] + by0];
	int b01 = p[p[bx0] + by1];
	int b11 = p[p[bx1] + by1];

	float sx = SCurve(rx0);
	float sy = SCurve(ry0);

	float u = Vector2::Dot(g2[b00], Vector2(rx0, ry0));
	float v = Vector2::Dot(g2[b10], Vector2(rx1, ry0));
	float a = Lerp(sx, u, v);

	u = Vector2::Dot(g2[b01], Vector2(ry0, ry1));
	v = Vector2::Dot(g2[b11], Vector2(rx1, ry1));
	float b = Lerp(sx, u, v);

	return Lerp(sy, a, b);
}

float Noise::Noise3(const Vector3& vec){
	if(start){
		start = false;
		InitNoise();
	}

	int bx0, bx1, by0, by1, bz0, bz1;
	float rx0, rx1, ry0, ry1, rz0, rz1, t;

	Setup(t, vec[0], bx0, bx1, rx0, rx1);
	Setup(t, vec[1], by0, by1, ry0, ry1);
	Setup(t, vec[2], bz0, bz1, rz0, rz1);

	int b00 = p[p[bx0] + by0];
	int b10 = p[p[bx1] + by0];
	int b01 = p[p[bx0] + by1];
	int b11 = p[p[bx1] + by1];

	t = SCurve(rx0);
	float sy = SCurve(ry0);
	float sz = SCurve(rz0);

	float u = Vector3::Dot(g3[b00 + bz0], Vector3(rx0, ry0, rz0));
	float v = Vector3::Dot(g3[b10 + bz0], Vector3(rx1, ry0, rz0));
	float a = Lerp(t, u, v);

	u = Vector3::Dot(g3[b01 + bz0], Vector3(rx0, ry1, rz0));
	v = Vector3::Dot(g3[b11 + bz0], Vector3(rx1, ry1, rz0));
	float b = Lerp(t, u, v);

	float c = Lerp(sy, a, b);

	u = Vector3::Dot(g3[b00 + bz1], Vector3(rx0, ry0, rz1));
	v = Vector3::Dot(g3[b10 + bz1], Vector3(rx1, ry0, rz1));
	a = Lerp(t, u, v);

	u = Vector3::Dot(g3[b01 + bz1], Vector3(rx0, ry1, rz1));
	v = Vector3::Dot(g3[b11 + bz1], Vector3(rx1, ry1, rz1));
	b = Lerp(t, u, v);

	float d = Lerp(sy, a, b);

	return Lerp(sz, c, d);
}

float Noise::PerlinNoise2D(const Vector2& v, float alpha, float beta, int n){
	float sum = 0;
	float scale = 1;
	Vector2 p = v;

	for(int i = 0; i < n; i++){
		float val = Noise2(p);
		sum += val / scale;
		scale *= alpha;
		p *= beta;
	}

	return sum;
}

float Noise::PerlinNoise3D(const Vector3& v, float alpha, float beta, int n){
	float sum = 0;
	float scale = 1;
	Vector3 p = v;

	for(int i = 0; i < n; i++){
		float val = Noise3(p);
		sum += val / scale;
		scale *= alpha;
		p *= beta;
	}

	return sum;
}

void Noise::Make3DNoiseTexture(){
	int startFrequency = 4;
	int numOctaves = 4;
	Vector3 ni;
	float inci, incj, inck;
	int frequency = startFrequency;
	GLubyte* ptr;
	float amp = 0.5;

	Noise3DTexPtr = (GLubyte*)malloc(noiseTextureSize * noiseTextureSize * noiseTextureSize * 4);
	if(Noise3DTexPtr == nullptr){
		Debug::DisplayFatalErrorMessage("Memory Allocation Error", "Could not allocate memory for Perlin Noise texture!");
		return;
	}

	for(int f = 0, inc = 0; f < numOctaves; ++f, frequency *= 2, ++inc, amp *= 0.5f){

		SetNoiseFrequency(frequency);
		ptr = Noise3DTexPtr;
		ni[0] = ni[1] = ni[2] = 0;

		inci = 1.0f / (noiseTextureSize / frequency);
		for(int i = 0; i < noiseTextureSize; ++i, ni[0] += inci){
			incj = 1.0f / (noiseTextureSize / frequency);

			for(int j = 0; j < noiseTextureSize; ++j, ni[1] += incj){
				inck = 1.0f / (noiseTextureSize / frequency);

				for(int k = 0; k < noiseTextureSize; ++k, ni[2] += inck, ptr += 4){
					*(ptr + inc) = (GLubyte)(((Noise3(ni) + 1.0f) * amp) * 128.0f);
				}
			}
		}
	}
}

void Noise::InitNoise(){
	for(int i = 0; i < B; i++){
		p[i] = i;
		g1[i] = Random::Range(-1.0f, 1.0f);
		g2[i] = Vector2(Random::Range(-1.0f, 1.0f), Random::Range(-1.0f, 1.0f)).Normalized();
		g3[i] = Vector3(Random::Range(-1.0f, 1.0f), Random::Range(-1.0f, 1.0f), Random::Range(-1.0f, 1.0f)).Normalized();
	}

	for(int i = B; i > 0; i--){
		int k = p[i];
		int j = Random::Range(0, B);

		p[i] = p[j];
		p[j] = k;
	}

	for(int i = 0; i < B + 2; i++){
		p[B + i] = p[i];
		g1[B + i] = g1[i];
		g2[B + i] = g2[i];
		g3[B + i] = g3[i];
	}
}

constexpr float Noise::SCurve(float t_){
	return t_ * t_ * (3.0f - 2.0f * t_);
}

constexpr float Noise::Lerp(float t_, float a_, float b_){
	return a_ + t_ * (b_ - a_);
}

const void Noise::Setup(float& t_, float vec, int& b0, int& b1, float& r0, float& r1){
	constexpr int N = 0x1000;

	t_ = vec + N;
	b0 = static_cast<int>(t_) & BM;
	b1 = (b0 + 1) & BM;
	r0 = t_ - static_cast<int>(t_);
	r1 = r0 - 1.0f;
}