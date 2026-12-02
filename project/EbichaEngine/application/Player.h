#pragma once
#include <memory>
#include "EMath.h"
#include "Object3d.h"
#include "GameObject.h"

class Input;

// プレイヤー
//   ふだんは動かず、StartDash() を呼んだときだけ、
//   入力している方向に dashDistance_ だけ、kDashFrames フレームかけてダッシュする
//   ダッシュの方向は、次の入力で決める（三角関数で長さ 1 にそろえる）
//     キーボード        ：W / S / A / D、または矢印キー
//     Xbox コントローラー：十字キー、または左スティック
//   足元の先の床に、移動方向（ダッシュする方向）を示す矢印を出す
//   見た目は中の Object3d が持つ（位置も Object3d の Translate を使う）
class Player : public GameObject {
public:
	// position：置く位置（足元。エンジンの座標）
	void Initialize(const Vector3& position);

	// 入力の向きを覚え、ダッシュ中なら進めて、行列を更新する
	void Update(Input* input) override;
	void Draw3D() override;

	// エディタ用：ダッシュの距離と、位置・回転・大きさを表示・編集する
	void OnInspector() override;

	const Vector3& GetPosition() const { return object3d_->GetTranslate(); }

	// 入力している方向にダッシュを始める（ダッシュ中に呼んでも何もしない）
	// 入力がないときは、最後に入力された方向にダッシュする
	void StartDash();

	// ステージの範囲（地面の上の X と Z）。プレイヤーの足元は、この範囲の外に出ない
	void SetStageBounds(float minX, float maxX, float minZ, float maxZ);

	// 当たり判定：足元から頭までを囲む箱（AABB）
	ColliderShape GetColliderShape() const override { return ColliderShape::AABB; }
	AABB GetAABB() const override;

	// 敵にぶつかったら、印（isHit_）を付ける。何をするかはシーンが決める
	void OnCollision(GameObject* other) override;
	bool IsHit() const { return isHit_; }

private:
	// 当たり判定の箱の大きさ（足元が中心。高さは 0 〜 kHitHeight）
	static constexpr float kHitHalfWidth = 0.85f;   // 横（X）の半分
	static constexpr float kHitHalfDepth = 0.4f;    // 奥行き（Z）の半分
	static constexpr float kHitHeight = 4.0f;       // 高さ
	bool isHit_ = false;   // 敵にぶつかったか

	std::unique_ptr<Object3d> object3d_;

	// 移動方向を示す、床の矢印
	std::unique_ptr<Object3d> arrow_;
	float arrowDistance_ = 2.5f;   // 足元から、矢印の中心までの距離

	// ステージの範囲（最初は、ほぼ制限なし）
	float stageMinX_ = -1000.0f;
	float stageMaxX_ = 1000.0f;
	float stageMinZ_ = -1000.0f;
	float stageMaxZ_ = 1000.0f;

	// 最後に入力された方向（長さ 1）。最初は正面（+Z）
	float lastDirectionX_ = 0.0f;
	float lastDirectionZ_ = 1.0f;

	// ダッシュ
	// ダッシュする距離。今の固定カメラでは、画面の中央あたりで 1 ≒ 20 ピクセルなので、2.5 ≒ 50 ピクセル
	float dashDistance_ = 2.5f;
	static constexpr int kDashFrames = 8;   // ダッシュにかけるフレーム数
	int dashTimer_ = 0;                     // ダッシュの残りフレーム（0 ならダッシュしていない）
	float dashDirectionX_ = 0.0f;           // ダッシュする方向（長さ 1）
	float dashDirectionZ_ = 0.0f;
};
