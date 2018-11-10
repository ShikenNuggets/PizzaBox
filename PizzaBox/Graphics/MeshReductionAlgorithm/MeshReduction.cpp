#include "MeshReduction.h"
#include <string>
#include <algorithm>
using namespace PizzaBox;

/* 
					Quick Reduction Algorithm Summary
		1. Compute the Q matrices for all the initial vertices. 
			2. Select all valid pairs. 
				3. Compute the optimal contraction target v¯ for each valid pair
				(v1, v2 ). The error v¯^T(Q1 +Q2)v¯ of this target vertex becomes
				the cost of contracting that pair. 
					4. Place all the pairs in a heap keyed on cost with the minimum
					cost pair at the top. 
						5. Iteratively remove the pair (v1, v2 ) of least cost from the heap,
						contract this pair, and update the costs of all valid pairs involving
						v1.  
*/
/* 
								Things to remember 
		- Contraction is written like: (v1, v2 ) → v`
		- A is Contraction when you  moves the vertices v1 and v2 to the new position v`, connects all their incident edges to v1, and deletes the vertex
		  v2. Subsequently, any edges or faces which have become degenerate are removed.

		  Each vertex v needs an associated set of planes
			  - initialize with planes of incident faces in original
			  - merge sets when contracting pairs
			  - initial error of each vertex is 0
		- For a given point v, measure sum of squared distances to associated set of planes.
		- Locally, distance to plane equals distance to face

		v^T = this is the transpose of the vertex
*/
/*
					Order
	- Grab mesh
	- Grab vertices from mesh 
	- Create list of triangle using vertices and mesh indices
		- Triangles when create add unique vertices pair to Edge list
	// this can be ingnored for now							- Have Vertice know who they are connect to with std::vector<vertex> neighbours
	- compute Q matrices for all vertices  
	- for loop (int i = 0; i < vertices.size(); i++){
		for loop (int j = 1; j < vertices.size(); j++){
			- If( IsAnEdge(vertices[i],vertices[j]) )
				-Add to validPairs
			- If( (vertices[i] − vertices[j]).Magntude < t)
				-Add to validPairs 
		 }
	  }	
	  //                               v`     cost
	  create a std::vector<std::pair<Vertex, float>> contraction;
	- for loop(){
		//Using reference of validPairs without changing it
		- do (v1, v2 ) → v`
		- calculate cost:  The error v¯T(Q1 +Q2 )v¯ of this target vertex becomes the cost of contracting that pair.
		-Add to contraction
	  }
	- sort contraction from lowest cost to highest

	-Iteratively remove the pair (v1, v2 ) of least cost from the heap
	-contract this pair, and update the costs of all valid pairs involving v1.
	
*/

/*
							Outline
	- Initialization
		- Compute the Q matrices for all initial vertices
		- Select all valid pairs (edges+non-edges)		- Computed minimal cost candidate for each pair (v1,v2)
	- Iteration
		- select lowest cost pair (v1, v2)
		- contract (v1, v2) -Q for new vertex is Q1+Q2
		- Update all pairs involving v1 & v2
	- Open boundaries may be eaten away
		- For each edge with a single incident face, assign large weight & add into endpoints
*/
float MeshReduction::thresHold = 0;
std::vector<std::pair<Vertex, Vertex>> MeshReduction::validPairs;
std::vector<VPlane> MeshReduction::vPlanes;
/*
	compute the initial Q matrices from which the error metric 1 is constructed.

	A quadric matrix Q is a 4x4 symmetric matrix assigns real number to every point v by:

	gonna need to transpose the matxrix

						   q11 q12 q13 q14 [ x ]
						   q12 q22 q23 q24 [ y ]
	v^T Qv = [x, y, z, 1]  q13 q23 q33 q34 [ z ]
						   q14 q24 q34 q44 [ 1 ]

	___________________________________________________________________________________________________________________
	**level surface is a quadric surface, it is defined as:
	v^T * Q * v = q11x^2 + 2q12xy + 2q13xz + 2q14x   + q22y^2 + 2q23yz + 2q24 + q33z^2 + 2q34z + q44

		 //		**level surface is a quadric surface
		 Matrix4 Q = v.Q;
		 float err = (Q[0] * (v.position.x * v.position.x))
		 + (2 * Q[4] * v.position.x * v.position.y) + (2 * Q[2] * v.position.x * v.position.z) + (2 * Q[3] * v.position.x)
		 + (Q[5] * (v.position.y * v.position.y)) + (2 * Q[6] * v.position.y * v.position.z) + (2 * Q[7])
		 + (Q[10] * (v.position.z * v.position.z)) + (2 * Q[11] * v.position.z) + Q[15];

*/
/*
________________________________rewriting the below, above so it neater________________________________________________
		 - symmetric 4×4 matrix Q with each vertex
		 define the error at vertex v = [vx vy vz 1]^T to be the quadratic form triangle(v) = v^TQv.

		 We can associate a set of planes with each vertex, and we can define the error of the
		 vertex with respect to this set as the sum of squared distances to its planes:
			triangle(v) = 1([vx vy vz 1]T) = Σ /  p∈planes(v) (pTv)^2

		 where p = [a,b,c,d]^T represents the plane defined by the equation
			 ax + by + cz + d = 0 where a2 + b2 + c2 = 1.

		 this can also be written as 
			triangle(v) = Σ / p∈planes(v) * (v^T * p) * (p^T * v)
			= Σ / p∈planes(v) v^T * (pp^T) * v
			= vT * ( Σ / p∈planes(v) * Kp) * v

		 where Kp is the matrix: Kp = pp^T = 
						a2 ab ac ad
						ab b2 bc bd
						ac bc c2 cd
						ad bd cd d2 

		 Note: the level surface triangle(v) = ϵ, which is the set
		 of all points whose error with respect to Q is ϵ, is a quadric surface.
________________________________________________________________________________________________________________________________________________
*/
 
void MeshReduction::ReduceMeshVertices(Mesh* mesh) {
	//  Grab vertices from mesh 
	std::vector<Vertex> vertices = mesh->vertexList;
	 
	//Runs setup to create plane for making the Q matrix4
	Setup(vertices, mesh->indices);
	// compute Q matrices for all vertices
	for (Vertex v : vertices) {  
		//Grab all plane that v is apart of
		std::vector<MeshPlane> planes = GetPlaneFromList(v.id); 
		// (Σ p∈planes(v) planes )					matrix4 made from the sum of all planes matrices that v is apart of
		for (MeshPlane plane : planes) {
			v.Q = v.Q + plane.ToMatrix();
		}
		//  v^T * v.Q * v
		//v^T * Q * v = q11x^2 + 2q12xy + 2q13xz + 2q14x   + q22y^2 + 2q23yz + 2q24 + q33z^2 + 2q34z + q44
		v.calculateError();
		
	}
	// Selecting the Valid Pairs
	for(int i = 0; i < vertices.size(); i++) {
		for(int j = 1; j < vertices.size(); j++) {
			if (IsAnEdge(vertices[i], vertices[j]) )
				validPairs.push_back(std::pair<Vertex, Vertex>(vertices[i], vertices[j]));
			if((vertices[i].position - vertices[j].position ).Magnitude() < thresHold)
				validPairs.push_back(std::pair<Vertex, Vertex>(vertices[i], vertices[j]));
		}
	}
	//Select all valid pairs(edges + non - edges)	
	//Computed minimal cost candidate for each pair(v1, v2)
	std::vector<std::pair< std::pair<Vertex, Vertex>, std::pair<Vertex, float> > > lowestCost;

}

void MeshReduction::Setup(std::vector<Vertex> vertices, std::vector<unsigned int> indices) {
	// Create the array of planes in the mesh, sets the id of the vertices in the plane
	for (int i = 0; i < indices.size(); i += 3) { 
		vPlanes.push_back(VPlane(
			MeshPlane::ConstructFromPoints(vertices[indices[i]].position, vertices[indices[i + 1]].position, vertices[indices[i + 2]].position),
			vertices[indices[i]].id,
			vertices[indices[i+1]].id,
			vertices[indices[i+2]].id));
	}
}

std::vector<MeshPlane> MeshReduction::GetPlaneFromList(unsigned int id_) {
	std::vector<MeshPlane> temp;
	for (VPlane plane_ : vPlanes) {
		if (plane_.ids[0] == id_ || plane_.ids[1] == id_ || plane_.ids[3] == id_) {
			temp.push_back(plane_.plane);
		}
	} 
	return temp;
}

bool MeshReduction::IsAnEdge(Vertex v1, Vertex v2) {
	bool results = false;

	for (VPlane plane_ : vPlanes) {
		// 0 - 1
		if (plane_.ids[0] == v1.id && plane_.ids[1] == v2.id) {
			return true;
		}
		// 0 - 2
		else if (plane_.ids[0] == v1.id && plane_.ids[2] == v2.id) {
			return true;
		}
		// 1 - 0
		else if (plane_.ids[1] == v1.id && plane_.ids[0] == v2.id) {
			return true;
		}
		// 1 - 2
		else if (plane_.ids[1] == v1.id && plane_.ids[2] == v2.id) {
			return true;
		}
		// 2 - 0
		else if (plane_.ids[2] == v1.id && plane_.ids[0] == v2.id) {
			return true;
		}
		// 2 - 1
		else if (plane_.ids[2] == v1.id && plane_.ids[1] == v2.id) {
			return true;
		}
	}

	return false;
}

void MeshReduction::CollapseEdges() {
	//			This is probably wrong
		//for (int i = 0; i < validPairs.size(); i++) { 
		//	Vertex tmp = validPairs[i].second;
		//	/*	Collapse vertices that attach to second, to first		*/
		//	for (int j = i; j < validPairs.size(); j++) {
		//		if (i == j) return; 
		//		/*		If any other pairs have v2 attached, attch to first	and remove */
		//		if (validPairs[j].first == tmp) {
		//			validPairs.push_back(validPairs[j]);
		//			//----------------------Remove element by value--------------------------- 
		//			validPairs.erase(std::remove(validPairs.begin(), validPairs.end(), validPairs[j]), validPairs.end());
		//			//------------------------------------------------------------------------
		//		}
		//		else if (validPairs[j].second == tmp) {
		//			validPairs.push_back(validPairs[j]);
		//			//----------------------Remove element by value--------------------------- 
		//			validPairs.erase(std::remove(validPairs.begin(), validPairs.end(), validPairs[j]), validPairs.end());
		//			//------------------------------------------------------------------------
		//		}
		//	} 
		//}
	
	


}