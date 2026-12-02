#pragma once
#include "Sphere.h"
#include "AABB.h"

// 2つの形が重なっているか（当たっているか）を調べる
// 名前が同じで引数の型だけ違う関数（オーバーロード）なので、渡した形に合うものが呼ばれる

// 球と球
bool IsCollision(const Sphere& a, const Sphere& b);

// 箱（AABB）と箱
bool IsCollision(const AABB& a, const AABB& b);

// 球と箱
bool IsCollision(const Sphere& sphere, const AABB& aabb);
