#pragma once
#include <memory>
#include "Sprite.h"
#include "GameObject.h"

// 画面左下の、円のゲージ
//   ・0 から始まり、AddHit() を呼ぶたび（弾が敵に当たるたび）に 1 ずつたまる
//   ・kHitsToFull 回当てると満タン。それ以上はたまらない
//   ・たまった分は、円の下から上に向かって色が付いていく
class Gauge : public GameObject {
public:
	void Initialize();

	// たまった量に合わせて、中身の Sprite の大きさと色を更新する（毎フレーム呼ぶ）
	void Update(Input* input) override;

	// 描画（SpriteCommon の設定は、シーンがしてくれる）
	void Draw2D() override;

	// 敵に当たったときに呼ぶ。ゲージが 1 回分たまる
	void AddHit();

	// 満タンかどうか
	bool IsFull() const { return hitCount_ >= kHitsToFull; }

	void OnInspector() override;

private:
	static constexpr int kHitsToFull = 5;   // 満タンになるまでに当てる回数

	// 見た目（画面のピクセル座標。画面は 1280 × 720）
	static constexpr float kCircleSize = 100.0f;    // 円の直径
	static constexpr float kMarginLeft = 30.0f;     // 画面の左端からの距離
	static constexpr float kMarginBottom = 30.0f;   // 画面の下端からの距離

	int hitCount_ = 0;   // 今までに当てた回数（0 〜 kHitsToFull）

	// 暗い背景の円と、たまった分を表す中身の円の2枚
	std::unique_ptr<Sprite> background_;
	std::unique_ptr<Sprite> fill_;

	// 円の画像の大きさ（ピクセル）。中身を下から切り取るときに使う
	Vector2 texturePixels_ = { 0.0f, 0.0f };
};
