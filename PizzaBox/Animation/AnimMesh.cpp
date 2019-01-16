#include "AnimMesh.h"

#include "../Tools/Debug.h"

using namespace PizzaBox;

AnimMesh::AnimMesh(const std::vector<AnimVertex>& verts_, const std::vector<unsigned int>& indices_, const SkinningData& skinningData_, unsigned int meshIndex_) : vertices(verts_), indices(indices_), vao(), vbo(GL_ARRAY_BUFFER), ebo(GL_ELEMENT_ARRAY_BUFFER){
	SetVertexWeights(skinningData_, meshIndex_);
	GenerateBuffers();
}

AnimMesh::~AnimMesh(){
}

void AnimMesh::Render() const{
	//Bind the VAO that you want to use for drawing
	vao.Bind();
	ebo.Bind();

	//Render the array stored in the bound VAO by the indices in the EBO
	glDrawElements(GL_TRIANGLES, static_cast<GLsizei>(indices.size()), GL_UNSIGNED_INT, 0);

	//Clear the vertex array for future use
	vao.Unbind();
	ebo.Unbind();
}

void AnimMesh::SetVertexWeights(const SkinningData& skinningData_, unsigned int meshIndex_){
	//This algorithm sucks
	//There's probably a more efficient way to do this... TODO
	for(unsigned int i = 0; i < vertices.size(); i++){
		std::vector<VertexWeight> allPairsForVertex;

		for(unsigned int j = 0; j < skinningData_.GetJoints(); j++){
			if(skinningData_.GetDataForJoint(j).meshVertexWeights.size() <= meshIndex_){
				continue;
			}

			for(const auto& k : skinningData_.GetVertexWeights(j, meshIndex_)){
				if(k.id == i){
					allPairsForVertex.push_back(VertexWeight(j, k.weight));
				}
			}
		}

		if(allPairsForVertex.empty()){
			Debug::LogWarning("No joint weight data found for vertex " + std::to_string(i) + "!", __FILE__, __LINE__);
			continue;
		}

		for(unsigned int j = 0; j < allPairsForVertex.size() && j < AnimVertex::maxJointWeights; j++){
			vertices[i].jointIDs[j] = allPairsForVertex[j].id;
			vertices[i].jointWeights[j] = allPairsForVertex[j].weight;
		}
	}
}

void AnimMesh::GenerateBuffers(){
	vao.Bind();
	vbo.Bind();
	vbo.SetBufferData(vertices.size() * sizeof(AnimVertex), &vertices[0], GL_STATIC_DRAW);

	ebo.Bind();
	ebo.SetBufferData(indices.size() * sizeof(unsigned int), &indices[0], GL_STATIC_DRAW);

	vao.SetupVertexAttribute(0, 3, sizeof(AnimVertex), (GLvoid*)(offsetof(AnimVertex, AnimVertex::position)));
	vao.SetupVertexAttribute(1, 3, sizeof(AnimVertex), (GLvoid*)(offsetof(AnimVertex, AnimVertex::normal)));
	vao.SetupVertexAttribute(2, 2, sizeof(AnimVertex), (GLvoid*)(offsetof(AnimVertex, AnimVertex::texCoords)));
	vao.SetupVertexIntAttribute(3, 4, sizeof(AnimVertex), (GLvoid*)(offsetof(AnimVertex, AnimVertex::jointIDs)));
	vao.SetupVertexAttribute(4, 4, sizeof(AnimVertex), (GLvoid*)(offsetof(AnimVertex, AnimVertex::jointWeights)));

	vbo.Unbind();
	vao.Unbind();
	ebo.Unbind();
}