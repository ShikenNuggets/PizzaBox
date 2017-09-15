#ifndef TRANSFORM_H
#define TRANSFORM_H

#include "Math/VaultMath.h"

namespace Vault{
	class Transform{
	public:
		Transform(Vector3 pos_ =	Vector3(0.0f, 0.0f, 0.0f),
									Vector3 rot_ = Vector3(0.0f, 0.0f, 0.0f),
									Vector3 scale_ = Vector3(1.0f, 1.0f, 1.0f))
									: position(pos_), rotation(rot_), scale(scale_){};
		~Transform(){}

		Vector3 position;
		Vector3 rotation;
		Vector3 scale;
	};
}

#endif //!TRANSFORM_H