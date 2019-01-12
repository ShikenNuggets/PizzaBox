#ifndef SKINNING_DATA_H
#define SKINNING_DATA_H

#include <vector>

namespace PizzaBox{
	struct VertexWeight{
		VertexWeight(unsigned int id_, float weight_) : id(id_), weight(weight_){
		}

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

		inline unsigned int GetJoints() const{
			return static_cast<unsigned int>(jointVertexWeights.size());
		}

		inline unsigned int GetMeshes(unsigned int joint_) const{
			_ASSERT(jointVertexWeights.size() > joint_);
			return static_cast<unsigned int>(jointVertexWeights[joint_].meshVertexWeights.size());
		}

		inline unsigned int GetVerts(unsigned int joint_, unsigned int mesh_) const{
			_ASSERT(jointVertexWeights.size() > joint_);
			_ASSERT(jointVertexWeights[joint_].meshVertexWeights.size() > mesh_);
			return static_cast<unsigned int>(jointVertexWeights[joint_].meshVertexWeights[mesh_].vertexWeights.size());
		}

		inline const PerJointData& GetDataForJoint(unsigned int joint_) const{
			_ASSERT(jointVertexWeights.size() > joint_);
			return jointVertexWeights[joint_];
		}

		inline PerJointData& GetDataForJoint(unsigned int joint_){
			_ASSERT(jointVertexWeights.size() > joint_);
			return jointVertexWeights[joint_];
		}

		inline const std::vector<VertexWeight>& GetVertexWeights(unsigned int joint_, unsigned int mesh_) const{
			_ASSERT(jointVertexWeights.size() > joint_);
			_ASSERT(jointVertexWeights[joint_].meshVertexWeights.size() > mesh_);
			return jointVertexWeights[joint_].meshVertexWeights[mesh_].vertexWeights;
		}

		inline std::vector<VertexWeight>& GetVertexWeights(unsigned int joint_, unsigned int mesh_){
			_ASSERT(jointVertexWeights.size() > joint_);
			_ASSERT(jointVertexWeights[joint_].meshVertexWeights.size() > mesh_);
			return jointVertexWeights[joint_].meshVertexWeights[mesh_].vertexWeights;
		}
	};
}

#endif //!SKINNING_DATA_H