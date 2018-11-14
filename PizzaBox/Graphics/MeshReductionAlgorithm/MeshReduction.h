#ifndef MESH_REDUCTION_ALGORITHM_H
#define MESH_REDUCTION_ALGORITHM_H

#include "../Mesh.h" 
#include "MeshPlane.h"

namespace PizzaBox {  
	struct VertPair {
		std::pair<Vertex*, Vertex*> pair;
		float cost;
		Vertex contractVertex;			// Contraction

		VertPair(Vertex* A, Vertex* B) : cost(-1.0f), pair(std::pair<Vertex*, Vertex*>(A, B)) { 
			//Create the contractVertex
			contractVertex = (*pair.first + *pair.second) / 2;
			//Calculate cost
			cost = contractVertex.evaluateCost();
		};
		~VertPair() {
			delete pair.first;
			pair.first = nullptr;

			delete pair.second;
			pair.second = nullptr;
		}
	};

	class MeshReduction {
	public:
		static float thresHold;
		static Mesh* ReduceMeshVertices(Mesh* mesh);
		static float simplify_ratio;
	private:
		static std::vector<VertPair> valid_pairs;
		static std::vector<MeshPlane> planes;
		 
		static void Setup(std::vector<Vertex>& vertices, std::vector<unsigned int> indices);
		static std::vector<MeshPlane> AttachedPlanes(Vertex v);
		static bool IsAnEdge(Vertex v1, Vertex v2);
		static void Merge(VertPair* cad, std::vector<Vertex>& vertices);
	}; 
} 
#endif //!MESH_REDUCTION_ALGORITHM_H