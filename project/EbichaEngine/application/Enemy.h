#pragma once
#include <memory>
#include "EMath.h"
#include "Object3d.h"
#include "GameObject.h"

// 敵（スライム）
//   今は「指定した位置と向きに生成して置く」だけ（動きは一旦なし）
//   見た目は中の Object3d が持つ
class Enemy : public GameObject {
public:
	// position：置く位置（足元）。yaw：向き（ラジアン）
	void Initialize(const Vector3& position, float yaw);

	// 行列を更新する（画面に正しく映すために、毎フレーム呼ぶ）
	void Update(Input* input) override;
	void Draw3D() override;

	void OnInspector() override;

	const Vector3& GetPosition() const { return object3d_->GetTranslate(); }

	// 当たり判定：体の真ん中を中心にした球
	ColliderShape GetColliderShape() const override { return ColliderShape::Sphere; }
	Sphere GetSphere() const override;

	// 弾に当たったら消える
	void OnCollision(GameObject* other) override;

private:
	static constexpr float kCenterHeight = 1.1f;   // 足元から、体の真ん中までの高さ
	static constexpr float kRadius = 1.4f;         // 当たり判定の半径

	std::unique_ptr<Object3d> object3d_;
};
