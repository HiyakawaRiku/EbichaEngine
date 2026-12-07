#include "Ground.h"
#include "Object3dCommon.h"
#include "ModelManager.h"

#ifdef USE_IMGUI
#include "imgui.h"
#endif

namespace {
	// 地面に使うモデル（y = 0 の 1×1 の板。法線は上向き。テクスチャは石レンガの ground.png）
	// ※ plane.obj は Object3d (1) も使っているので、地面専用のモデルを分けている
	const char* kGroundModel = "ground.obj";
}

void Ground::Initialize(float size, float tileSize)
{
	ModelManager* modelManager = ModelManager::GetInstance();
	modelManager->LoadModel(kGroundModel);

	// テクスチャを敷き詰める：UV を (size / tileSize) 倍にすると、テクスチャがその回数だけ繰り返される
	// （サンプラーが WRAP なので、0〜1 を超えた UV は繰り返しになる）
	// 例：size 100、tileSize 10 なら、縦横それぞれ 10 回繰り返す
	if (Model* model = modelManager->FindModel(kGroundModel)) {
		float repeat = size / tileSize;
		model->SetUVTransform(MakeScaleMatrix({ repeat, repeat, 1.0f }));
	}

	object3d_ = std::make_unique<Object3d>();
	object3d_->Initialize(Object3dCommon::GetInstance());
	object3d_->SetModel(kGroundModel);
	object3d_->SetTranslate({ 0.0f, 0.0f, 0.0f });
	object3d_->SetScale({ size, 1.0f, size });   // 1×1 の板を、size × size に広げる
}

void Ground::Update(Input* input)
{
	object3d_->Update();
}

void Ground::Draw3D()
{
	object3d_->Draw();
}

void Ground::OnInspector()
{
#ifdef USE_IMGUI
	object3d_->OnInspector();
#endif
}
