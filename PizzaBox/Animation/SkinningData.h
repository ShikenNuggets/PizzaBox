#ifndef SKINNING_DATA_H
#define SKINNING_DATA_H

#include <vector>

namespace PizzaBox{
	struct VertexWeight{
		unsigned int id;
		float weight;
	};

	struct PerMeshData{
		std::vector<VertexWeight> vertexWeights;
	};

	struct PerJointData{
		std::vector<PerMeshData> meshVertexWeights;
	};

	struct SkinningData{
		std::vector<PerJointData> jointVertexWeights;

		const PerJointData GetDataForJoint(unsigned int joint_) const{
			_ASSERT(jointVertexWeights.size() > joint_);
			return jointVertexWeights[joint_];
		}

		const std::vector<VertexWeight> GetVertexWeights(unsigned int joint_, unsigned int mesh_) const{
			_ASSERT(jointVertexWeights.size() > joint_);
			_ASSERT(jointVertexWeights[joint_].meshVertexWeights.size() > mesh_);
			return jointVertexWeights[joint_].meshVertexWeights[mesh_].vertexWeights;
		}
	};
}

#endif //!SKINNING_DATA_H