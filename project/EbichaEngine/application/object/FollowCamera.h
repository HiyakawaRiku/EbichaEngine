#pragma once
#include "EMath.h"
#include "IEditorInspectable.h"

class Camera;

// 追従カメラ：目標（プレイヤーなど）を、斜め上から見下ろしながら追いかける
//   ・pitch_（見下ろす角度）と yaw_（左右の向き）からカメラの向きを決める
//   ・目標から distance_ だけ離れた場所に置く
//   ・followRate_ の割合で、少し遅れて目標を追いかける（なめらかに見せるため）
class FollowCamera : public IEditorInspectable {
public:
	// camera：動かすカメラ（持ち主はシーン。ここでは借りているだけ）
	void Initialize(Camera* camera);

	// 追いかける目標の位置。目標が生きている間は、同じ場所を指し続けること
	void SetTarget(const Vector3* target) { target_ = target; }

	// カメラの位置と角度を更新する（このあとで Camera::Update() を呼ぶ）
	void Update();

	// カメラの左右の向き。プレイヤーの移動の向きを、カメラに合わせるために使う
	float GetYaw() const { return yaw_; }

	void OnInspector() override;

private:
	Camera* camera_ = nullptr;
	const Vector3* target_ = nullptr;

	float pitch_ = 0.7854f;       // 見下ろす角度（ラジアン）。45°
	float yaw_ = 0.0f;            // 左右の向き（ラジアン）。0 なら +Z の向きを見る
	float distance_ = 40.0f;      // 目標からの距離
	float followRate_ = 0.15f;    // 1フレームで、目標との差をどれだけ縮めるか（1.0 なら遅れなし）

	Vector3 focus_ = { 0.0f, 0.0f, 0.0f };   // 今、カメラが見ている点
	bool isFirstUpdate_ = true;              // 最初のフレームは、遅れずにすぐ目標に合わせる
};
