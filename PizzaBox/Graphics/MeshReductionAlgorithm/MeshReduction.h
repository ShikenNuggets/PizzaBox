#ifndef MESH_REDUCTION_ALGORITHM_H
#define MESH_REDUCTION_ALGORITHM_H

#include "../Mesh.h" 
#include "MeshPlane.h"

namespace PizzaBox {  
	struct VPlane {
		MeshPlane plane;
		std::vector<unsigned int> ids;

		VPlane(MeshPlane plane_, unsigned int  id1, unsigned int  id2, unsigned int id3) {
			plane = plane_;
			ids.push_back(id1);
			ids.push_back(id2);
			ids.push_back(id3);
		} 
	};

	class MeshReduction {
	public:
		static float thresHold;
		static void ReduceMeshVertices(Mesh* mesh);
	private:
		static std::vector<std::pair<Vertex, Vertex>> validPairs; 
		static std::vector<VPlane> vPlanes;
		 
		static void Setup(std::vector<Vertex> vertices, std::vector<unsigned int> indices);
		static std::vector<MeshPlane> GetPlaneFromList(unsigned int id_);
		static bool IsAnEdge(Vertex v1, Vertex v2); 
		static void CollapseEdges();

		
	}; 
} 
#endif //!MESH_REDUCTION_ALGORITHM_H