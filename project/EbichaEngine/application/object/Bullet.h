#pragma once
#include <memory>
#include "EMath.h"
#include "Object3d.h"
#include "GameObject.h"

// 弾：発射した位置から、狙った位置まで、線形補間で等速に進む。着いたら消える
//
//   位置 = start + (target - start) × t   （t：0 = 発射した位置、1 = 狙った位置）
//
//   t を毎フレーム「速さ ÷ 距離」ずつ増やすので、遠くても近くても、
//   1フレームで進む距離は同じ（＝等速）になる
class Bullet : public GameObject {
public:
	// start：発射する位置。target：狙う位置。speed：1フレームで進む距離
	void Initialize(const Vector3& start, const Vector3& target, float speed);
	void Update(Input* input) override;
	void Draw3D() override;

	const Vector3& GetPosition() const { return object3d_->GetTranslate(); }

	// 当たり判定：弾の位置を中心にした球
	ColliderShape GetColliderShape() const override { return ColliderShape::Sphere; }
	Sphere GetSphere() const override { return { GetPosition(), kRadius }; }

	// 敵に当たったら消える
	void OnCollision(GameObject* other) override;

private:
	static constexpr float kRadius = 0.4f;   // 当たり判定の半径（見た目の大きさと同じ）

	std::unique_ptr<Object3d> object3d_;

	Vector3 start_ = { 0.0f, 0.0f, 0.0f };    // 発射した位置
	Vector3 target_ = { 0.0f, 0.0f, 0.0f };   // 狙った位置
	float t_ = 0.0f;                          // 進んだ割合（0 〜 1）
	float tStep_ = 1.0f;                      // 1フレームで t を増やす量（速さ ÷ 距離）
};
