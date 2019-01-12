#ifndef ANIM_MESH_H
#define ANIM_MESH_H

#include <vector>

#include "AnimVertex.h"
#include "Skeleton.h"
#include "SkinningData.h"
#include "../Graphics/LowLevel/VAO.h"
#include "../Graphics/LowLevel/Buffer.h"

namespace PizzaBox{
	class AnimMesh{
	public:
		AnimMesh(const std::vector<AnimVertex>& verts_, const std::vector<unsigned int>& indices_, Skeleton* skeleton_, const Matrix4& globalInverse_, const SkinningData& skinningData_, unsigned int meshIndex_);
		~AnimMesh();

		std::vector<AnimVertex> vertices;
		std::vector<unsigned int> indices;
		Skeleton* skeleton;

		void Render() const;

		inline Matrix4 GlobalInverse() const{ return globalInverse; }

	private:
		VAO vao;
		Buffer vbo;
		Buffer ebo;

		void SetVertexWeights(const SkinningData& skinningData_, unsigned int meshIndex_);
		void GenerateBuffers();
		
		Matrix4 globalInverse;
	};
}

#endif //!ANIM_MESH_H