#include "ObjLoader.h"

#include "Tools/Debug.h"

using namespace Vault;

//Since these variables are static, they need to be initialized like this
std::vector<Vector3> ObjLoader::vertices = std::vector<Vector3>();
std::vector<Vector3> ObjLoader::normals = std::vector<Vector3>();
std::vector<Vector2> ObjLoader::uvCoords = std::vector<Vector2>();

std::string ObjLoader::previousLoadedFile = "";

//Boolean used to load an .OBJ file
bool ObjLoader::LoadOBJ(std::string path_){
	//Make sure we got an actual file path
	_ASSERT(path_ != "");

	Debug::Log("Loading OBJ file " + path_ + "...");

	//This is a potentially useful optimization I thought of
	//If the last thing we loaded was this file, then there's no need to load it again since the data is still stored here
	if(path_ == previousLoadedFile){
		return true;
	}

	std::vector<unsigned int> vertexIndices, uvIndices, normalIndices;
	std::vector<Vector3> temp_vertices;
	std::vector<Vector2> temp_uvs;
	std::vector<Vector3> temp_normals;

	//Clears old data
	normals.clear();
	normals.shrink_to_fit();
	vertices.clear();
	vertices.shrink_to_fit();
	uvCoords.clear();
	uvCoords.shrink_to_fit();

	//Used to find the path for the object
	FILE * file;
	fopen_s(&file, path_.c_str(), "r");
	//If the path doesn't exist then it will return false.
	if(file == nullptr){
		Debug::LogError("File could not be opened!");
		//getchar();
		return false;
	}
	
	//If the object is found.
	while(true){
		char lineHeader[128];
		//Reads the first word of the line.
		int res = fscanf_s(file, "%s", lineHeader, sizeof(lineHeader));
		
		if(res == EOF){
			break; //End Of File
		}
		
		if(strcmp(lineHeader, "v") == 0){
			Vector3 vertex;
			fscanf_s(file, "%f %f %f\n", &vertex.x, &vertex.y, &vertex.z);
			temp_vertices.push_back(vertex);
		}else if (strcmp(lineHeader, "vt") == 0){
			Vector2 uv;
			fscanf_s(file, "%f %f\n", &uv.x, &uv.y);
			uv.y = -uv.y; /// Grr 
			temp_uvs.push_back(uv);
		}else if (strcmp(lineHeader, "vn") == 0){
			Vector3 normal;
			fscanf_s(file, "%f %f %f\n", &normal.x, &normal.y, &normal.z);
			temp_normals.push_back(normal);
		}else if (strcmp(lineHeader, "f") == 0){
			//std::string vertex1, vertex2, vertex3;
			unsigned int vertexIndex[3], uvIndex[3], normalIndex[3];
			int matches = fscanf_s(file, "%d/%d/%d %d/%d/%d %d/%d/%d\n", &vertexIndex[0], &uvIndex[0], &normalIndex[0], &vertexIndex[1], &uvIndex[1], &normalIndex[1], &vertexIndex[2], &uvIndex[2], &normalIndex[2]);
			
			if(matches != 9){
				Debug::LogError("Can't read the file - this is a dumb reader");
				return false;
			}
			
			vertexIndices.push_back(vertexIndex[0]);
			vertexIndices.push_back(vertexIndex[1]);
			vertexIndices.push_back(vertexIndex[2]);
			uvIndices.push_back(uvIndex[0]);
			uvIndices.push_back(uvIndex[1]);
			uvIndices.push_back(uvIndex[2]);
			normalIndices.push_back(normalIndex[0]);
			normalIndices.push_back(normalIndex[1]);
			normalIndices.push_back(normalIndex[2]);
		}else{
			//The data is probably a comment, eat up the rest of the line
			char stupidBuffer[1000];
			fgets(stupidBuffer, 1000, file);
		}
	}
	
	//For each vertex of each triangle
	for(unsigned int i = 0; i < vertexIndices.size(); i++){
		//Gets the indices of its attributes
		unsigned int vertexIndex = vertexIndices[i];
		unsigned int uvIndex = uvIndices[i];
		unsigned int normalIndex = normalIndices[i];
		//Gets the attributes thanks to the index
		Vector3 vertex = temp_vertices[vertexIndex - 1];
		Vector2 uv = temp_uvs[uvIndex - 1];
		Vector3 normal = temp_normals[normalIndex - 1];
		//Put the attributes in buffers
		vertices.push_back(vertex);
		uvCoords.push_back(uv);
		normals.push_back(normal);
	}

	previousLoadedFile = path_;
	return true;
}