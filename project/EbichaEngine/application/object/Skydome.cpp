#include "Skydome.h"
#include "Object3dCommon.h"
#include "ModelManager.h"
#include "Camera.h"

#ifdef USE_IMGUI
#include "imgui.h"
#endif

namespace {
	// 天球に使うモデル（半径 1 の球。法線は内側向き。テクスチャは skydome.png）
	const char* kSkydomeModel = "skydome.obj";
}

void Skydome::Initialize(float radius)
{
	radius_ = radius;

	ModelManager* modelManager = ModelManager::GetInstance();
	modelManager->LoadModel(kSkydomeModel);

	// 空はライトの影響を受けないようにする
	if (Model* model = modelManager->FindModel(kSkydomeModel)) {
		model->SetEnableLighting(false);
	}

	object3d_ = std::make_unique<Object3d>();
	object3d_->Initialize(Object3dCommon::GetInstance());
	object3d_->SetModel(kSkydomeModel);
	object3d_->SetScale({ radius_, radius_, radius_ });
}

void Skydome::Update(Input* input)
{
	// 天球の中心を、今のデフォルトカメラの位置に合わせる（どこまで動いても、空の端に近づかないように）
	Camera* camera = Object3dCommon::GetInstance()->GetDefaultCamera();
	Vector3 center = camera ? camera->GetTranslate() : Vector3{ 0.0f, 0.0f, 0.0f };
	object3d_->SetTranslate(center);
	object3d_->SetScale({ radius_, radius_, radius_ });
	object3d_->Update();
}

void Skydome::Draw3D()
{
	object3d_->Draw();
}

void Skydome::OnInspector()
{
#ifdef USE_IMGUI
	// カメラの Far（100）を超えると、空が欠けて見える
	ImGui::DragFloat("Radius", &radius_, 0.5f, 10.0f, 99.0f);
	ImGui::TextDisabled("Position follows the camera.");
#endif
}
