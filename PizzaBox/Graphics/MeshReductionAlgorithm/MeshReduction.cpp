#include "MeshReduction.h"
#include <string>
#include <algorithm>
#include "../../Tools/Debug.h"

using namespace PizzaBox;

// Notes and other comments 

	/* 
		The error quadrics derived earlier do not make any allowance for open boundaries. 

						Quick Reduction Algorithm Summary
			1. Compute the Q matrices for all the initial vertices. 

			2. Select all valid pairs. 
				
			3. Compute the optimal contraction target v¯ for each valid pair (v1, v2 ). The error v¯^T(Q1 +Q2)v¯ of this target vertex becomes
			the cost of contracting that pair. 
					
			4. Place all the pairs in a heap keyed on cost with the minimum cost pair at the top. 
		
			5. Iteratively remove the pair (v1, v2 ) of least cost from the heap, contract this pair, and update the costs of all 
			valid pairs involving v1.  
	*/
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

		**level surface is a quadric surface
			 Matrix4 Q = v.Q;
			 float err = (Q[0] * (v.position.x * v.position.x))
			 + (2 * Q[4] * v.position.x * v.position.y) + (2 * Q[2] * v.position.x * v.position.z) + (2 * Q[3] * v.position.x)
			 + (Q[5] * (v.position.y * v.position.y)) + (2 * Q[6] * v.position.y * v.position.z) + (2 * Q[7])
			 + (Q[10] * (v.position.z * v.position.z)) + (2 * Q[11] * v.position.z) + Q[15];

	*/
	/*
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
 
//init static
float MeshReduction::thresHold = 0.0f;
float MeshReduction::simplify_ratio = 0.5f;
std::vector<VertPair> MeshReduction::valid_pairs = std::vector<VertPair>();

Mesh* MeshReduction::ReduceMeshVertices(Mesh* mesh) {
	//Grab copy of vertices from mesh 
	std::vector<Vertex> vertices(mesh->vertexList);
	
	Debug::Log("Started Vertice Count: " + std::to_string(vertices.size()));

	//Sets up step 1. Compute Q matrices for all vertices
	Setup(vertices, mesh->indices); 

	int total_size = 0;
	
	//Step 2. Select all valid pairs
	for(Vertex& v : vertices) {
		total_size += v.Adjacent.size();
		for(unsigned int adj : v.Adjacent) { 
				if (IsAnEdge(v, vertices[adj], vertices) == true) {
					valid_pairs.push_back(VertPair(&v, &vertices[adj]));
				}
				else if ((v.position - vertices[adj].position).Magnitude() < thresHold) {
					valid_pairs.push_back(VertPair(&v, &vertices[adj]));
				} 
		} 
	} 

	//Step 3. Compute the optimal contraction target v¯ for each valid pair(v1, v2).The error v¯^T(Q1 + Q2)v¯ of this target vertex becomes the cost of contracting that pair.
	//This is done in VertPair's constructor 

	//Step 4. Place all the pairs in a heap keyed on cost with the minimum cost pair at the top.  
	std::sort(valid_pairs.begin(), valid_pairs.end(), [](const VertPair &pr1, const VertPair &pr2) { return pr1.cost < pr2.cost; });

	//Step 5. Iteratively 
	//remove the pair (v1, v2 ) of least cost from the heap, contract this pair, and update the costs of all valid pairs involving v1.
	//_ASSERT(valid_pairs.size() == total_size / 2);
	float simp_size = simplify_ratio * vertices.size();
	while (vertices.size() > simp_size) {
		Merge(valid_pairs[0], vertices);
	}
	
	// Clean up vectors
	valid_pairs.clear();
	valid_pairs.shrink_to_fit(); 

	Debug::Log("End Vertice Count: " + std::to_string(vertices.size()));

	//Return new mesh
	return new Mesh(vertices, mesh->indices);
}

void MeshReduction::Setup(std::vector<Vertex>& vertices, std::vector<unsigned int> indices) {
	Debug::Log("Start");
	// Create the array of planes/triangles/faces in the mesh, sets the id of the vertices in the plane
	for (int i = 0; i < indices.size(); i) { 
		MeshPlane plane = MeshPlane(vertices[indices[i]], vertices[indices[i + 1]], vertices[indices[i + 2]]);

		vertices[indices[i]].AddUniqueAdjacent(indices[i + 1]);						vertices[indices[i]].AddUniqueAdjacent(indices[i + 1]); 
		vertices[indices[i + 1]].AddUniqueAdjacent(indices[i]);						vertices[indices[i + 1]].AddUniqueAdjacent(indices[i + 2]); 
		vertices[indices[i + 2]].AddUniqueAdjacent(indices[i]);						vertices[indices[i + 2]].AddUniqueAdjacent(indices[i + 1]); 
		i += 3;
	} 

	// compute Q matrices for all vertices
	for (Vertex& v : vertices) {  
		// (Σ p∈planes(v) planes )	matrix4 made from the sum of all planes to matrices
		Matrix4 Q_ = Matrix4(0.0f);
		for (int i = 0; i < 0; i++) {
			//Q_ += plane.ToMatrix();
		}
		v.SetQ(Q_);
	} 
} 

bool MeshReduction::IsAnEdge(const Vertex& v1, const Vertex& v2, const std::vector<Vertex>& vertices) {
	for (unsigned int adj : v1.Adjacent) { 
		if (vertices[adj] == v2) {
			return true;
		}
	} 
	return false;
}

void MeshReduction::Merge(VertPair& cad, std::vector<Vertex>& vertices) {
	Vertex* v1 = cad.A;
	Vertex* v2 = cad.B;
	Vertex cand = cad.contractVertex;
	int s1 = valid_pairs.size();

	valid_pairs.erase(std::remove_if(valid_pairs.begin(), valid_pairs.end(), [&](VertPair pair) { 
		return pair.A == v1 || pair.B == v2 || pair.A == v2 || pair.B == v1;
	}), valid_pairs.end());
	
	//Get the adjacent vertices of v1 and v2
	std::vector<unsigned int> adjs; 
	for (unsigned int adj : v1->Adjacent) { 
		//_ASSERT(adj != v1);
		/*if (adj != v2) { 
			adjs.push_back(adj);
		}*/
	}
	for (unsigned int adj : v2->Adjacent) {
		//_ASSERT(adj != v2);
		/*if (adj != v1) {
			adjs.push_back(adj);
		}*/
	}
	Debug::Log("Wait: " );

	//attach them to v` and remove v1 ad v2 from them
	for (unsigned int adj : adjs) {
		cand.Adjacent.push_back(adj);
		/*if (adj->Adjacent.size() > 0) {
			adj->Adjacent.erase(std::remove(adj->Adjacent.begin(), adj->Adjacent.end(), v1), adj->Adjacent.end());
			adj->Adjacent.erase(std::remove(adj->Adjacent.begin(), adj->Adjacent.end(), v2), adj->Adjacent.end());
		}
		
		adj->Adjacent.push_back(&cand);*/

		// add new pair
		/*VertPair pp = VertPair(&cand, adj);*/

		// find its position in sorted pairs
		auto it = valid_pairs.begin();
		/*while (it != valid_pairs.end() && (it)->cost < pp.cost) {
			it++;
		}
		valid_pairs.insert(it, pp);*/
	}
	//Gets all the planes from v1 and v2
	//std::vector<MeshPlane> planes_;
	//for (MeshPlane p : v1->planes) {
	//	planes_.push_back(p);
	//}
	//for (MeshPlane p : v2->planes) {
	//	planes_.push_back(p);
	//}
	////remove v1 and v2 from said planes, attaches v` in their place
	//for (MeshPlane plane : planes_) {
	//	std::vector<Vertex*> triangle;
	//	triangle.push_back(&plane.v0);
	//	triangle.push_back(&plane.v1);
	//	triangle.push_back(&plane.v2);

	//	if (plane.Contains(v1) && plane.Contains(v2)) {
	//		// planes should be removed
	//		triangle.erase(std::remove(triangle.begin(), triangle.end(), v1), triangle.end());
	//		triangle.erase(std::remove(triangle.begin(), triangle.end(), v2), triangle.end()); 

	//		auto v = *triangle.begin(); 
	//		v->planes.erase(std::remove(v->planes.begin(), v->planes.end(), plane), v->planes.end());
	//		if (v->planes.size() == 0) {
	//			Debug::LogWarning("Warning! Degenerate vertex...", __FILE__, __LINE__);
	//		}
	//	}
	//	else {
	//		if (plane.Contains(v1)) {
	//			Vertex* v = plane.Contains(v1);
	//			if (v == &plane.v0) { 
	//				plane.v0 = cand;
	//			}
	//			if (v == &plane.v1) {
	//				plane.v1 = cand;
	//			}
	//			if (v == &plane.v2) {
	//				plane.v2 = cand;
	//			} 
	//		}
	//		if (plane.Contains(v2)) {
	//			Vertex* v = plane.Contains(v2);
	//			if (v == &plane.v0) {
	//				plane.v0 = cand;
	//			}
	//			if (v == &plane.v0) {
	//				plane.v0 = cand;
	//			}
	//			if (v == &plane.v0) {
	//				plane.v0 = cand;
	//			} 
	//		}
	//	}
	//}
	//removes the old vertices and puts cand(v`) 
	
	//_ASSERT(std::find(vertices.begin(), vertices.end(), *v1) != vertices.end());
	//_ASSERT(std::find(vertices.begin(), vertices.end(), *v2) != vertices.end());
	vertices.erase(std::remove(vertices.begin(), vertices.end(), *v1), vertices.end());
	vertices.erase(std::remove(vertices.begin(), vertices.end(), *v2), vertices.end());
	
	vertices.push_back(cand);
}