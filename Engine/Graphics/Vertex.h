#ifndef VERTEX_H
#define VERTEX_H

#include "../Math/Vector3.h"

namespace Vault{
	struct Vertex{
		Vector3 position;
		Vector3 normal;
		Vector2 uvCoords;
	};
}

#endif //!VERTEX_H