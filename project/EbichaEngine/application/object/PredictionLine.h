#pragma once
#include <memory>
#include <vector>
#include "EMath.h"
#include "Object3d.h"
#include "GameObject.h"

// 予測線：始点から終点まで、小さい球を一定の間隔で並べて、線のように見せる
class PredictionLine : public GameObject {
public:
    void Initialize();
    void Update(Input* input) override;
    void Draw3D() override;

    // 線の始点と終点をセットする（毎フレーム、シーンが呼ぶ）
    void SetLine(const Vector3& start, const Vector3& end);

    // 線を隠す（狙う敵がいないとき）
    void Hide() { visibleCount_ = 0; }

private:
    static constexpr int kMaxDots = 40;        // 球の最大数（最初にこの数だけ作る）
    static constexpr float kSpacing = 1.5f;    // 球と球の間隔
    static constexpr float kDotScale = 0.3f;   // 球の大きさ（倍率）

    std::vector<std::unique_ptr<Object3d>> dots_;   // 球の入れ物
    int visibleCount_ = 0;                          // 今、表示している数
};