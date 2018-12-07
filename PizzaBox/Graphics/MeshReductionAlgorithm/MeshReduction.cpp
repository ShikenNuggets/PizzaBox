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
- Select all valid pairs (edges+non-edges)
- Computed minimal cost candidate for each pair (v1,v2)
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
std::vector<Vertex*> MeshReduction::adds;
std::vector<Vertex*> MeshReduction::removes;
std::vector<unsigned int> MeshReduction::removesIndices;
std::vector<std::pair<unsigned int, unsigned int>> MeshReduction::removeIndex;

Mesh* MeshReduction::ReduceMeshVertices(Mesh* mesh) {
	//reverse simplify_ratio to fix %
	simplify_ratio = 1.0f - simplify_ratio;

	// Grabs indices for editing
	std::vector<unsigned int> indices(mesh->indices);

	//Grab copy of vertices from mesh  
	std::vector<Vertex> verticesPrime(mesh->vertexList);
	std::vector<Vertex*> vertices;
	for (Vertex& v : verticesPrime) {
		vertices.push_back(&v);
	}

	//Sets up step 1. Compute Q matrices for all vertices
	Setup(vertices, mesh->indices);

	int total_size = 0;

	//Step 2. Select all valid pairs
	for (Vertex* v : vertices) {
		total_size += v->Adjacent.size();
		for (Vertex* adj : v->Adjacent) {
			if (IsAnEdge(v, adj) == true) {
				valid_pairs.push_back(VertPair(v, adj));
			}
			else if ((v->position - adj->position).Magnitude() < thresHold) {
				valid_pairs.push_back(VertPair(v, adj));
			}
		}
	}

#ifdef _DEBUG
	// Currently unnessary
	// Checks for any pairs with the first and second having the same pointer
	for (auto it = valid_pairs.begin(); it != valid_pairs.end(); it++) {
		if (it->pair.first == it->pair.second) {		// If the pair is the same pointer/ same vertex then we have a duplicate 
			valid_pairs.erase(it);
		}
	}
#endif //! _DEBUG

	//Step 3. Compute the optimal contraction target v¯ for each valid pair(v1, v2).The error v¯^T(Q1 + Q2)v¯ of this target vertex becomes the cost of contracting that pair.
	//This is done in VertPair's constructor

	//Step 4. Place all the pairs in a heap keyed on cost with the minimum cost pair at the top.  
	std::sort(valid_pairs.begin(), valid_pairs.end(), [](const VertPair &pr1, const VertPair &pr2) { return pr1.cost < pr2.cost; });

	//Step 5. Iteratively remove the pair (v1, v2 ) of least cost from the heap, contract this pair, and update the costs of all valid pairs involving v1.
	_ASSERT(valid_pairs.size() != (total_size / 2));
	int simp_size = simplify_ratio * vertices.size();
	int temp = vertices.size() - removes.size() + adds.size();

	while (temp > simp_size) {
		Merge(valid_pairs[0], vertices);
		temp = vertices.size() - removes.size() + adds.size();
	}

	// Clean up vectors
	valid_pairs.clear();
	valid_pairs.shrink_to_fit();

	CompleteMerge(vertices, indices);

	std::vector<Vertex> verticeBeta;
	for (Vertex* v : vertices) {
		verticeBeta.push_back(*v);
	}

	//Return new mesh
	return new Mesh(verticeBeta, indices);
}

void MeshReduction::Setup(std::vector<Vertex*>& vertices, std::vector<unsigned int> indices) {
	// Create the array of planes/triangles/faces in the mesh, sets the id of the vertices in the plane
	for (int i = 0; i < indices.size(); i += 3) {
		MeshPlane* plane = new MeshPlane(vertices[indices[i]], vertices[indices[i + 1]], vertices[indices[i + 2]], indices[i], indices[i + 1], indices[i + 2]);
		//Set up Vertex Adjacent;
		vertices[indices[i]]->AddUniqueAdjacent(vertices[indices[i + 1]]);			vertices[indices[i]]->AddUniqueAdjacent(vertices[indices[i + 2]]);
		vertices[indices[i + 1]]->AddUniqueAdjacent(vertices[indices[i]]);			vertices[indices[i + 1]]->AddUniqueAdjacent(vertices[indices[i + 2]]);
		vertices[indices[i + 2]]->AddUniqueAdjacent(vertices[indices[i]]);			vertices[indices[i + 2]]->AddUniqueAdjacent(vertices[indices[i + 1]]);

		// Adds plane to vertex
		vertices[indices[i]]->planes.push_back(plane);
		vertices[indices[i + 1]]->planes.push_back(plane);
		vertices[indices[i + 2]]->planes.push_back(plane);
	}

	// compute Q matrices for all vertices
	for (Vertex* v : vertices) {
		// (Σ p∈planes(v) planes )	matrix4 made from the sum of all planes to matrices
		Matrix4 Q_ = Matrix4(0.0f);
		for (MeshPlane* plane : v->planes) {
			Q_ += plane->ToMatrix();
		}
		v->SetQ(Q_);
	}
}

bool MeshReduction::IsAnEdge(Vertex* v1, Vertex* v2) {
	return std::find(v1->Adjacent.begin(), v1->Adjacent.end(), v2) != v1->Adjacent.end();
}

void MeshReduction::Merge(VertPair cad, std::vector<Vertex*>& vertices_) {
	Vertex* v1 = cad.pair.first;
	Vertex* v2 = cad.pair.second;
	Vertex* cand = cad.contractVertex;
	int s1 = valid_pairs.size();

	valid_pairs.erase(std::remove_if(valid_pairs.begin(), valid_pairs.end(), [&](VertPair pair) {
		return pair.pair.first == v1 || pair.pair.second == v2 || pair.pair.first == v2 || pair.pair.second == v1;
	}), valid_pairs.end());

	_ASSERT(valid_pairs.size() < s1);	// If something was not removed something went wrong

										//Gather all add from v1, v2 to put into the contracted vertex
	std::vector<Vertex*> adjs;
	for (Vertex* adj : v1->Adjacent) {
		_ASSERT(adj != v1);
		if (adj != v1) {
			adj->Adjacent.erase(std::remove(adj->Adjacent.begin(), adj->Adjacent.end(), v1), adj->Adjacent.end());
			adjs.push_back(adj);
		}
	}
	for (Vertex* adj : v2->Adjacent) {
		_ASSERT(adj != v2);
		if (adj != v2) {
			adj->Adjacent.erase(std::remove(adj->Adjacent.begin(), adj->Adjacent.end(), v2), adj->Adjacent.end());
			adjs.push_back(adj);
		}
	}

	for (Vertex* adj : adjs) {
		// Add adj to cand->adjacent list, Add cand to adj->Adjacent list
		cand->Adjacent.push_back(adj);
		adj->Adjacent.push_back(cand);

		// add new pair
		VertPair pp = VertPair(cand, adj);

		// find its position in sorted pairs
		auto it = valid_pairs.begin();
		while (it != valid_pairs.end() && (it)->cost < pp.cost) {
			it++;
		}
		valid_pairs.insert(it, pp);
	}
	// Aquires planes and replace v1 or v2 with new vertex 
	std::vector<MeshPlane*> planes_;
	for (MeshPlane* p : v1->planes) {
		planes_.push_back(p);
	}
	for (MeshPlane* p : v2->planes) {
		planes_.push_back(p);
	}

	for (MeshPlane* plane : planes_) {
		std::vector<Vertex*> triangle;
		triangle.push_back(plane->v0.first);
		triangle.push_back(plane->v1.first);
		triangle.push_back(plane->v2.first);
		_ASSERT(triangle.size() == 3);

		if (plane->Contains(v1) != nullptr && plane->Contains(v2) != nullptr) {
			// planes should be removed 
			triangle.erase(std::remove(triangle.begin(), triangle.end(), v1), triangle.end());
			triangle.erase(std::remove(triangle.begin(), triangle.end(), v2), triangle.end());
			// Assert if triangle is not 1
			_ASSERT(triangle.size() == 1);

			auto v = *triangle.begin();
			v->planes.erase(std::remove(v->planes.begin(), v->planes.end(), plane), v->planes.end());
			if (v->planes.size() == 0) {
				Debug::LogWarning("Warning! Degenerate vertex...", __FILE__, __LINE__);
			}
		}
		else {
			Vertex* v1ptr = plane->Contains(v1);
			if (v1ptr != nullptr) {
				if (v1ptr == plane->v0.first) {
					plane->v0.first = cand;
					auto first = plane->v0.second;
					auto last = vertices_.size() + adds.size();
					removeIndex.push_back(std::make_pair(first, last));
				}
				else if (v1ptr == plane->v1.first) {
					plane->v1.first = cand;
					auto first = plane->v1.second;
					auto last = vertices_.size() + adds.size();
					removeIndex.push_back(std::make_pair(first, last));
				}
				else if (v1ptr == plane->v2.first) {
					plane->v2.first = cand;
					auto first = plane->v2.second;
					auto last = vertices_.size() + adds.size();
					removeIndex.push_back(std::make_pair(first, last));
				}
			}
			Vertex* v2ptr = plane->Contains(v2);
			if (v2ptr != nullptr) {
				if (v2ptr == plane->v0.first) {
					plane->v0.first = cand;
					auto first = plane->v0.second;
					auto last = vertices_.size() + adds.size();
					removeIndex.push_back(std::make_pair(first, last));
				}
				else if (v2ptr == plane->v1.first) {
					plane->v1.first = cand;
					auto first = plane->v1.second;
					auto last = vertices_.size() + adds.size();
					removeIndex.push_back(std::make_pair(first, last));
				}
				else if (v2ptr == plane->v2.first) {
					plane->v2.first = cand;
					auto first = plane->v2.second;
					auto last = vertices_.size() + adds.size();
					removeIndex.push_back(std::make_pair(first, last));
				}
			}
		}
	}
	// Checks if v1 and v2 are in the list, if assert hit mean they can't find them
	//_ASSERT(std::find(vertices_.begin(), vertices_.end(), v1) == vertices_.end());
	//_ASSERT(std::find(vertices_.begin(), vertices_.end(), v2) == vertices_.end());

	removes.push_back(v1);
	removes.push_back(v2);

	auto first = std::distance(vertices_.begin(), std::find(vertices_.begin(), vertices_.end(), v1));
	auto last = vertices_.size() + adds.size();
	removeIndex.push_back(std::make_pair(first, last));

	first = std::distance(vertices_.begin(), std::find(vertices_.begin(), vertices_.end(), v2));
	last = vertices_.size() + adds.size();
	removeIndex.push_back(std::make_pair(first, last));

	adds.push_back(cand);
}

void MeshReduction::CompleteMerge(std::vector<Vertex*>& vertices_, std::vector<unsigned int>& indices) {
	for(Vertex* v : adds){
		vertices_.push_back(v);
	}

	for(auto pair : removeIndex){
		std::replace(indices.begin(), indices.end(), pair.first, pair.second);
	}

	for(Vertex* v : removes){
		auto it = std::find(vertices_.begin(), vertices_.end(), v);
		int val = std::distance(vertices_.begin(), it);

		vertices_.erase(std::remove(vertices_.begin(), vertices_.end(), v), vertices_.end());

		for(unsigned int& i : indices){
			if(i >= val){
				i--;
			}
		}
	}
	
	//for (Vertex* v : removes) {
	//	vertices_.erase(std::remove(vertices_.begin(), vertices_.end(), v), vertices_.end());
	//}
	//for (unsigned int i : removesIndices) {
	//	indices.erase(std::remove(indices.begin(), indices.end(), i), indices.end());
	//}
	// Add by replacing remvoes v1
}