#include "GameScene.h"
#include "Object3dCommon.h"
#include "Input.h"
#include "SceneManager.h"
#include "Editor.h"
#include <algorithm>
#include <numbers>
#include <string>

void GameScene::Initialize() {
    Object3dCommon* object3dCommon = Object3dCommon::GetInstance();

    // メインのカメラ：地面の真ん中あたりを、斜め上から見下ろす位置に固定する
    camera_ = std::make_unique<Camera>();
    // ※ ここではまだプレイヤーがいない（player_ は nullptr）ので、仮に原点から見た位置に置く
    //   プレイヤーを作ったあとで、プレイヤーの位置に合わせて置き直す
    camera_->SetTranslate(kCameraOffset);   // 上に 50、手前に 60
    camera_->SetRotate({ 0.7f, 0.0f, 0.0f });          // 下向きに 0.7 ラジアン（約 40°）
    camera_->SetFarClip(200.0f);                       // 遠くの地面まで映るように、描画する距離を広げる
    camera_->Update();

    // ※ シングルトンに渡したポインタは Finalize で必ず nullptr に戻すこと
    object3dCommon->SetDefaultCamera(camera_.get());

    // 天球と地面（Object3d がカメラを覚えるので、カメラをセットしたあとで作る）
    // AddObject は「作る・Initialize・エディタ登録」を1行でやる。描く順番は追加した順なので、天球を最初にする
    AddObject<Skydome>("Skydome", 180.0f);   // カメラの Far（200）より小さい半径にする
    AddObject<Ground>("Ground");

    // レベル（JSON）を読み込む。Object3d がカメラを使うので、カメラをセットしたあとで読み込む
    // 読み込んだオブジェクトは、Level が自動でエディタの Hierarchy に登録する
    level_ = std::make_unique<Level>();
    level_->Load("Resources/levels/test.json");
    Editor::GetInstance()->SetLevel(level_.get());

    // プレイヤーを、レベルの PlayerSpawn（空のオブジェクト）の位置に置く。なければ原点
    Vector3 spawnPosition = { 0.0f, 0.0f, 0.0f };
    if (LevelObject* spawn = level_->FindObject("PlayerSpawn")) {
        spawnPosition = spawn->GetTranslate();
    }
    player_ = AddObject<Player>("Player", spawnPosition);
    player_->SetStageBounds(kStageMinX, kStageMaxX, kStageMinZ, kStageMaxZ);   // 画面の外に出ないようにする

    // プレイヤーができたので、カメラをプレイヤーの位置に合わせて置き直す
    // （最初のフレームでカメラがプレイヤーへ向かってすべって来ないように、最初から正しい位置にしておく）
    camera_->SetTranslate(player_->GetPosition() + kCameraOffset);
    camera_->Update();

    // 敵をランダムな位置に出す（プレイヤーの位置を使うので、プレイヤーを作ったあとで呼ぶ）
    SpawnEnemies();

    // 一番近い敵への予測線（中で Object3d を作るので、カメラをセットしたあとで作る）
    predictionLine_ = AddObject<PredictionLine>("PredictionLine");

    // 画面左下の円のゲージ（弾が敵に当たるたびにたまる）
    gauge_ = AddObject<Gauge>("Gauge");

    // 画面中央下の円と、縮んでいくリング（Update・Draw・削除はシーンがまとめてやる）
    AddObject<Predictioncircle>("Predictioncircle");
}

void GameScene::SpawnEnemies() {
    std::uniform_real_distribution<float> rangeDist(-kSpawnRange, kSpawnRange);
    std::uniform_real_distribution<float> angleDist(-std::numbers::pi_v<float>, std::numbers::pi_v<float>);

    const Vector3& playerPosition = player_->GetPosition();

    for (int i = 0; i < kEnemyCount; i++) {
        // 条件（プレイヤーから離れている・敵どうしが近すぎない）に合う位置を探す
        // 何回やっても見つからないときは、最後に引いた位置をそのまま使う
        Vector3 position = { 0.0f, 0.0f, 0.0f };
        for (int attempt = 0; attempt < 30; attempt++) {
            position = { rangeDist(random_), 0.0f, rangeDist(random_) };

            float dxp = position.x - playerPosition.x;
            float dzp = position.z - playerPosition.z;
            bool ok = (dxp * dxp + dzp * dzp) >= kMinDistanceFromPlayer * kMinDistanceFromPlayer;

            for (const Enemy* other : enemies_) {
                float dx = position.x - other->GetPosition().x;
                float dz = position.z - other->GetPosition().z;
                if (dx * dx + dz * dz < kMinDistanceBetween * kMinDistanceBetween) {
                    ok = false;
                    break;
                }
            }
            if (ok) {
                break;
            }
        }

        // 作るのはシーン。ここでは、一番近い敵を探すためにポインタを借りておく
        Enemy* enemy = AddObject<Enemy>("Enemy " + std::to_string(i + 1), position, angleDist(random_));
        enemies_.push_back(enemy);
    }
}

Enemy* GameScene::FindNearestEnemy() const {
    const Vector3& playerPosition = player_->GetPosition();

    Enemy* nearest = nullptr;
    float nearestDistanceSq = 0.0f;   // 距離の2乗（比べるだけなので、平方根を取らなくてよい）

    for (Enemy* enemy : enemies_) {
        // このフレームで弾に当たって Destroy された敵は、狙わない
        if (enemy->IsDead()) {
            continue;
        }

        float dx = enemy->GetPosition().x - playerPosition.x;
        float dz = enemy->GetPosition().z - playerPosition.z;
        float distanceSq = dx * dx + dz * dz;

        if (nearest == nullptr || distanceSq < nearestDistanceSq) {
            nearest = enemy;
            nearestDistanceSq = distanceSq;
        }
    }
    return nearest;
}

void GameScene::GetShotLine(const Enemy* target, Vector3& start, Vector3& end) const {
    // プレイヤーの胸のあたりから、敵の体の真ん中あたりへ
    start = player_->GetPosition();
    start.y += kPlayerMuzzleHeight;
    end = target->GetPosition();
    end.y += kEnemyCenterHeight;
}

void GameScene::FireBullet() {
    Enemy* target = FindNearestEnemy();
    if (target == nullptr) {
        return;   // 敵がいなければ撃たない
    }

    // 予測線と同じ始点・終点を使う
    Vector3 start, end;
    GetShotLine(target, start, end);

    // 弾は数が多いので、名前を空にしてエディタには登録しない
    // 着いたら弾が自分で Destroy() するので、シーンが勝手に消してくれる
    AddObject<Bullet>("", start, end, kBulletSpeed);
}

void GameScene::UpdatePredictionLine() {
    // FindNearestEnemy は Destroy された敵を飛ばすので、倒した敵に線は残らない
    if (Enemy* target = FindNearestEnemy()) {
        Vector3 start, end;
        GetShotLine(target, start, end);
        predictionLine_->SetLine(start, end);
    } else {
        predictionLine_->Hide();   // 敵がいなければ隠す（隠さないと、前のフレームの線が残る）
    }
}

void GameScene::Update(Input* input) {
    // Escキーでタイトルへ戻る
    if (input->TriggerKey(DIK_ESCAPE)) {
        SceneManager::GetInstance()->ChangeScene("TITLE");
    }
    // 【仮】ゲームの中身ができるまで、キーで遷移を確認する
    else if (input->TriggerKey(DIK_C)) {
        SceneManager::GetInstance()->ChangeScene("CLEAR");
    }
    else if (input->TriggerKey(DIK_O)) {
        SceneManager::GetInstance()->ChangeScene("GAMEOVER");
    }

    // カメラ更新（固定なので、行列を作るだけ）
	Vector3 target = player_->GetPosition() + kCameraOffset;   // プレイヤーの少し上を向く
	Vector3 now = camera_->GetTranslate();
    camera_->SetTranslate(Lerp(now, target, 0.01f));
    camera_->Update();

    // Destroy された敵は、このあとの UpdateObjects で消されるので、借りている一覧から先に外す
    std::erase_if(enemies_, [](const Enemy* enemy) { return enemy->IsDead(); });

    // 天球・地面・プレイヤー・敵・弾・ゲージを、まとめて更新する
    // （Destroy されたものは、ここで消える）
    UpdateObjects(input);

    // 動いたあとの位置で、当たり判定をする
    // （当たったものには Destroy の印が付くだけ。本体が消えるのは、次のフレームの UpdateObjects）
    CheckCollisions();

    // 弾が当たった敵の数だけ、ゲージをためる
    // （当たった敵は、このフレームで Destroy の印が付き、次のフレームの最初に enemies_ から外れるので、1体につき1回だけ数えられる）
    for (const Enemy* enemy : enemies_) {
        if (enemy->IsDead()) {
            gauge_->AddHit();
        }
    }

    // プレイヤーが敵にぶつかったら、ゲームオーバー
    if (player_->IsHit()) {
        SceneManager::GetInstance()->ChangeScene("GAMEOVER");
    }

    // 予測線：プレイヤーが動いたあと・当たり判定のあと・弾を撃つ前に引く
    // （動いたあとの位置を使い、倒した敵を狙わず、弾と同じ敵を見るため）
    UpdatePredictionLine();

    // SPACE（または Xbox コントローラーの A ボタン）を押した瞬間に、
    // 一番近い敵へ弾を1つ撃つのと同時に、移動方向へダッシュする（今は回数の制限なし）
    // （弾はダッシュする前の位置から飛ぶ。ダッシュは次のフレームから進む）
    if (input->TriggerKey(DIK_SPACE) || input->TriggerPadButton(XINPUT_GAMEPAD_A)) {
        FireBullet();
        player_->StartDash();
    }

    level_->Update();
}

void GameScene::Draw() {
    // 3D（追加した順：天球 → 地面 → プレイヤー → 敵 → 予測線 → 弾）
    DrawObjects3D();
    level_->Draw();   // レベルはシーンのリストに入っていないので、別に描く（3D の設定はしてある）

    // 2D（画面の上に重ねて描く：ゲージ → 円とリング）
    DrawObjects2D();
}

void GameScene::Finalize() {
    // シングルトンに渡したカメラを外す（カメラを消す前に必ず行う）
    Object3dCommon::GetInstance()->SetDefaultCamera(nullptr);

    // 借りているポインタを先に忘れてから、シーンのオブジェクトを全部消す
    player_ = nullptr;
    gauge_ = nullptr;
    predictionLine_ = nullptr;
    enemies_.clear();
    ClearObjects();

    level_.reset();
    camera_.reset();
}
