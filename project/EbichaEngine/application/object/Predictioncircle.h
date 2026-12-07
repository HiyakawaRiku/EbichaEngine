#pragma once
#include <memory>
#include "Sprite.h"
#include "GameObject.h"

// 画面中央下の円と、そのまわりのリング
//   ・円は、画面の下の真ん中に置いたまま動かない
//   ・リングは、大きく透明な状態から、円の中心に向かって縮みながら、だんだん不透明になる
//   ・円の大きさまで縮みきったら、また大きく透明な状態に戻って、くり返す
class Predictioncircle : public GameObject {
public:
	void Initialize();

	// リングの大きさと不透明度を決めて、Sprite を更新する（毎フレーム呼ぶ）
	void Update(Input* input) override;

	// 描画（SpriteCommon の設定は、シーンがしてくれる）
	void Draw2D() override;

	void OnInspector() override;

private:
	// 見た目（画面のピクセル座標。画面は 1280 × 720）
	static constexpr float kCircleSize = 80.0f;           // 円の直径
	static constexpr float kCircleMarginBottom = 30.0f;   // 画面の下端から円の下端までの距離
	static constexpr float kRingStartSize = 240.0f;       // リングが縮み始めるときの直径
	static constexpr float kRingShrinkSeconds = 1.0f;     // 円の大きさまで縮むのにかかる時間（秒）

	float ringTime_ = 0.0f;   // リングが縮み始めてからの時間（秒）

	std::unique_ptr<Sprite> circle_;
	std::unique_ptr<Sprite> ring_;
};
