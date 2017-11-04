#include "ObjLoader.h"

#include <fstream>
#include <sstream>
#include <algorithm>

#include "Tools/Debug.h"

using namespace Vault;

//Since these variables are static, they need to be initialized like this
std::vector<Vector3> ObjLoader::vertices = std::vector<Vector3>();
std::vector<Vector3> ObjLoader::normals = std::vector<Vector3>();
std::vector<Vector2> ObjLoader::uvCoords = std::vector<Vector2>();

std::vector<unsigned int> ObjLoader::vertexIndices = std::vector<unsigned int>();
std::vector<unsigned int> ObjLoader::normalIndices = std::vector<unsigned int>();
std::vector<unsigned int> ObjLoader::uvIndices = std::vector<unsigned int>();

std::string ObjLoader::previousLoadedFile = std::string("");

//Returns true if loading was successful
bool ObjLoader::LoadOBJ(std::string path_){
	//Make sure we got an actual file path
	_ASSERT(path_ != "");

	Debug::Log("Loading OBJ file " + path_ + "...");

	//This is a potentially useful optimization I thought of
	//If the last thing we loaded was this file, then there's no need to load it again since the data is still stored here
	if(path_ == previousLoadedFile){
		return true;
	}

	//Clear out the old data
	vertices.clear();
	normals.clear();
	uvCoords.clear();
	vertexIndices.clear();
	normalIndices.clear();
	uvIndices.clear();

	/*********************************ACTUALLY LOAD THE DAMN FILE********************************************/

	std::fstream objFile;
	objFile.open(path_, std::ios::in); //Open the file (ios::in means read-only, we don't want to write to it at all)
	if(!objFile.is_open()){
		//Return false if the file can't be opened
		Debug::LogError(path_ + " could not be opened!");
		return false;
	}

	//Create temp variables to store our model data
	std::vector<Vector3> temp_vertices;
	std::vector<Vector3> temp_normals;
	std::vector<Vector2> temp_uvs;

	//Loop through every line in the file
	std::string line;
	while(std::getline(objFile, line)){
		if(line.substr(0, 2) == "v "){
			temp_vertices.push_back(ReadVertex(line)); //This line is a vertex
		}else if(line.substr(0, 3) == "vn "){
			temp_normals.push_back(ReadNormal(line)); //This line is a normal
		}else if(line.substr(0, 3) == "vt "){
			temp_uvs.push_back(ReadUV(line)); //This line is a texture coordinate
		}else if(line.substr(0, 2) == "f "){
			ReadIndices(line); //This line has index information
		}else if(line.substr(0, 1) == "#"){
			continue; //This line is a comment
		}
	}

	/*********************************AFTER ACTUALLY LOADING THE DAMN FILE***********************************/

	//For each vertex of each triangle
	for(unsigned int i = 0; i < vertexIndices.size(); i++){
		//Get the indices of its attributes
		unsigned int vertexIndex = vertexIndices[i];
		unsigned int uvIndex = uvIndices[i];
		unsigned int normalIndex = normalIndices[i];

		//Get the attributes thanks to the index
		Vector3 vertex = temp_vertices[vertexIndex - 1];
		Vector2 uv = temp_uvs[uvIndex - 1];
		Vector3 normal = temp_normals[normalIndex - 1];

		//Put the attributes in buffers
		vertices.push_back(vertex);
		uvCoords.push_back(uv);
		normals.push_back(normal);
	}

	//We won't be adding anything else to these, so we can shrink them to save a bit of memory
	vertices.shrink_to_fit();
	normals.shrink_to_fit();
	uvCoords.shrink_to_fit();
	vertexIndices.shrink_to_fit();
	normalIndices.shrink_to_fit();
	uvIndices.shrink_to_fit();

	previousLoadedFile = path_;
	return true;
}

Vector3 ObjLoader::ReadVertex(std::string vertexLine_){
	Vector3 vert = Vector3();
	std::stringstream ss = std::stringstream(vertexLine_.substr(2));

	ss >> vert.x;
	ss >> vert.y;
	ss >> vert.z;

	return vert;
}

Vector3 ObjLoader::ReadNormal(std::string normalLine_){
	Vector3 norm = Vector3();
	std::stringstream ss = std::stringstream(normalLine_.substr(3));

	ss >> norm.x;
	ss >> norm.y;
	ss >> norm.z;

	return norm;
}

Vector2 ObjLoader::ReadUV(std::string uvLine_){
	Vector2 uv = Vector2();
	std::stringstream ss = std::stringstream(uvLine_.substr(3));

	ss >> uv.x;
	ss >> uv.y;

	return uv;
}

bool ObjLoader::ReadIndices(std::string indexLine_){
	//Replace slashes in the line with spaces
	std::replace(indexLine_.begin(), indexLine_.end(), '/', ' ');

	std::stringstream ss = std::stringstream(indexLine_.substr(2));
	
	const int garbage = -35879; //Some absurd initial value so we know if a value's been set properly

	int val1 = garbage;	int val2 = garbage;	int val3 = garbage;
	int val4 = garbage;	int val5 = garbage;	int val6 = garbage;
	int val7 = garbage;	int val8 = garbage;	int val9 = garbage;

	ss >> val1;	ss >> val2;	ss >> val3;
	ss >> val4;	ss >> val5;	ss >> val6;
	ss >> val7;	ss >> val8;	ss >> val9;

	if(	val1 == garbage || val2 == garbage || val3 == garbage ||
		val4 == garbage || val5 == garbage || val6 == garbage ||
		val7 == garbage || val8 == garbage || val9 == garbage){
		Debug::LogError("File cannot be read! Invalid index information, 9 values expected");
		return false;
	}

	vertexIndices.push_back(static_cast<unsigned int>(val1));
	vertexIndices.push_back(static_cast<unsigned int>(val4));
	vertexIndices.push_back(static_cast<unsigned int>(val7));

	uvIndices.push_back(static_cast<unsigned int>(val2));
	uvIndices.push_back(static_cast<unsigned int>(val5));
	uvIndices.push_back(static_cast<unsigned int>(val8));

	normalIndices.push_back(static_cast<unsigned int>(val3));
	normalIndices.push_back(static_cast<unsigned int>(val6));
	normalIndices.push_back(static_cast<unsigned int>(val9));

	return true;
}