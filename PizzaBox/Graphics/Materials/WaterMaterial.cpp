#include "WaterMaterial.h"

#include "Graphics/RenderEngine.h"
#include "Core/Time.h"
#include "Math/Math.h"
#include "Resource/ResourceManager.h"
#include "Tools/Random.h"

using namespace PizzaBox;

WaterMaterial::WaterMaterial(const std::string& diffMap_, const std::string& specMap_, const std::string& normalMap_, float shiny_, float textureScale_, float waterHeight_, int waveAmount_, float amplitude_, float waveLength_, float speed_) : MeshMaterial("WaterShader"), 
	diffuseMapName(diffMap_), specularMapName(specMap_), specularMap(nullptr), diffuseMap(nullptr), normalMapName(normalMap_), normalMap(nullptr), shininess(shiny_), textureScale(textureScale_), 
	waterHeight(waterHeight_), waveAmount(waveAmount_), time(0.0f), transparency(0.9f), flowDirection(Vector2()){

	_ASSERT(!diffuseMapName.empty());

	waveAmount = Math::Clamp(1, 4, waveAmount);

	if(specMap_.empty()){
		specularMapName = diffuseMapName;
	}else{
		specularMapName = specMap_;
	}

	if(normalMap_.empty()){
		normalMapName = diffuseMapName;
	}else{
		normalMapName = normalMap_;
	}

	//Temporarily store the initial values in the list
	amplitudeList.push_back(amplitude_);
	speedList.push_back(speed_);
	waveLengthList.push_back(waveLength_);
	directionList.push_back(Vector3(0.0f, 0.0f, 0.0f));

	projectionMatrixID = nullptr;
	viewMatrixID = nullptr;
	modelMatrixID = nullptr;
	normalMatrixID = nullptr;
	timeID = nullptr; 
	flowDirectionID = nullptr;
	waterHeightID = nullptr;
	waveAmountID = nullptr;
	baseAmbientID = nullptr;
	pointLightCountID = nullptr;
	dirLightCountID = nullptr;
	spotLightCountID = nullptr;
	materialShininessID = nullptr;
	viewPosID = nullptr;
	resizeTextureID = nullptr;
	transparencyID = nullptr;
	fogColorID = nullptr;
	fogDensityID = nullptr;
	fogGradientID = nullptr;
}

WaterMaterial::~WaterMaterial(){
}

bool WaterMaterial::Initialize(){
	shader = ResourceManager::LoadResource<Shader>(shaderName);
	if(shader == nullptr){
		Debug::LogError(shaderName + " could not be loaded!", __FILE__, __LINE__);
		return false;
	}

	diffuseMap = ResourceManager::LoadResource<Texture>(diffuseMapName);
	if(diffuseMap == nullptr){
		Debug::LogError(diffuseMapName + " could not be loaded!", __FILE__, __LINE__);
		return false;
	}

	specularMap = ResourceManager::LoadResource<Texture>(specularMapName);
	if(specularMap == nullptr){
		Debug::LogError(specularMapName + " could not be loaded!", __FILE__, __LINE__);
		return false;
	}

	normalMap = ResourceManager::LoadResource<Texture>(normalMapName);
	if(normalMap == nullptr){
		Debug::LogError(normalMapName + " could not be loaded!", __FILE__, __LINE__);
		return false;
	}

	//Grab the initial values that we stored in the list and put them into temporary variables
	float amplitude = amplitudeList.front();
	float speed = speedList.front();
	float waveLength = waveLengthList.front();
	Vector3 direction = directionList.front();
	
	//Empty out our lists and reserve the relevant size
	amplitudeList.clear();
	amplitudeList.reserve(4);
	speedList.clear();
	speedList.reserve(4);
	waveLengthList.clear();
	waveLengthList.reserve(4);
	directionList.clear();
	directionList.reserve(4);

	for(unsigned int i = 0; i < 4; i++){
		waveLength *= Math::PI() / (i + 1);
		//speed of the waves
		speed += 2 * i;
		constexpr float min = -Math::PI() / 3.0f;
		constexpr float max = Math::PI() / 3.0f;

		float angle = Random::Range(min, max);
		
		direction = Vector3(sin(angle) * i, cos(angle) * i, cos(angle)  * i);
		amplitude /= (i + 1);
		waveLength *= Math::PI() / (i + 1);
		speed += 2 * i;

		amplitudeList.push_back(amplitude);
		waveLengthList.push_back(waveLength);
		speedList.push_back(speed);
		directionList.push_back(direction);
	}
	
	SetupUniforms();
	SetWaveParamaters();
	
	return true;
}

void WaterMaterial::Destroy(){
	CleanupUniforms();

	if(diffuseMap != nullptr){
		ResourceManager::UnloadResource(diffuseMapName);
		diffuseMap = nullptr;
	}

	if(specularMap != nullptr){
		ResourceManager::UnloadResource(specularMapName);
		specularMap = nullptr;
	}

	if(normalMap != nullptr){
		ResourceManager::UnloadResource(normalMapName);
		normalMap = nullptr;
	}

	if(shader != nullptr){
		ResourceManager::UnloadResource(shaderName);
		shader = nullptr;
	}
}

void WaterMaterial::Update(){
	time += Time::RealDeltaTime();
}

void WaterMaterial::Render(const Camera* camera_, const Matrix4& model_, const std::vector<DirectionalLight*>& dirLights, const std::vector<PointLight*>& pointLights, const std::vector<SpotLight*>& spotLights) const{
	shader->Use();

	shader->BindMatrix4(projectionMatrixID->id, camera_->GetProjectionMatrix());
	shader->BindMatrix4(viewMatrixID->id, camera_->GetViewMatrix());
	shader->BindMatrix4(modelMatrixID->id, model_);
	shader->BindMatrix3(normalMatrixID->id, Matrix3(model_));
	shader->BindFloat(timeID->id, time); 
	shader->BindVector2(flowDirectionID->id, flowDirection * (time / 1000.0f));
	for(unsigned int i = 0; i < amplitudeList.size(); i++){
		shader->BindFloat(amplitudeIDs[i]->id, amplitudeList[i]);
		shader->BindFloat(waveLengthIDs[i]->id, waveLengthList[i]);
		shader->BindFloat(speedIDs[i]->id, speedList[i]);
		shader->BindVector3(directionIDs[i]->id, directionList[i]);
	}

	shader->BindFloat(resizeTextureID->id, textureScale);
	shader->BindFloat(waterHeightID->id, waterHeight);
	shader->BindInt(waveAmountID->id, waveAmount);

	//Light
	shader->BindColor(baseAmbientID->id, RenderEngine::baseAmbient);	//Base Lighting on all Object so they appear 

	//Directional Lights
	for(unsigned int i = 0; i < dirLights.size(); i++){
		shader->BindDirectionalLight(i, dirLights[i]);
	}
	shader->BindInt(dirLightCountID->id, static_cast<int>(dirLights.size()));

	//Point Lights
	for(unsigned int i = 0; i < pointLights.size(); i++){
		shader->BindPointLight(i, pointLights[i]);
	}
	shader->BindInt(pointLightCountID->id, static_cast<int>(pointLights.size()));

	//Spotlights
	for(unsigned int i = 0; i < spotLights.size(); i++){
		shader->BindSpotLight(i, spotLights[i]);
	}
	shader->BindInt(spotLightCountID->id, static_cast<int>(spotLights.size()));

	//Material
	shader->BindFloat(materialShininessID->id, shininess);

	//Transparency
	shader->BindFloat(transparencyID->id, transparency);

	//Texture
	shader->BindTexture(GL_TEXTURE0, diffuseMap->TextureID());
	shader->BindTexture(GL_TEXTURE1, specularMap->TextureID());
	shader->BindTexture(GL_TEXTURE2, normalMap->TextureID());
	shader->BindVector3(viewPosID->id, camera_->GetGameObject()->GlobalPosition());
	shader->BindColor(fogColorID->id, RenderEngine::GetFogColor());
	shader->BindFloat(fogDensityID->id, RenderEngine::GetWaterFogDensity());
	shader->BindFloat(fogGradientID->id, RenderEngine::GetWaterFogGradient());
}

void WaterMaterial::SetWaveParamaters(const Vector4& waveLengthList_, const Vector4& amplitudeList_, const Vector4& speedList_, const Vector3& waveDirection1_, const Vector3& waveDirection2_, const Vector3& waveDirection3_, const Vector3& waveDirection4_){
	waveLengthList[0] = waveLengthList_.x;
	speedList[0] = speedList_.x;
	amplitudeList[0] = amplitudeList_.x;
	directionList[0] = waveDirection1_;

	if(waveAmount == 2){
		waveLengthList[1] = waveLengthList_.y;
		speedList[1] = speedList_.y;
		amplitudeList[1] = amplitudeList_.y;
		directionList[1] = waveDirection2_;

		if(waveAmount == 3){
			waveLengthList[2] = waveLengthList_.z;
			speedList[2] = speedList_.z;
			amplitudeList[2] = amplitudeList_.z;
			directionList[2] = waveDirection3_;
		}

		if(waveAmount == 4){
			waveLengthList[3] = waveLengthList_.w;
			speedList[3] = speedList_.w;
			amplitudeList[3] = amplitudeList_.w;
			directionList[3] = waveDirection4_;
		}
	}
}

void WaterMaterial::SetupUniforms(){
	projectionMatrixID = new Uniform(shader, "projectionMatrix");
	viewMatrixID = new Uniform(shader, "viewMatrix");
	modelMatrixID = new Uniform(shader, "modelMatrix");
	normalMatrixID = new Uniform(shader, "normalMatrix");
	timeID = new Uniform(shader, "time"); 
	flowDirectionID = new Uniform(shader, "flowDirection");
	waterHeightID = new Uniform(shader, "waterHeight");
	waveAmountID = new Uniform(shader, "waveAmount");
	baseAmbientID = new Uniform(shader, "BaseAmbient");
	pointLightCountID = new Uniform(shader, "NumPntLight");
	dirLightCountID = new Uniform(shader, "NumDirLight");
	spotLightCountID = new Uniform(shader, "NumSPLight");
	materialShininessID = new Uniform(shader, "material.shininess");
	viewPosID = new Uniform(shader, "viewPos");
	resizeTextureID = new Uniform(shader, "resizeTexture");
	transparencyID = new Uniform(shader, "transparency");
	fogColorID = new Uniform(shader, "fogColor");
	fogDensityID = new Uniform(shader, "density");
	fogGradientID = new Uniform(shader, "gradient");
	amplitudeIDs.reserve(amplitudeList.size());
	waveLengthIDs.reserve(amplitudeList.size());
	speedIDs.reserve(amplitudeList.size());
	directionIDs.reserve(amplitudeList.size());

	for(unsigned int i = 0; i < amplitudeList.size(); i++){
		amplitudeIDs.push_back(new Uniform(shader, "amplitude[" + std::to_string(i) + "]"));
		waveLengthIDs.push_back(new Uniform(shader, "waveLength[" + std::to_string(i) + "]"));
		speedIDs.push_back(new Uniform(shader, "speed[" + std::to_string(i) + "]"));
		directionIDs.push_back(new Uniform(shader, "direction[" + std::to_string(i) + "]"));
	}
}

void WaterMaterial::CleanupUniforms(){
	if(projectionMatrixID != nullptr){
		delete projectionMatrixID;
		projectionMatrixID = nullptr;
	}

	if(viewMatrixID != nullptr){
		delete viewMatrixID;
		viewMatrixID = nullptr;
	}

	if(modelMatrixID != nullptr){
		delete modelMatrixID;
		modelMatrixID = nullptr;
	}

	if(normalMatrixID != nullptr){
		delete normalMatrixID;
		normalMatrixID = nullptr;
	}

	if(flowDirectionID != nullptr){
		delete flowDirectionID;
		flowDirectionID = nullptr;
	}

	if(timeID != nullptr){
		delete timeID;
		timeID = nullptr;
	}

	if(waterHeightID != nullptr){
		delete waterHeightID;
		waterHeightID = nullptr;
	}

	if(waveAmountID != nullptr){
		delete waveAmountID;
		waveAmountID = nullptr;
	}

	if(baseAmbientID != nullptr){
		delete baseAmbientID;
		baseAmbientID = nullptr;
	}

	if(pointLightCountID != nullptr){
		delete pointLightCountID;
		pointLightCountID = nullptr;
	}

	if(dirLightCountID != nullptr){
		delete dirLightCountID;
		dirLightCountID = nullptr;
	}

	if(spotLightCountID != nullptr){
		delete spotLightCountID;
		spotLightCountID = nullptr;
	}

	if(materialShininessID != nullptr){
		delete materialShininessID;
		materialShininessID = nullptr;
	}
	
	if(transparencyID != nullptr){
		delete transparencyID;
		transparencyID = nullptr;
	}

	if(viewPosID != nullptr){
		delete viewPosID;
		viewPosID = nullptr;
	}

	if(resizeTextureID != nullptr){
		delete resizeTextureID;
		resizeTextureID = nullptr;
	}

	for(Uniform* u : amplitudeIDs){
		delete u;
		u = nullptr;
	}

	amplitudeIDs.clear();
	amplitudeIDs.shrink_to_fit();

	for(Uniform* u : waveLengthIDs){
		delete u;
		u = nullptr;
	}

	waveLengthIDs.clear();
	waveLengthIDs.shrink_to_fit();

	for(Uniform* u : speedIDs){
		delete u;
		u = nullptr;
	}

	speedIDs.clear();
	speedIDs.shrink_to_fit();

	for(Uniform* u : directionIDs){
		delete u;
		u = nullptr;
	}

	directionIDs.clear();
	directionIDs.shrink_to_fit();

	if(fogColorID != nullptr){
		delete fogColorID;
		fogColorID = nullptr;
	}

	if(fogDensityID != nullptr){
		delete fogDensityID;
		fogDensityID = nullptr;
	}

	if(fogGradientID != nullptr){
		delete fogGradientID;
		fogGradientID = nullptr;
	}
}