#pragma once

#include <memory>
#include <random>
#include <vector>

#include "BaseScene.h"
#include "Camera.h"
#include "Level.h"
#include "Player.h"
#include "Ground.h"
#include "Skydome.h"
#include "Enemy.h"
#include "Bullet.h"
#include "Gauge.h"
#include "PredictionLine.h"
#include "Predictioncircle.h"

// ゲーム本編
//   天球・地面・プレイヤー・敵・弾・ゲージは、AddObject でシーンのリストに入れる
//   （Update・Draw・削除は、BaseScene の UpdateObjects / DrawObjects がまとめてやる）
//   下の player_ などは、シーンのリストから「借りているだけ」のポインタ（delete しない）
class GameScene : public BaseScene {
public:
    void Initialize() override;
    void Update(Input* input) override;
    void Draw() override;
    void Finalize() override;

private:
    // ランダムな位置と向きに、敵を kEnemyCount 体生成する
    void SpawnEnemies();

    // プレイヤーから一番近い敵を探す。敵がいなければ nullptr
    Enemy* FindNearestEnemy() const;

    // 敵に向けて撃つときの、弾の始点と終点を求める
    // （弾と予測線で同じ関数を使うので、道すじが必ずそろう）
    void GetShotLine(const Enemy* target, Vector3& start, Vector3& end) const;

    // プレイヤーの位置から、一番近い敵に向けて弾を1つ撃つ
    void FireBullet();

    // 一番近い敵に向けて予測線を引く（敵がいなければ隠す）
    void UpdatePredictionLine();

private:
    // メインのカメラ（地面の真ん中あたりを、斜め上から見下ろす位置に固定）
    std::unique_ptr<Camera> camera_;

    // JSON から読み込んだレベル（エディタの Save Level / Reload Level の対象）
    std::unique_ptr<Level> level_;

    // プレイヤー（最初の位置は、レベルの PlayerSpawn から取る）。借りているだけ
    Player* player_ = nullptr;

    // ステージの範囲（地面の上の X と Z）。プレイヤーはこの外に出ない
    // 今の固定カメラに必ず映る範囲から決めている
    //   画面の下の端は z ≒ -22（そこでの幅 x ≒ ±25）、上の端は z ≒ 37（幅 x ≒ ±43）。
    //   手前がせまい台形なので、手前の幅に合わせた長方形にし、プレイヤーの体の大きさの分を引いた
    static constexpr float kStageMinX = -22.0f;
    static constexpr float kStageMaxX = 22.0f;
    static constexpr float kStageMinZ = -19.0f;
    static constexpr float kStageMaxZ = 28.0f;   // 奥では頭が画面の上にはみ出しやすいので、少し余裕を取る

    // 敵
    static constexpr int kEnemyCount = 10;           // 出す数
    static constexpr float kSpawnRange = 40.0f;      // 出す範囲（原点から X・Z ともに ±この値）
    static constexpr float kMinDistanceFromPlayer = 6.0f;   // プレイヤーにこれより近い場所には出さない
    static constexpr float kMinDistanceBetween = 3.0f;      // 敵どうしがこれより近くならないようにする
    // 一番近い敵を探すために借りている一覧
    // ※ 敵が Destroy されたら、シーンに消される前に、ここからも外すこと（宙ぶらりんになるため）
    std::vector<Enemy*> enemies_;
    std::mt19937 random_{ std::random_device{}() };  // 乱数（起動するたびに違う並びになる）

    // 弾（作ったらシーンに任せるので、ここでは持たない）
    static constexpr float kBulletSpeed = 1.0f;          // 1フレームで弾が進む距離（1秒で 60 進む）
    static constexpr float kPlayerMuzzleHeight = 1.4f;   // 弾を出す高さ（プレイヤーの足元から。胸のあたり）
    static constexpr float kEnemyCenterHeight = 1.1f;    // 狙う高さ（敵の足元から。体の真ん中あたり）

    // 画面左下の円のゲージ（弾が敵に当たるたびにたまる）。借りているだけ
    Gauge* gauge_ = nullptr;

    // 一番近い敵への予測線（弾が飛ぶ道すじ）。借りているだけ
    PredictionLine* predictionLine_ = nullptr;

    static constexpr Vector3 kCameraOffset = { 0.0f,50.0f,-60.0f };
};
