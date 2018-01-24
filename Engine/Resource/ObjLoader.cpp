#include "ObjLoader.h"

#include "TinyObjLoader.h"
#include "../Tools/Debug.h"

using namespace Vault;

//Since these variables are static, they need to be initialized like this
std::vector<Vector3> ObjLoader::vertices = std::vector<Vector3>();
std::vector<Vector3> ObjLoader::normals = std::vector<Vector3>();
std::vector<Vector2> ObjLoader::uvCoords = std::vector<Vector2>();

std::string ObjLoader::previousLoadedFile = std::string("");

//Returns true if loading was successful
bool ObjLoader::LoadOBJ(const std::string path_){
	//Make sure we got an actual file path
	_ASSERT(!path_.empty());

	Debug::Log("Loading OBJ file " + path_ + "...");

	//If the last thing we loaded was this file, then we don't need to load it again since the data is still stored here
	if(path_ == previousLoadedFile){
		return true;
	}

	//Unset the previously loaded file
	//This is so that if loading fails and we try loading the same file again we don't give out junk
	previousLoadedFile = "";

	//Clear out the old data
	vertices.clear();
	normals.clear();
	uvCoords.clear();

	/*********************************ACTUALLY LOAD THE DAMN FILE********************************************/

	//Create the variables we need to get the data out of TinyOBJ
	tinyobj::attrib_t attrib;
	std::vector<tinyobj::shape_t> shapes;
	std::vector<tinyobj::material_t> materials;

	std::string err;
	if(tinyobj::LoadObj(&attrib, &shapes, &materials, &err, path_.c_str()) == false){
		Debug::LogError(path_ + " could not be loaded! TinyOBJ Error: " + err);
		return false;
	}

	//Use this to print out any TinyObj Messages
	//I have this commented out because TinyOBJ gets annoyed about missing material files
	//Debug::Log("TinyOBJ: " + err);

	for(unsigned int s = 0; s < shapes.size(); s++){
		for(unsigned int f = 0; f < shapes[s].mesh.indices.size() / 3; f++){
			//We do 3 vertices at a time so that we can calculate the normals if necessary
			tinyobj::index_t idx0 = shapes[s].mesh.indices[3 * f + 0];
			tinyobj::index_t idx1 = shapes[s].mesh.indices[3 * f + 1];
			tinyobj::index_t idx2 = shapes[s].mesh.indices[3 * f + 2];

			//Vertices
			Vector3 v[3];
			if(attrib.vertices.size() > 0){
				int f0 = idx0.vertex_index;
				int f1 = idx1.vertex_index;
				int f2 = idx2.vertex_index;

				_ASSERT(f0 >= 0);
				_ASSERT(f1 >= 0);
				_ASSERT(f2 >= 0);

				v[0].x = attrib.vertices[3 * f0 + 0];
				v[0].y = attrib.vertices[3 * f0 + 1];
				v[0].z = attrib.vertices[3 * f0 + 2];

				v[1].x = attrib.vertices[3 * f1 + 0];
				v[1].y = attrib.vertices[3 * f1 + 1];
				v[1].z = attrib.vertices[3 * f1 + 2];

				v[2].x = attrib.vertices[3 * f2 + 0];
				v[2].y = attrib.vertices[3 * f2 + 1];
				v[2].z = attrib.vertices[3 * f2 + 2];
			}else{
				//If there are no vertices, then... wut
				_ASSERT(attrib.vertices.size() > 0);
			}

			//Normals
			Vector3 n[3];
			if(attrib.normals.size() > 0){
				int f0 = idx0.normal_index;
				int f1 = idx1.normal_index;
				int f2 = idx2.normal_index;

				_ASSERT(f0 >= 0);
				_ASSERT(f1 >= 0);
				_ASSERT(f2 >= 0);

				n[0].x = attrib.normals[3 * f0 + 0];
				n[0].y = attrib.normals[3 * f0 + 1];
				n[0].z = attrib.normals[3 * f0 + 2];

				n[1].x = attrib.normals[3 * f1 + 0];
				n[1].y = attrib.normals[3 * f1 + 1];
				n[1].z = attrib.normals[3 * f1 + 2];

				n[2].x = attrib.normals[3 * f2 + 0];
				n[2].y = attrib.normals[3 * f2 + 1];
				n[2].z = attrib.normals[3 * f2 + 2];
			}else{
				//If there are no normals then we'll calculate them ourselves
				//This isn't as accurate as getting them from the model data, but it gets the job done
				n[0] = n[1] = n[2] = CalculateNormal(v[0], v[1], v[2]);
			}

			//Texture Coordinates
			Vector2 tc[3];
			if(attrib.texcoords.size() > 0){
				_ASSERT(attrib.texcoords.size() > static_cast<unsigned int>(2 * idx0.texcoord_index + 1));
				_ASSERT(attrib.texcoords.size() > static_cast<unsigned int>(2 * idx1.texcoord_index + 1));
				_ASSERT(attrib.texcoords.size() > static_cast<unsigned int>(2 * idx2.texcoord_index + 1));

				tc[0].x = attrib.texcoords[2 * idx0.texcoord_index];
				tc[0].y = 1.0f - attrib.texcoords[2 * idx0.texcoord_index + 1];

				tc[1].x = attrib.texcoords[2 * idx1.texcoord_index];
				tc[1].y = 1.0f - attrib.texcoords[2 * idx1.texcoord_index + 1];

				tc[2].x = attrib.texcoords[2 * idx2.texcoord_index];
				tc[2].y = 1.0f - attrib.texcoords[2 * idx2.texcoord_index + 1];
			}else{
				//If there are no texture coordinates then just zero them out
				tc[0] = Vector2(0.0f, 0.0f);
				tc[1] = Vector2(0.0f, 0.0f);
				tc[2] = Vector2(0.0f, 0.0f);
			}

			//Push all information into our main lists
			for(int k = 0; k < 3; k++){
				vertices.push_back(v[k]);
				normals.push_back(n[k]);
				uvCoords.push_back(tc[k]);
			}
		}
	}

	/*********************************AFTER ACTUALLY LOADING THE DAMN FILE***********************************/

	//We won't be adding anything else to these for now, so we can shrink them to potentially save a bit of memory
	vertices.shrink_to_fit();
	normals.shrink_to_fit();
	uvCoords.shrink_to_fit();

	//File loading was successful
	previousLoadedFile = path_;
	return true;
}

Vector3 ObjLoader::CalculateNormal(const Vector3& v1, const Vector3& v2, const Vector3& v3){
	const Vector3 va = v1 - v2;
	const Vector3 vb = v1 - v3;
	return Vector3::Cross(va, vb).Normalized();
}