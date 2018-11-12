#ifndef MESH_REDUCTION_ALGORITHM_H
#define MESH_REDUCTION_ALGORITHM_H

#include "../Mesh.h" 
#include "MeshPlane.h"

namespace PizzaBox {  
	class MeshReduction {
	public:
		static float thresHold;
		static void ReduceMeshVertices(Mesh* mesh);
	private:
		static std::vector<std::pair<Vertex, Vertex>> validPairs; 
		static std::vector<MeshPlane> planes;
		 
		static void Setup(std::vector<Vertex> vertices, std::vector<unsigned int> indices);
		static std::vector<MeshPlane> GetPlaneFromList(unsigned int id_);
		static bool IsAnEdge(Vertex v1, Vertex v2); 
		static void CollapseEdges();

		
	}; 
} 
#endif //!MESH_REDUCTION_ALGORITHM_H