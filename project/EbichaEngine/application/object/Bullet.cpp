#include "Bullet.h"
#include "Object3dCommon.h"
#include "ModelManager.h"
#include <cmath>

namespace {
	// 弾の見た目に使うモデル（半径 0.5 の黄色い球。中心が原点）
	const char* kBulletModel = "bullet.obj";
}
// ※ 線形補間の Lerp は、予測線でも使うので EMath.h に移した

void Bullet::Initialize(const Vector3& start, const Vector3& target, float speed)
{
	ModelManager* modelManager = ModelManager::GetInstance();
	modelManager->LoadModel(kBulletModel);   // 2回目以降は、読み込み済みのものが使われる
	// 光っているように見せるため、ライトの影響を受けないようにする
	if (Model* model = modelManager->FindModel(kBulletModel)) {
		model->SetEnableLighting(false);
	}

	SetTag(ObjectTag::Bullet);

	start_ = start;
	target_ = target;
	t_ = 0.0f;

	// 発射した位置から狙った位置までの距離
	float dx = target.x - start.x;
	float dy = target.y - start.y;
	float dz = target.z - start.z;
	float distance = std::sqrt(dx * dx + dy * dy + dz * dz);

	// 1フレームで t を増やす量。距離が 0 なら、1フレームで着いたことにする
	tStep_ = (distance > 0.0f) ? (speed / distance) : 1.0f;

	object3d_ = std::make_unique<Object3d>();
	object3d_->Initialize(Object3dCommon::GetInstance());
	object3d_->SetModel(kBulletModel);
	object3d_->SetTranslate(start);
	object3d_->SetScale({ 0.8f, 0.8f, 0.8f });   // 半径 0.4
}

void Bullet::Update(Input* input)
{
	// 進んだ割合を増やす。1 を超えないようにする
	t_ += tStep_;
	if (t_ >= 1.0f) {
		t_ = 1.0f;
		Destroy();   // 狙った位置に着いた（シーンが、Update のあとで消してくれる）
	}

	// 線形補間で、今の位置を決める
	object3d_->SetTranslate(Lerp(start_, target_, t_));

	object3d_->Update();
}

void Bullet::Draw3D()
{
	object3d_->Draw();
}

void Bullet::OnCollision(GameObject* other)
{
	// 敵に当たったら消える（敵のほうも、自分の OnCollision で消える）
	if (other->GetTag() == ObjectTag::Enemy) {
		Destroy();
	}
}
