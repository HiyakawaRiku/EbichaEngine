#include "Predictioncircle.h"
#include "WinApp.h"

#ifdef USE_IMGUI
#include "imgui.h"
#endif

namespace {
	// 白い円と白いリングの画像（背景は透明。色は Sprite の色で付ける）
	const char* kCircleTexture = "resources/circle.png";
	const char* kRingTexture = "resources/ring.png";

	// エンジンは 60FPS 固定なので、1フレームの時間
	const float kDeltaTime = 1.0f / 60.0f;
}

void Predictioncircle::Initialize()
{
	ringTime_ = 0.0f;

	// 円とリングの中心（横は画面の真ん中、縦は下端から少し上げて、さらに半径の分も上げる）
	const Vector2 center = {
		WinApp::kClientWidth * 0.5f,
		WinApp::kClientHeight - kCircleMarginBottom - kCircleSize * 0.5f };

	circle_ = Sprite::Create(kCircleTexture);
	circle_->SetAnchorPoint({ 0.5f, 0.5f });   // 座標を円の中心にする
	circle_->SetPosition(center);
	circle_->SetSize({ kCircleSize, kCircleSize });
	circle_->SetColor({ 1.0f, 1.0f, 1.0f, 1.0f });
	circle_->SetBlendMode(BlendMode::kNormal);   // 円の外側の透明を透かす（初期値の kNone だと四角く見える）

	// リングは円と同じ中心に置く。大きさと不透明度は Update で毎フレーム決める
	ring_ = Sprite::Create(kRingTexture);
	ring_->SetAnchorPoint({ 0.5f, 0.5f });   // 座標をリングの中心にする（縮むときも中心に向かって縮む）
	ring_->SetPosition(center);
	ring_->SetSize({ kRingStartSize, kRingStartSize });
	ring_->SetColor({ 1.0f, 1.0f, 1.0f, 0.0f });   // 最初は透明
	ring_->SetBlendMode(BlendMode::kNormal);       // リングの内側と外側の透明を透かす
}

void Predictioncircle::Update(Input* input)
{
	// ① 時間を進める。縮みきったら、最初（大きく透明な状態）に戻ってくり返す
	ringTime_ += kDeltaTime;
	if (ringTime_ >= kRingShrinkSeconds) {
		ringTime_ -= kRingShrinkSeconds;
	}

	// ② t が 0 → 1 に進むあいだに、大きさは kRingStartSize → 円の大きさ、不透明度は 0 → 1 にする
	float t = ringTime_ / kRingShrinkSeconds;
	float ringSize = kRingStartSize + (kCircleSize - kRingStartSize) * t;
	ring_->SetSize({ ringSize, ringSize });
	ring_->SetColor({ 1.0f, 1.0f, 1.0f, t });

	circle_->Update();
	ring_->Update();
}

void Predictioncircle::Draw2D()
{
	circle_->Draw();
	ring_->Draw();   // 円の上に重ねて描く
}

void Predictioncircle::OnInspector()
{
#ifdef USE_IMGUI
	ImGui::SliderFloat("Ring Time", &ringTime_, 0.0f, kRingShrinkSeconds);
	ImGui::Text("Shrink %.0f -> %.0f in %.1f sec", kRingStartSize, kCircleSize, kRingShrinkSeconds);
#endif
}
