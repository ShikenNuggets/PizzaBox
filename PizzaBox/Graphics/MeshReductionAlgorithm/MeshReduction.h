#ifndef MESH_REDUCTION_ALGORITHM_H
#define MESH_REDUCTION_ALGORITHM_H

#include "../Mesh.h" 
#include "MeshPlane.h"

namespace PizzaBox {
	struct VertPair {
		std::pair<Vertex*, Vertex*> pair;
		float cost;
		Vertex* contractVertex;			// Contraction

		VertPair(Vertex* A, Vertex* B) : cost(-1.0f), pair(std::pair<Vertex*, Vertex*>(A, B)) {
			//Create the contractVertex
			contractVertex = new Vertex((*A + *B) / 2);
			//Calculate cost
			cost = contractVertex->evaluateCost();
		};

		~VertPair() {  };
	};

	class MeshReduction {
	public:
		static float thresHold;
		static Mesh* ReduceMeshVertices(Mesh* mesh);
		static float simplify_ratio;
	private:
		static std::vector<VertPair> valid_pairs;
		static std::vector<Vertex*> adds;
		static std::vector<Vertex*> removes;
		static std::vector<unsigned int> removesIndices;
		static std::vector<std::pair<unsigned int, unsigned int>> removeIndex;

		static void Setup(std::vector<Vertex*>& vertices, std::vector<unsigned int> indices);
		static bool IsAnEdge(Vertex* v1, Vertex* v2);
		static void Merge(VertPair cad, std::vector<Vertex*>& vertices);
		static void CompleteMerge(std::vector<Vertex*>& vertices, std::vector<unsigned int>& indices);
	};
}
#endif //!MESH_REDUCTION_ALGORITHM_H