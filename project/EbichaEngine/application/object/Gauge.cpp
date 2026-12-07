#include "Gauge.h"
#include "WinApp.h"
#include <algorithm>

#ifdef USE_IMGUI
#include "imgui.h"
#endif

namespace {
	// 白い円のテクスチャ（背景は透明。色は Sprite の色で付ける）
	const char* kCircleTexture = "resources/circle.png";

	// 色
	const Vector4 kBackgroundColor = { 0.15f, 0.15f, 0.18f, 0.85f };   // 背景（暗い灰色）
	const Vector4 kFullColor = { 1.0f, 0.85f, 0.2f, 1.0f };            // 満タン（明るい黄色）
	const Vector4 kChargingColor = { 0.55f, 0.5f, 0.3f, 1.0f };        // たまっている途中（くすんだ黄色）
}

void Gauge::Initialize()
{
	hitCount_ = 0;

	// 円の下端の真ん中（左下に寄せる）。中身はここを基準に、下から上へのびる
	const Vector2 bottomCenter = {
		kMarginLeft + kCircleSize * 0.5f,
		WinApp::kClientHeight - kMarginBottom };

	background_ = Sprite::Create(kCircleTexture);
	background_->SetAnchorPoint({ 0.5f, 1.0f });   // 座標を円の下端の真ん中にする
	background_->SetPosition(bottomCenter);
	background_->SetSize({ kCircleSize, kCircleSize });
	background_->SetColor(kBackgroundColor);
	background_->SetBlendMode(BlendMode::kNormal);   // 円の外側の透明を透かす

	fill_ = Sprite::Create(kCircleTexture);
	fill_->SetAnchorPoint({ 0.5f, 1.0f });   // 下端を基準にするので、高さを変えると上にのびる
	fill_->SetPosition(bottomCenter);
	fill_->SetSize({ kCircleSize, 0.0f });   // 最初は空っぽ
	fill_->SetBlendMode(BlendMode::kNormal);

	// Create 直後は、テクスチャの範囲が画像全体になっている。その大きさを覚えておく
	texturePixels_ = fill_->GetTextureSize();
}

void Gauge::Update(Input* input)
{
	// たまり具合（0 〜 1）
	float fill = static_cast<float>(hitCount_) / kHitsToFull;

	// 円の画像の「下から fill の割合の部分」だけを切り取って、同じ高さで描く
	// （画像を縮めるのではなく切り取るので、水がたまるように、下から円の形に色が付く）
	fill_->SetTextureLeftTop({ 0.0f, texturePixels_.y * (1.0f - fill) });
	fill_->SetTextureSize({ texturePixels_.x, texturePixels_.y * fill });
	fill_->SetSize({ kCircleSize, kCircleSize * fill });
	fill_->SetColor(IsFull() ? kFullColor : kChargingColor);

	background_->Update();
	fill_->Update();
}

void Gauge::Draw2D()
{
	background_->Draw();
	fill_->Draw();
}

void Gauge::AddHit()
{
	// (std::min) とカッコで囲むのは、Windows の min マクロとぶつからないようにするため
	hitCount_ = (std::min)(hitCount_ + 1, kHitsToFull);
}

void Gauge::OnInspector()
{
#ifdef USE_IMGUI
	ImGui::SliderInt("Hits", &hitCount_, 0, kHitsToFull);
	ImGui::Text("Full at %d hits", kHitsToFull);
#endif
}
