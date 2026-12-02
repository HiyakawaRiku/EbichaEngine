#pragma once
#include <memory>
#include "Sprite.h"
#include "GameObject.h"

// 画面右下のゲージ（3つに分かれていて、1マスが弾1発分）
//   ・0 から始まり、kFullChargeSeconds 秒で最大（kSegmentCount マス）までたまる
//   ・TryConsume() で 1 マス分を消費する（たまっていなければ消費できない）
class Gauge : public GameObject {
public:
	void Initialize();

	// ゲージをためて、Sprite の大きさと色を更新する（毎フレーム呼ぶ）
	void Update(Input* input) override;

	// 描画（SpriteCommon の設定は、シーンがしてくれる）
	void Draw2D() override;

	// 1マス分を消費する。たまっていれば消費して true、足りなければ何もせず false
	bool TryConsume();

	void OnInspector() override;

private:
	static constexpr int kSegmentCount = 3;               // マスの数（＝最大値）
	static constexpr float kFullChargeSeconds = 3.0f;     // 0 から最大までたまる時間（秒）

	// 見た目（画面のピクセル座標。画面は 1280 × 720）
	static constexpr float kSegmentWidth = 100.0f;   // 1マスの幅
	static constexpr float kSegmentHeight = 20.0f;   // 1マスの高さ
	static constexpr float kSegmentGap = 6.0f;       // マスとマスのすき間
	static constexpr float kMarginRight = 30.0f;     // 画面の右端からの距離
	static constexpr float kMarginBottom = 30.0f;    // 画面の下端からの距離

	float value_ = 0.0f;   // 今の量（0 〜 kSegmentCount）

	// マスごとに、暗い背景と、たまった分を表す中身の2枚
	std::unique_ptr<Sprite> backgrounds_[kSegmentCount];
	std::unique_ptr<Sprite> fills_[kSegmentCount];
};
