#include "Player.h"
#include "Object3dCommon.h"
#include "ModelManager.h"
#include "Input.h"
#include <algorithm>
#include <cmath>

#ifdef USE_IMGUI
#include "imgui.h"
#endif

namespace {
	// プレイヤーの見た目に使うモデル（二頭身。高さ 2、足元が y = 0、正面が +Z）
	const char* kPlayerModel = "player.obj";

	// 床に出す矢印のモデル（y = 0 の平らな矢印。+Z を指す。長さ 2）
	const char* kArrowModel = "arrow.obj";

	// 矢印を地面から少しだけ浮かせる高さ（地面とぴったり重なると、ちらついて見えるため）
	const float kArrowHeight = 0.05f;
}

void Player::Initialize(const Vector3& position)
{
	SetTag(ObjectTag::Player);

	ModelManager::GetInstance()->LoadModel(kPlayerModel);

	object3d_ = std::make_unique<Object3d>();
	object3d_->Initialize(Object3dCommon::GetInstance());
	object3d_->SetModel(kPlayerModel);
	object3d_->SetTranslate(position);           // 足元が y = 0 なので、地面の上に立つ
	object3d_->SetScale({ 2.0f, 2.0f, 2.0f });   // 高さ 2 のモデルを、高さ 4 で表示する

	// 移動方向を示す、床の矢印
	ModelManager* modelManager = ModelManager::GetInstance();
	modelManager->LoadModel(kArrowModel);
	if (Model* model = modelManager->FindModel(kArrowModel)) {
		model->SetEnableLighting(false);   // 目立つように、ライトの影響を受けないようにする
	}
	arrow_ = std::make_unique<Object3d>();
	arrow_->Initialize(Object3dCommon::GetInstance());
	arrow_->SetModel(kArrowModel);
}

void Player::Update(Input* input)
{
	// 入力の向き（x：右がプラス、z：奥がプラス）。ダッシュする方向を決めるために使う
	float moveX = 0.0f;
	float moveZ = 0.0f;

	// ① キーボード
	if (input->PushKey(DIK_D) || input->PushKey(DIK_RIGHT)) { moveX += 1.0f; }
	if (input->PushKey(DIK_A) || input->PushKey(DIK_LEFT))  { moveX -= 1.0f; }
	if (input->PushKey(DIK_W) || input->PushKey(DIK_UP))    { moveZ += 1.0f; }
	if (input->PushKey(DIK_S) || input->PushKey(DIK_DOWN))  { moveZ -= 1.0f; }

	// ② Xbox コントローラーの十字キー
	if (input->PushPadButton(XINPUT_GAMEPAD_DPAD_RIGHT)) { moveX += 1.0f; }
	if (input->PushPadButton(XINPUT_GAMEPAD_DPAD_LEFT))  { moveX -= 1.0f; }
	if (input->PushPadButton(XINPUT_GAMEPAD_DPAD_UP))    { moveZ += 1.0f; }
	if (input->PushPadButton(XINPUT_GAMEPAD_DPAD_DOWN))  { moveZ -= 1.0f; }

	// ③ Xbox コントローラーの左スティック
	moveX += input->GetLeftStickX();
	moveZ += input->GetLeftStickY();

	// ④ 何か入力があるときだけ、向きを求める（入力がないと atan2 の向きが決まらないため）
	if (moveX != 0.0f || moveZ != 0.0f) {
		// 入力の向きを、角度 θ（ラジアン）にする。atan2(縦, 横) で、+X から反時計回りの角度が求まる
		float angle = std::atan2(moveZ, moveX);

		// 角度から、長さ 1 の向き (cos θ, sin θ) を作る
		// cos²θ + sin²θ = 1 なので、斜めでも上下左右でも、どの方向でも長さが 1 になる
		// （ダッシュで使うので、最後に入力された方向として覚えておく）
		lastDirectionX_ = std::cos(angle);
		lastDirectionZ_ = std::sin(angle);
	}

	// ⑤ ダッシュ中だけ動く：ダッシュの方向に、1フレームで「ダッシュの距離 ÷ フレーム数」ずつ進む
	//    （kDashFrames フレームで、ちょうど dashDistance_ 進む）
	Vector3 position = object3d_->GetTranslate();
	if (dashTimer_ > 0) {
		float step = dashDistance_ / kDashFrames;
		position.x += dashDirectionX_ * step;
		position.z += dashDirectionZ_ * step;
		dashTimer_--;
	}

	// ⑥ ステージの範囲の外に出ないように、位置を範囲の中におさめる（端に着いたら、そこで止まる）
	position.x = std::clamp(position.x, stageMinX_, stageMaxX_);
	position.z = std::clamp(position.z, stageMinZ_, stageMaxZ_);
	object3d_->SetTranslate(position);

	object3d_->Update();

	// ⑦ 床の矢印：プレイヤーの足元から、移動方向（ダッシュする方向）に arrowDistance_ 先の床に置く
	Vector3 arrowPosition = position;
	arrowPosition.x += lastDirectionX_ * arrowDistance_;
	arrowPosition.z += lastDirectionZ_ * arrowDistance_;
	arrowPosition.y = kArrowHeight;
	arrow_->SetTranslate(arrowPosition);

	// 矢印のモデルは +Z を指している。Y 軸のまわりに θ 回すと (sinθ, 0, cosθ) を指すので、
	// 向き (x, z) を指すようにするには θ = atan2(x, z) だけ回す
	arrow_->SetRotate({ 0.0f, std::atan2(lastDirectionX_, lastDirectionZ_), 0.0f });

	arrow_->Update();
}

void Player::StartDash()
{
	// ダッシュ中は、新しいダッシュを始めない
	if (dashTimer_ > 0) {
		return;
	}
	// 今入力している方向（入力がないときは、最後に入力された方向）にダッシュする
	dashDirectionX_ = lastDirectionX_;
	dashDirectionZ_ = lastDirectionZ_;
	dashTimer_ = kDashFrames;
}

void Player::SetStageBounds(float minX, float maxX, float minZ, float maxZ)
{
	stageMinX_ = minX;
	stageMaxX_ = maxX;
	stageMinZ_ = minZ;
	stageMaxZ_ = maxZ;
}

void Player::Draw3D()
{
	arrow_->Draw();   // 床の矢印を先に描く
	object3d_->Draw();
}

void Player::OnInspector()
{
#ifdef USE_IMGUI
	ImGui::DragFloat("Dash Distance", &dashDistance_, 0.1f, 0.0f, 50.0f);   // 2.5 ≒ 50 ピクセル
	ImGui::DragFloat("Arrow Distance", &arrowDistance_, 0.1f, 0.0f, 10.0f);
	ImGui::Separator();
	object3d_->OnInspector();
#endif
}

AABB Player::GetAABB() const
{
	// 足元（GetPosition）を中心に、横 ±kHitHalfWidth・奥行き ±kHitHalfDepth・高さ 0〜kHitHeight の箱
	const Vector3& p = GetPosition();
	return {
		{ p.x - kHitHalfWidth, p.y,              p.z - kHitHalfDepth },
		{ p.x + kHitHalfWidth, p.y + kHitHeight, p.z + kHitHalfDepth },
	};
}

void Player::OnCollision(GameObject* other)
{
	// 敵にぶつかったら印を付ける（ゲームオーバーにするかどうかは、シーンが決める）
	if (other->GetTag() == ObjectTag::Enemy) {
		isHit_ = true;
	}
}
