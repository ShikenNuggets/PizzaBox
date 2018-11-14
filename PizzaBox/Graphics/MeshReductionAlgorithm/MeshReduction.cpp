#include "MeshReduction.h"
#include <string>
#include <algorithm>
#include "../../Tools/Debug.h"

using namespace PizzaBox;

// Notes and other comments 

	/* 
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
			- Select all valid pairs (edges+non-edges)			- Computed minimal cost candidate for each pair (v1,v2)
		- Iteration
			- select lowest cost pair (v1, v2)
			- contract (v1, v2) -Q for new vertex is Q1+Q2
			- Update all pairs involving v1 & v2
		- Open boundaries may be eaten away
			- For each edge with a single incident face, assign large weight & add into endpoints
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


//init static
float MeshReduction::thresHold = 0.0f;
float MeshReduction::simplify_ratio = 0.5f;
std::vector<VertPair> MeshReduction::valid_pairs; 
std::vector<MeshPlane> MeshReduction::planes;

Mesh* MeshReduction::ReduceMeshVertices(Mesh* mesh) {
	//Grab copy of vertices from mesh 
	std::vector<Vertex> vertices(mesh->vertexList);
	 
	//Sets up step 1. Compute Q matrices for all vertices
	Setup(vertices, mesh->indices);

	int total_size = 0;
	
	//Step 2. Select all valid pairs
	for(Vertex v : vertices) {
		total_size += v.Adjacent.size();
		for(Vertex* adj : v.Adjacent) {
			if (IsAnEdge(v, *adj))
				valid_pairs.push_back(VertPair(&v, adj));
			if ((v.position - adj->position).Magnitude() < thresHold)
				valid_pairs.push_back(VertPair(&v, adj));
		}
	} 

	//Step 3. Compute the optimal contraction target v¯ for each valid pair(v1, v2).The error v¯^T(Q1 + Q2)v¯ of this target vertex becomes the cost of contracting that pair.
		//This is done in VertPair's constructor

	//Step 4. Place all the pairs in a heap keyed on cost with the minimum cost pair at the top.  
	std::sort(valid_pairs.begin(), valid_pairs.end(), [](const VertPair &pr1, const VertPair &pr2) { return pr1.cost < pr2.cost; });

	//Step 5. Iteratively remove the pair (v1, v2 ) of least cost from the heap, contract this pair, and update the costs of all valid pairs involving v1.
	_ASSERT(valid_pairs.size() == total_size / 2);
	int simp_size = simplify_ratio * vertices.size();
	while (vertices.size() > simp_size) {
		VertPair cand = valid_pairs[0];
		Merge(&cand, vertices);
	}
	
	//Return new mesh
	return new Mesh(vertices, mesh->indices);
}

void MeshReduction::Setup(std::vector<Vertex>& vertices, std::vector<unsigned int> indices) {
	// Create the array of planes/triangles/faces in the mesh, sets the id of the vertices in the plane
	for (int i = 0; i < indices.size(); i += 3) { 
		planes.push_back(MeshPlane(vertices[indices[i]], vertices[indices[i + 1]], vertices[indices[i + 2]]));
	} 

	// compute Q matrices for all vertices
	for (Vertex v : vertices) { 
		// Grab all planes that v is attached to
		std::vector<MeshPlane> planes_V = AttachedPlanes(v);
		// (Σ p∈planes(v) planes )	matrix4 made from the sum of all planes to matrices
		Matrix4 Q_ = Matrix4(0.0f);
		for (MeshPlane plane : planes_V) {
			Q_ += plane.ToMatrix();
		}
		v.SetQ(Q_);
	}
}

std::vector<MeshPlane> MeshReduction::AttachedPlanes(Vertex v) {
	std::vector<MeshPlane> temp;
	for (MeshPlane p : planes) {
		if (p.v0 == &v || p.v1 == &v || p.v2 == &v) {
			temp.push_back(p);
		}
	}
	return temp;
}

bool MeshReduction::IsAnEdge(Vertex v1, Vertex v2) {
	if (std::find(v1.Adjacent.begin(), v1.Adjacent.end(), &v2) != v1.Adjacent.end()) {
		return true;
	} 
	return false;
}

void MeshReduction::Merge(VertPair* cad, std::vector<Vertex>& vertices) {
	Vertex* v1 = cad->pair.first;
	Vertex* v2 = cad->pair.second;
	Vertex cand = cad->contractVertex;
	int s1 = valid_pairs.size();

	valid_pairs.erase(std::remove_if(valid_pairs.begin(), valid_pairs.end(), [&](VertPair pair) { 
		return pair.pair.first == v1 || pair.pair.second == v2 || pair.pair.first == v2 || pair.pair.second == v1; 
	}), valid_pairs.end());

	_ASSERT(valid_pairs.size() < s1);

	std::vector<Vertex*> adjs;
	for (Vertex* adj : v1->Adjacent) {
		_ASSERT(adj != v1);
		if (adj != v1) {
			adjs.push_back(adj);
		}
	}
	for (Vertex* adj : v2->Adjacent) {
		_ASSERT(adj != v2);
		if (adj != v2) {
			adjs.push_back(adj);
		}
	}

	for (Vertex* adj : adjs) {
		cand.Adjacent.push_back(adj);
		adj->Adjacent.erase(std::remove(adj->Adjacent.begin(), adj->Adjacent.end(), v1), adj->Adjacent.end());
		adj->Adjacent.erase(std::remove(adj->Adjacent.begin(), adj->Adjacent.end(), v2), adj->Adjacent.end());
		adj->Adjacent.push_back(&cand);

		// add new pair
		VertPair pp = VertPair(&cand, adj);

		// find its position in sorted pairs
		auto it = valid_pairs.begin();
		while (it != valid_pairs.end() && (it)->cost < pp.cost) {
			it++;
		}
		valid_pairs.insert(it, pp);
	}
	//fixes planes 
	std::vector<MeshPlane> planes_;
	for (MeshPlane p : AttachedPlanes(*v1)) {
		planes_.push_back(p);
	}
	for (MeshPlane p : AttachedPlanes(*v2)) {
		planes_.push_back(p);
	}

	for (MeshPlane plane : planes_) {
		std::vector<Vertex*> triangle;
		triangle.push_back(plane.v0);
		triangle.push_back(plane.v1);
		triangle.push_back(plane.v2);
		_ASSERT(triangle.size() == 3);

		if (plane.Contains(v1) && plane.Contains(v2)) {
			// planes should be removed
			triangle.erase(std::remove(triangle.begin(), triangle.end(), v1), triangle.end());
			triangle.erase(std::remove(triangle.begin(), triangle.end(), v2), triangle.end());
			_ASSERT(triangle.size() == 1);

			auto v = *triangle.begin();
			std::vector<MeshPlane> planesWithV = AttachedPlanes(*v);
			planes.erase(std::remove(planes.begin(), planes.end(), plane), planes.end()); 
			if (planes.size() == 0) {
				Debug::LogWarning("Warning! Degenerate vertex...", __FILE__, __LINE__);
			}
		}
		else {
			if (plane.Contains(v1)) {
				Vertex* v = plane.Contains(v1);
				if (v == plane.v0) { 
					plane.v0 = &cand;
				}
				if (v == plane.v1) {
					plane.v1 = &cand;
				}
				if (v == plane.v2) {
					plane.v2 = &cand;
				} 
			}
			if (plane.Contains(v2)) {
				Vertex* v = plane.Contains(v2);
				if (v == plane.v0) {
					plane.v0 = &cand;
				}
				if (v == plane.v0) {
					plane.v0 = &cand;
				}
				if (v == plane.v0) {
					plane.v0 = &cand;
				} 
			}
		}
	}
	//removes the old vertices and puts cand(v`) 
	
	_ASSERT(std::find(vertices.begin(), vertices.end(), *v1) != vertices.end());
	_ASSERT(std::find(vertices.begin(), vertices.end(), *v2) != vertices.end());
	vertices.erase(std::remove(vertices.begin(), vertices.end(), *v1), vertices.end());
	vertices.erase(std::remove(vertices.begin(), vertices.end(), *v2), vertices.end());
	
	vertices.push_back(cand);
}