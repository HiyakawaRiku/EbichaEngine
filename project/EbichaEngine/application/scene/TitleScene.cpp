#include "TitleScene.h"
#include "SceneManager.h"
#include "Input.h"
#include "Editor.h"
#include "SpriteCommon.h"
#include "Object3dCommon.h"

void TitleScene::Initialize() {
    SpriteCommon* spriteCommon = SpriteCommon::GetInstance();
    Object3dCommon* object3dCommon = Object3dCommon::GetInstance();

    // テクスチャ読込（環境に合わせて変更してください）
    textureIndex_ = TextureManager::GetInstance()->Load("Resources/uvChecker.png");

    // タイトル表示用スプライト生成
    titleSprite_ = std::make_unique<Sprite>();
    titleSprite_->Initialize(spriteCommon, textureIndex_);
    titleSprite_->SetPosition({ 400.0f, 300.0f });
    titleSprite_->SetAnchorPoint({ 0.5f, 0.5f });

    Editor::GetInstance()->Register("Title Sprite", titleSprite_.get());

	// カメラ：原点に置いて、少しだけ上を向かせる（空が見えるように）
	// X の回転をマイナスにすると上を向く
	camera_ = std::make_unique<Camera>();
	camera_->SetTranslate({ 0.0f, 0.0f, 0.0f });
	camera_->SetRotate({ -0.2f, 0.0f, 0.0f });
	camera_->Update();
	// ※ シングルトンに渡したポインタは Finalize で必ず nullptr に戻すこと
	object3dCommon->SetDefaultCamera(camera_.get());

	// 天球（Object3d がカメラを覚えるので、カメラをセットしたあとで作る）
	AddObject<Skydome>("Skydome", 90.0f);   // カメラの Far（100）より小さい半径にする
}

void TitleScene::Update(Input* input) {
    titleSprite_->Update();

    // ENTERキーまたはSPACEキーを押したら GamePlayScene へ遷移
    if (input->TriggerKey(DIK_RETURN) || input->TriggerKey(DIK_SPACE)) {
        SceneManager::GetInstance()->ChangeScene("GAMEPLAY");
    }

	camera_->Update();
	UpdateObjects(input);   // 天球などのオブジェクトをまとめて更新する
}

void TitleScene::Draw() {
	DrawObjects();   // 3D（天球など）→ 2D の順に、まとめて描く

    // シーンのリストに入っていないスプライトは、そのあとで描く（2D の設定は DrawObjects がしてある）
    titleSprite_->Draw();
}

void TitleScene::Finalize() {
    // シングルトンに渡したカメラを外す（カメラを消す前に必ず行う）
    Object3dCommon::GetInstance()->SetDefaultCamera(nullptr);

    ClearObjects();
    titleSprite_.reset();
    camera_.reset();
}