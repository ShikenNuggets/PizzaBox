#ifndef VERTEX_H
#define VERTEX_H

#include "../Math/Vector3.h"
//"../Engine/GameInterface.h"

namespace Vault{
	struct Vertex{
		Vector3 position;
		Vector3 color;	//This will be a range from 0-1 instead of 0-255
	};
}

#endif //!VERTEX_H