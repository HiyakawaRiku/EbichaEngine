#include "Gauge.h"
#include "WinApp.h"
#include <algorithm>

#ifdef USE_IMGUI
#include "imgui.h"
#endif

namespace {
	// 真っ白なテクスチャ（色は Sprite の色で付ける）
	const char* kWhiteTexture = "resources/white.png";

	// エンジンは 60FPS 固定なので、1フレームの時間
	const float kDeltaTime = 1.0f / 60.0f;

	// 色
	const Vector4 kBackgroundColor = { 0.15f, 0.15f, 0.18f, 0.85f };   // 背景（暗い灰色）
	const Vector4 kFullColor = { 1.0f, 0.85f, 0.2f, 1.0f };            // 満タンのマス（明るい黄色）
	const Vector4 kChargingColor = { 0.55f, 0.5f, 0.3f, 1.0f };        // たまっている途中のマス（くすんだ黄色）
}

void Gauge::Initialize()
{
	value_ = 0.0f;

	// ゲージ全体の幅と、左上の位置（右下に寄せる）
	const float totalWidth = kSegmentWidth * kSegmentCount + kSegmentGap * (kSegmentCount - 1);
	const float left = WinApp::kClientWidth - kMarginRight - totalWidth;
	const float top = WinApp::kClientHeight - kMarginBottom - kSegmentHeight;

	for (int i = 0; i < kSegmentCount; i++) {
		// i 番目のマスの左端
		Vector2 position = { left + (kSegmentWidth + kSegmentGap) * i, top };

		backgrounds_[i] = Sprite::Create(kWhiteTexture);
		backgrounds_[i]->SetPosition(position);
		backgrounds_[i]->SetSize({ kSegmentWidth, kSegmentHeight });
		backgrounds_[i]->SetColor(kBackgroundColor);
		backgrounds_[i]->SetBlendMode(BlendMode::kNormal);   // 背景を少し透かす

		fills_[i] = Sprite::Create(kWhiteTexture);
		fills_[i]->SetPosition(position);
		fills_[i]->SetSize({ 0.0f, kSegmentHeight });
	}
}

void Gauge::Update(Input* input)
{
	// ① ためる：kFullChargeSeconds 秒で 0 → kSegmentCount になる速さ
	value_ += (kSegmentCount / kFullChargeSeconds) * kDeltaTime;
	// (std::min) とカッコで囲むのは、Windows の min マクロとぶつからないようにするため
	value_ = (std::min)(value_, static_cast<float>(kSegmentCount));

	// ② マスごとの中身の幅と色を決める
	for (int i = 0; i < kSegmentCount; i++) {
		// このマスのたまり具合（0 〜 1）。例：value_ = 1.4 なら、0番目は 1、1番目は 0.4、2番目は 0
		float fill = std::clamp(value_ - i, 0.0f, 1.0f);

		fills_[i]->SetSize({ kSegmentWidth * fill, kSegmentHeight });
		fills_[i]->SetColor(fill >= 1.0f ? kFullColor : kChargingColor);

		backgrounds_[i]->Update();
		fills_[i]->Update();
	}
}

void Gauge::Draw2D()
{
	for (int i = 0; i < kSegmentCount; i++) {
		backgrounds_[i]->Draw();
		fills_[i]->Draw();
	}
}

bool Gauge::TryConsume()
{
	if (value_ < 1.0f) {
		return false;   // 1マス分たまっていない
	}
	value_ -= 1.0f;
	return true;
}

void Gauge::OnInspector()
{
#ifdef USE_IMGUI
	ImGui::SliderFloat("Value", &value_, 0.0f, static_cast<float>(kSegmentCount));
	ImGui::Text("Full in %.1f sec, %d segments", kFullChargeSeconds, kSegmentCount);
#endif
}
