#pragma once
#include "EMath.h"

struct AABB {
	Vector3 min;
	Vector3 max;

	Vector3 GetCenter() const {
		return Vector3{
			(min.x + max.x) * 0.5f,
			(min.y + max.y) * 0.5f,
			(min.z + max.z) * 0.5f
		};
	}
};