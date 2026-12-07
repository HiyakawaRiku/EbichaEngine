#include "Enemy.h"
#include "Object3dCommon.h"
#include "ModelManager.h"

namespace {
	// 敵の見た目に使うモデル（スライム。足元が y = 0、正面が +Z）
	const char* kEnemyModel = "enemy.obj";
}

void Enemy::Initialize(const Vector3& position, float yaw)
{
	SetTag(ObjectTag::Enemy);

	ModelManager::GetInstance()->LoadModel(kEnemyModel);   // 2回目以降は、読み込み済みのものが使われる

	object3d_ = std::make_unique<Object3d>();
	object3d_->Initialize(Object3dCommon::GetInstance());
	object3d_->SetModel(kEnemyModel);
	object3d_->SetTranslate(position);
	object3d_->SetRotate({ 0.0f, yaw, 0.0f });
	object3d_->SetScale({ 2.0f, 2.0f, 2.0f });
}

void Enemy::Update(Input* input)
{
	object3d_->Update();
}

void Enemy::Draw3D()
{
	object3d_->Draw();
}

void Enemy::OnInspector()
{
#ifdef USE_IMGUI
	object3d_->OnInspector();
#endif
}

Sphere Enemy::GetSphere() const
{
	// 足元ではなく、体の真ん中を中心にする
	Vector3 center = GetPosition();
	center.y += kCenterHeight;
	return { center, kRadius };
}

void Enemy::OnCollision(GameObject* other)
{
	// 弾に当たったら消える
	if (other->GetTag() == ObjectTag::Bullet) {
		Destroy();
	}
}
