#include "Collision.h"
#include <algorithm>

// 球と球：中心どうしの距離 <= 半径の合計 なら当たり
// 平方根（sqrt）は重いので、2乗のまま比べる（どちらもプラスなので、大小の関係は変わらない）
bool IsCollision(const Sphere& a, const Sphere& b) {
	float dx = a.center.x - b.center.x;
	float dy = a.center.y - b.center.y;
	float dz = a.center.z - b.center.z;
	float r = a.radius + b.radius;
	return dx * dx + dy * dy + dz * dz <= r * r;
}

// 箱と箱：x・y・z の3つの軸すべてで範囲が重なっていれば当たり
// 1つでも重なっていない軸があれば、当たっていない
bool IsCollision(const AABB& a, const AABB& b) {
	return a.min.x <= b.max.x && a.max.x >= b.min.x &&
	       a.min.y <= b.max.y && a.max.y >= b.min.y &&
	       a.min.z <= b.max.z && a.max.z >= b.min.z;
}

// 球と箱：球の中心に一番近い「箱の中の点」を求め、その点が球の中に入っていれば当たり
// 中心の x・y・z を、それぞれ箱の min〜max におさめる（clamp）と、その点になる
bool IsCollision(const Sphere& sphere, const AABB& aabb) {
	Vector3 closest = {
		std::clamp(sphere.center.x, aabb.min.x, aabb.max.x),
		std::clamp(sphere.center.y, aabb.min.y, aabb.max.y),
		std::clamp(sphere.center.z, aabb.min.z, aabb.max.z),
	};
	float dx = closest.x - sphere.center.x;
	float dy = closest.y - sphere.center.y;
	float dz = closest.z - sphere.center.z;
	return dx * dx + dy * dy + dz * dz <= sphere.radius * sphere.radius;
}
