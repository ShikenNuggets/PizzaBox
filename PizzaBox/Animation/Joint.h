#ifndef JOINT_H
#define JOINT_H

#include <string>

#include "../Math/Matrix.h"

namespace PizzaBox{
	struct Joint{
		std::string name;
		int parentID;
		Matrix4 inverseBindPose;
		//Matrix4 transform;
	};
}

#endif //!JOINT_H