#include "FollowCamera.h"
#include "Camera.h"
#include <cmath>

#ifdef USE_IMGUI
#include "imgui.h"
#endif

void FollowCamera::Initialize(Camera* camera)
{
	camera_ = camera;
	isFirstUpdate_ = true;
}

void FollowCamera::Update()
{
	if (!camera_ || !target_) {
		return;
	}

	// ① 見る点を、目標に少しずつ近づける（最初のフレームだけは一気に合わせる）
	if (isFirstUpdate_) {
		focus_ = *target_;
		isFirstUpdate_ = false;
	} else {
		focus_.x += (target_->x - focus_.x) * followRate_;
		focus_.y += (target_->y - focus_.y) * followRate_;
		focus_.z += (target_->z - focus_.z) * followRate_;
	}

	// ② カメラが見ている向き（前方向）を、ピッチとヨーから求める
	//    このエンジンの回転は「X → Y の順」で、X をプラスにすると下を向く。
	//    （0,0,1）を X 回転 → Y 回転させると、次の式になる
	Vector3 forward = {
		std::cos(pitch_) * std::sin(yaw_),
		-std::sin(pitch_),
		std::cos(pitch_) * std::cos(yaw_)
	};

	// ③ 見る点から、前方向の反対側に distance_ だけ下がった場所にカメラを置く
	Vector3 position = {
		focus_.x - forward.x * distance_,
		focus_.y - forward.y * distance_,
		focus_.z - forward.z * distance_
	};

	camera_->SetTranslate(position);
	camera_->SetRotate({ pitch_, yaw_, 0.0f });
}

void FollowCamera::OnInspector()
{
#ifdef USE_IMGUI
	ImGui::SliderAngle("Pitch", &pitch_, 5.0f, 89.0f);      // 見下ろす角度（度で表示）
	ImGui::SliderAngle("Yaw", &yaw_, -180.0f, 180.0f);      // 左右の向き（度で表示）
	ImGui::DragFloat("Distance", &distance_, 0.5f, 5.0f, 90.0f);
	ImGui::SliderFloat("Follow Rate", &followRate_, 0.01f, 1.0f);
	ImGui::TextDisabled("Follow Rate = 1.0 : no delay");
#endif
}
