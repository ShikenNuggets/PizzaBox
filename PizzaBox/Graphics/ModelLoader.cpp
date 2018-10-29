#include "ModelLoader.h"

#include "../Tools/Debug.h"

using namespace PizzaBox;

std::vector<Mesh*> ModelLoader::LoadSimpleModel(std::string filePath_){
	std::vector<Mesh*> meshList = std::vector<Mesh*>();

	Assimp::Importer importer;
	const aiScene* scene = importer.ReadFile(filePath_, aiProcess_Triangulate | aiProcess_FlipUVs | aiProcess_JoinIdenticalVertices);
	if(!scene || scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE || !scene->mRootNode){
		Debug::LogError("AssImp could not load model! AssImp Error: " + std::string(importer.GetErrorString()));
		//Return the empty mesh list so that we know an error has occured
		return meshList;
	}
	
	//Recursively process every node of the AssImp scene
	ProcessSimpleNode(scene->mRootNode, scene, meshList);
	return meshList;
}

void ModelLoader::ProcessSimpleNode(const aiNode* node, const aiScene* scene, std::vector<Mesh*>& meshList_){
	//Reserve the appropriate capacity for the number of meshes on this node
	meshList_.reserve(meshList_.size() + node->mNumMeshes);

	for(unsigned int i = 0; i < node->mNumMeshes; i++){
		aiMesh* mesh = scene->mMeshes[node->mMeshes[i]];
		
		std::vector<Vertex> verts;
		std::vector<unsigned int> indices;

		verts.reserve(mesh->mNumVertices);
		indices.reserve(mesh->mNumFaces * 3);

		for(unsigned int j = 0; j < mesh->mNumVertices; j++){
			verts.push_back(Vertex(
				Vector3(mesh->mVertices[j].x, mesh->mVertices[j].y, mesh->mVertices[j].z),
				Vector3(mesh->mNormals[j].x, mesh->mNormals[j].y, mesh->mNormals[j].z),
				Vector2(mesh->mTextureCoords[0][j].x, mesh->mTextureCoords[0][j].y)
			));
		}

		for(unsigned int j = 0; j < mesh->mNumFaces; j++){
			for(unsigned int k = 0; k < mesh->mFaces[j].mNumIndices; k++){
				indices.push_back(mesh->mFaces[j].mIndices[k]);
			}
		}

		meshList_.push_back(new Mesh(verts, indices));
	}
	
	for(unsigned int i = 0; i < node->mNumChildren; i++){
		ProcessSimpleNode(node->mChildren[i], scene, meshList_);
	}
}