#include "PredictionLine.h"
#include "Object3dCommon.h"
#include "ModelManager.h"
#include <algorithm>
#include <cmath>

namespace {
    // 予測線の点に使うモデル（弾と同じ黄色い球を、小さくして使う）
    const char* kDotModel = "bullet.obj";
}

void PredictionLine::Initialize() {
    ModelManager::GetInstance()->LoadModel(kDotModel);   // 読み込み済みなら何もしない

    for (int i = 0; i < kMaxDots; i++) {
        auto dot = std::make_unique<Object3d>();
        dot->Initialize(Object3dCommon::GetInstance());
        dot->SetModel(kDotModel);
        dot->SetScale({ kDotScale, kDotScale, kDotScale });
        dots_.push_back(std::move(dot));
    }
}

void PredictionLine::SetLine(const Vector3& start, const Vector3& end) {
    // ① 始点から終点までの距離
    float dx = end.x - start.x;
    float dy = end.y - start.y;
    float dz = end.z - start.z;
    float distance = std::sqrt(dx * dx + dy * dy + dz * dz);

    // ② 距離がほぼ 0 なら、並べる場所がないので隠す
    if (distance < 0.001f) {
        Hide();
        return;
    }

    // ③ 間隔 kSpacing で、何個置けるか（最大数を超えないように）
    visibleCount_ = (std::min)(static_cast<int>(distance / kSpacing), kMaxDots);

    // ④ 1個ずつ、線の上の位置に置く
    for (int i = 0; i < visibleCount_; i++) {
        float t = (kSpacing * (i + 1)) / distance;   // 始点から何割のところか
        dots_[i]->SetTranslate(Lerp(start, end, t));
        // 位置を入れたら、その場で行列も作る
        // （ここで作らないと、新しく表示される点が単位行列のまま描かれ、1フレームだけ画面の真ん中に出てしまう）
        dots_[i]->Update();
    }
}

void PredictionLine::Update(Input* input) {
    // 行列は SetLine で作っているので、ここでは何もしない
}

void PredictionLine::Draw3D() {
    for (int i = 0; i < visibleCount_; i++) {
        dots_[i]->Draw();
    }
}