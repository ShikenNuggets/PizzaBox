#include "Vertex.h"
#include "glew.h"
#include <vector>
#include "Camera.h"
namespace Vault {
	class Mesh {


	private:
		GLuint VAO, VBO;						//VBO: Vertex Buffer Object / VAO: Vertex Array Object
		
		void GenerateBuffers();
	public:
		std::vector<Vertex> vertexList;
		std::vector<Vector3> normals;
		std::vector<Vector2> uvCoords;
		std::vector<GLuint> indices;

		Mesh(std::vector<Vertex>* vertList_, std::vector<Vector3>* norm_, std::vector<Vector2>* uvcoords_);
		Mesh();//just put this here so it would stop annoying me
		~Mesh();

		void Draw() const;

	};
}//end of namespcae