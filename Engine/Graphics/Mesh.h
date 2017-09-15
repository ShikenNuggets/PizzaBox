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
		~Mesh();

		void Render(Camera* camera_, GLuint shader_, Vault::Matrix4 modelMatrix_) const;

	};
}//end of namespcae