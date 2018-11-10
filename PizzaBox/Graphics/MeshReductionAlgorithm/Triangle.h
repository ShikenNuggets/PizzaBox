#ifndef MESH_TRIANGLE_H
#define MESH_TRIANGLE_H
 
#include "Vertex.h"

namespace PizzaBox {
	struct Triangle { 
		Triangle(Vertex v1_, Vertex v2_, Vertex v3_);
		~Triangle(); 

		Vertex v1;
		Vertex v2;
		Vertex v3;
	};
}
#endif //!MESH_TRIANGLE_H