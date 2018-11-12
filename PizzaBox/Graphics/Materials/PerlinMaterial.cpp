#include "PerlinMaterial.h"
#include "../../Resource/ResourceManager.h"
#include "../RenderEngine.h"
#include "../../Core/Time.h"

using namespace PizzaBox;
#define MAXB 0x100
#define N 0x1000
#define NP 12   // 2^N
#define NM 0xfff
#define s_curve(t) ( t * t * (3. - 2. * t) )
#define lerp(t, a, b) ( a + t * (b - a) )
#define setup(i, b0, b1, r0, r1)\
        t = vec[i] + N;\
        b0 = ((int)t) & BM;\
        b1 = (b0+1) & BM;\
        r0 = t - (int)t;\
        r1 = r0 - 1.;
#define at2(rx, ry) ( rx * q[0] + ry * q[1] )
#define at3(rx, ry, rz) ( rx * q[0] + ry * q[1] + rz * q[2] )

//static void InitNoise();

static int p[MAXB + MAXB + 2];
static double g3[MAXB + MAXB + 2][3];
static double g2[MAXB + MAXB + 2][2];
static double g1[MAXB + MAXB + 2];

int start;
int B;
int BM;

int Noise3DTexSize = 128;
GLubyte* Noise3DTexPtr;


PerlinMaterial::PerlinMaterial(const std::string diffMap_, const std::string specMap_, const std::string normalMap_, float shiny_,float speedMult_,float offsetMult_,bool textureIsMoving_) : MeshMaterial("PerlinShader"), diffuseMapName(diffMap_), specularMapName(specMap_), specularMap(nullptr), diffuseMap(nullptr), normalMapName(normalMap_), normalMap(nullptr), shininess(shiny_),speedMult(speedMult_),offsetMult(offsetMult_), textureIsMoving(textureIsMoving_){
	_ASSERT(!diffuseMapName.empty());


#ifdef _DEBUG
	if (offsetMult == 0.0f) {
		Debug::LogWarning("Do not instatiate offsetMult to zero, defaulting to 25");
		offsetMult = 25.0f;
	}
	if (speedMult == 0.0f) {
		Debug::LogWarning("Do not instatiate speedMult to zero, defaulting to 5");
		speedMult = 5.0f;
	}
	
#endif //_DEBUG


	if (specMap_.empty()) {
		specularMapName = diffuseMapName;
	}
	else {
		specularMapName = specMap_;
	}
	if (normalMap_.empty()) {
		normalMapName = diffuseMapName;
	}
	else {
		normalMapName = normalMap_;
	}
}


PerlinMaterial::~PerlinMaterial()
{
}

bool PerlinMaterial::Initialize() {

	shader = ResourceManager::LoadResource<Shader>(shaderName);
	if (shader == nullptr) {
		Debug::LogError(shaderName + " could not be loaded!", __FILE__, __LINE__);
		return false;
	}

	diffuseMap = ResourceManager::LoadResource<Texture>(diffuseMapName);
	if (diffuseMap == nullptr) {
		Debug::LogError(diffuseMapName + " could not be loaded!", __FILE__, __LINE__);
		return false;
	}

	specularMap = ResourceManager::LoadResource<Texture>(specularMapName);
	if (specularMap == nullptr) {
		Debug::LogError(specularMapName + " could not be loaded!", __FILE__, __LINE__);
		return false;
	}

	normalMap = ResourceManager::LoadResource<Texture>(normalMapName);
	if (normalMap == nullptr) {
		Debug::LogError(normalMapName + " could not be loaded!", __FILE__, __LINE__);
		return false;
	}

	glActiveTexture(GL_TEXTURE3);
	glBindTexture(GL_TEXTURE_3D, CreateNoise3D());

	return true;
}

void PerlinMaterial::Destroy() {
	if (diffuseMap != nullptr) {
		ResourceManager::UnloadResource(diffuseMapName);
		diffuseMap = nullptr;
	}

	if (specularMap != nullptr) {
		ResourceManager::UnloadResource(specularMapName);
		specularMap = nullptr;
	}

	if (normalMap != nullptr) {
		ResourceManager::UnloadResource(normalMapName);
		normalMap = nullptr;
	}

	if (shader != nullptr) {
		ResourceManager::UnloadResource(shaderName);
		shader = nullptr;
	}
}
void PerlinMaterial::Render(const Camera* camera_, const Matrix4& model_, const std::vector <DirectionalLight*>& DirLight, const std::vector <PointLight*>& PntLight, const std::vector <SpotLight*>& StLight) const {
	shader->Use();

	shader->BindMatrix4("projectionMatrix", camera_->GetProjectionMatrix());
	shader->BindMatrix4("viewMatrix", camera_->GetViewMatrix());
	shader->BindMatrix4("modelMatrix", model_);
	shader->BindMatrix3("normalMatrix", Matrix3(model_));
	shader->BindFloat("time", time);
	shader->BindFloat("speedMult", speedMult);
	shader->BindFloat("offsetMult", offsetMult);
	//Light
	shader->BindColor("BaseAmbient", RenderEngine::baseAmbient);						//Base Lighting on all Object so they appear 
		//Handles Point lighting
	int PntLightCounter = 0;
	for (PointLight* light : PntLight) {
		light->HandleLight(shader, PntLightCounter);
		PntLightCounter++;
	}
	shader->BindInt("NumPntLight", PntLightCounter);
	//Handles Directional lighting
	int DirLightCounter = 0;
	for (DirectionalLight* light : DirLight) {
		light->HandleLight(shader, DirLightCounter);
		DirLightCounter++;
	}
	shader->BindInt("NumDirLight", DirLightCounter);
	//Handles Spot lighting
	int STLightCounter = 0;
	for (SpotLight* light : StLight) {
		light->HandleLight(shader, STLightCounter);
		STLightCounter++;
	}
	shader->BindInt("NumSPLight", STLightCounter);

	//Material
	shader->BindFloat("material.shininess", shininess);
	//Texture
	shader->BindTexture(GL_TEXTURE0, diffuseMap->TextureID());
	shader->BindTexture(GL_TEXTURE1, specularMap->TextureID());
	shader->BindTexture(GL_TEXTURE2, normalMap->TextureID());
	shader->BindVector3("viewPos", camera_->GetGameObject()->GlobalPosition());
	shader->BindInt("textureIsMoving", textureIsMoving);
}

void PerlinMaterial::Update() {
	//shader->Use();

	time += Time::RealDeltaTime();
}

//EVERYTHING BELOW HERE WILL HANDLE PERLIN NOISE

GLuint PerlinMaterial::CreateNoise3D()
{
	Make3DNoiseTexture();
	return Init3DNoiseTexture(Noise3DTexSize, Noise3DTexPtr);
}

GLuint PerlinMaterial::Init3DNoiseTexture(int texSize, GLubyte* texPtr)
{
	GLuint texture = NULL;
	glGenTextures(1, &texture);
	glTexParameterf(GL_TEXTURE_3D, GL_TEXTURE_WRAP_S, GL_REPEAT);
	glTexParameterf(GL_TEXTURE_3D, GL_TEXTURE_WRAP_T, GL_REPEAT);
	glTexParameterf(GL_TEXTURE_3D, GL_TEXTURE_WRAP_R, GL_REPEAT);
	glTexParameterf(GL_TEXTURE_3D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	glTexParameterf(GL_TEXTURE_3D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	glTexImage3D(GL_TEXTURE_3D, 0, GL_RGBA, texSize, texSize, texSize, 0, GL_RGBA, GL_UNSIGNED_BYTE, texPtr);
	free(texPtr);
	return(texture);
}




void PerlinMaterial::SetNoiseFrequency(int frequency)
{
	start = 1;
	B = frequency;
	BM = B - 1;
}

double PerlinMaterial::Noise1(double arg)
{
	int bx0, bx1;
	double rx0, rx1, sx, t, u, v, vec[1];

	vec[0] = arg;
	if (start)
	{
		start = 0;
		InitNoise();
	}

	setup(0, bx0, bx1, rx0, rx1);

	sx = s_curve(rx0);
	u = rx0 * g1[p[bx0]];
	v = rx1 * g1[p[bx1]];

	return(lerp(sx, u, v));
}

double PerlinMaterial::Noise2(double vec[2])
{
	int bx0, bx1, by0, by1, b00, b10, b01, b11;
	double rx0, rx1, ry0, ry1, *q, sx, sy, a, b, t, u, v;
	int i, j;

	if (start)
	{
		start = 0;
		InitNoise();
	}

	setup(0, bx0, bx1, rx0, rx1);
	setup(1, by0, by1, ry0, ry1);

	i = p[bx0];
	j = p[bx1];

	b00 = p[i + by0];
	b10 = p[j + by0];
	b01 = p[i + by1];
	b11 = p[j + by1];

	sx = s_curve(rx0);
	sy = s_curve(ry0);

	q = g2[b00]; u = at2(rx0, ry0);
	q = g2[b10]; v = at2(rx1, ry0);
	a = lerp(sx, u, v);

	q = g2[b01]; u = at2(rx0, ry1);
	q = g2[b11]; v = at2(rx1, ry1);
	b = lerp(sx, u, v);

	return lerp(sy, a, b);
}
double PerlinMaterial::Noise3(double vec[3])
{
	int bx0, bx1, by0, by1, bz0, bz1, b00, b10, b01, b11;
	double rx0, rx1, ry0, ry1, rz0, rz1, *q, sy, sz, a, b, c, d, t, u, v;
	int i, j;

	if (start)
	{
		start = 0;
		InitNoise();
	}

	setup(0, bx0, bx1, rx0, rx1);
	setup(1, by0, by1, ry0, ry1);
	setup(2, bz0, bz1, rz0, rz1);

	i = p[bx0];
	j = p[bx1];

	b00 = p[i + by0];
	b10 = p[j + by0];
	b01 = p[i + by1];
	b11 = p[j + by1];

	t = s_curve(rx0);
	sy = s_curve(ry0);
	sz = s_curve(rz0);

	q = g3[b00 + bz0]; u = at3(rx0, ry0, rz0);
	q = g3[b10 + bz0]; v = at3(rx1, ry0, rz0);
	a = lerp(t, u, v);

	q = g3[b01 + bz0]; u = at3(rx0, ry1, rz0);
	q = g3[b11 + bz0]; v = at3(rx1, ry1, rz0);
	b = lerp(t, u, v);

	c = lerp(sy, a, b);

	q = g3[b00 + bz1]; u = at3(rx0, ry0, rz1);
	q = g3[b10 + bz1]; v = at3(rx1, ry0, rz1);
	a = lerp(t, u, v);

	q = g3[b01 + bz1]; u = at3(rx0, ry1, rz1);
	q = g3[b11 + bz1]; v = at3(rx1, ry1, rz1);
	b = lerp(t, u, v);

	d = lerp(sy, a, b);

	return lerp(sz, c, d);
}

void PerlinMaterial::Normalize2(double v[2])
{
	double s;

	s = sqrt(v[0] * v[0] + v[1] * v[1]);
	v[0] = v[0] / s;
	v[1] = v[1] / s;
}

void PerlinMaterial::Normalize3(double v[3])
{
	double s;

	s = sqrt(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
	v[0] = v[0] / s;
	v[1] = v[1] / s;
	v[2] = v[2] / s;
}

double PerlinMaterial::PerlinNoise2D(double x, double y, double alpha, double beta, int n)
{
	int i;
	double val, sum = 0;
	double p[2], scale = 1;

	p[0] = x;
	p[1] = y;
	for (i = 0; i < n; i++)
	{
		val = Noise2(p);
		sum += val / scale;
		scale *= alpha;
		p[0] *= beta;
		p[1] *= beta;
	}
	return(sum);
}

double PerlinMaterial::PerlinNoise3D(double x, double y, double z, double alpha, double beta, int n)
{
	int i;
	double val, sum = 0;
	double p[3], scale = 1;

	p[0] = x;
	p[1] = y;
	p[2] = z;
	for (i = 0; i < n; i++)
	{
		val = Noise3(p);
		sum += val / scale;
		scale *= alpha;
		p[0] *= beta;
		p[1] *= beta;
		p[2] *= beta;
	}
	return(sum);
}

void PerlinMaterial::Make3DNoiseTexture()
{
	int f, i, j, k, inc;
	int startFrequency = 4;
	int numOctaves = 4;
	double ni[3];
	double inci, incj, inck;
	int frequency = startFrequency;
	GLubyte* ptr;
	double amp = 0.5;

	Noise3DTexPtr = (GLubyte*)malloc(Noise3DTexSize * Noise3DTexSize * Noise3DTexSize * 4);
	for (f = 0, inc = 0; f < numOctaves; ++f, frequency *= 2, ++inc, amp *= 0.5)
	{

		SetNoiseFrequency(frequency);
		ptr = Noise3DTexPtr;
		ni[0] = ni[1] = ni[2] = 0;

		inci = 1.0 / (Noise3DTexSize / frequency);
		for (i = 0; i < Noise3DTexSize; ++i, ni[0] += inci)
		{
			incj = 1.0 / (Noise3DTexSize / frequency);
			for (j = 0; j < Noise3DTexSize; ++j, ni[1] += incj)
			{
				inck = 1.0 / (Noise3DTexSize / frequency);
				for (k = 0; k < Noise3DTexSize; ++k, ni[2] += inck, ptr += 4)
					*(ptr + inc) = (GLubyte)(((Noise3(ni) + 1.0) * amp) * 128.0);
			}
		}
	}
}
void PerlinMaterial::InitNoise()
{
	int i, j, k;

	srand(30757);
	for (i = 0; i < B; i++)
	{
		p[i] = i;
		g1[i] = (double)((rand() % (B + B)) - B) / B;

		for (j = 0; j < 2; j++)
			g2[i][j] = (double)((rand() % (B + B)) - B) / B;
		Normalize2(g2[i]);

		for (j = 0; j < 3; j++)
			g3[i][j] = (double)((rand() % (B + B)) - B) / B;
		Normalize3(g3[i]);
	}

	while (--i)
	{
		k = p[i];
		p[i] = p[j = rand() % B];
		p[j] = k;
	}

	for (i = 0; i < B + 2; i++)
	{
		p[B + i] = p[i];
		g1[B + i] = g1[i];
		for (j = 0; j < 2; j++)
			g2[B + i][j] = g2[i][j];
		for (j = 0; j < 3; j++)
			g3[B + i][j] = g3[i][j];
	}
}