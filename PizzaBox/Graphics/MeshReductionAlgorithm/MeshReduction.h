#ifndef MESH_REDUCTION_ALGORITHM_H
#define MESH_REDUCTION_ALGORITHM_H

#include "../Mesh.h" 
#include "MeshPlane.h"
#include "../../Tools/Debug.h"
namespace PizzaBox {  
	struct VertPair {
		Vertex* A;
		Vertex* B;
		float cost;
		Vertex contractVertex;			// Contraction

		VertPair(Vertex* A_, Vertex* B_) : cost(-1.0f), A(A_), B(B_) {
			//Create the contractVertex
			contractVertex = Vertex((*A + *B) / 2);
			contractVertex.SetQ((A->Q + B->Q));
			//Calculate cost
			cost = contractVertex.evaluateCost();
		};
		~VertPair() { }
	};

	class MeshReduction {
	public:
		static float thresHold;
		static Mesh* ReduceMeshVertices(Mesh* mesh);
		static float simplify_ratio;
	private:
		static std::vector<VertPair> valid_pairs; 
		 
		static void Setup(std::vector<Vertex>& vertices, std::vector<unsigned int> indices); 
		static bool IsAnEdge(const Vertex& v1, const Vertex& v2, const std::vector<Vertex>& vertices);
		static void Merge(VertPair& cad, std::vector<Vertex>& vertices);
	}; 
} 
#endif //!MESH_REDUCTION_ALGORITHM_H