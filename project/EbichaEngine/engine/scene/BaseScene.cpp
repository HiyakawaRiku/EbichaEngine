#include "BaseScene.h"
#include "Object3dCommon.h"
#include "SpriteCommon.h"
#include "Collision.h"
#include <algorithm>

namespace {
    // 2つのオブジェクトの形の組み合わせを見て、合う IsCollision を呼ぶ
    bool IsHit(const GameObject& a, const GameObject& b) {
        ColliderShape sa = a.GetColliderShape();
        ColliderShape sb = b.GetColliderShape();

        if (sa == ColliderShape::Sphere && sb == ColliderShape::Sphere) {
            return IsCollision(a.GetSphere(), b.GetSphere());
        }
        if (sa == ColliderShape::AABB && sb == ColliderShape::AABB) {
            return IsCollision(a.GetAABB(), b.GetAABB());
        }
        if (sa == ColliderShape::Sphere && sb == ColliderShape::AABB) {
            return IsCollision(a.GetSphere(), b.GetAABB());
        }
        if (sa == ColliderShape::AABB && sb == ColliderShape::Sphere) {
            return IsCollision(b.GetSphere(), a.GetAABB());   // 球と箱の順番に入れ替えて呼ぶ
        }
        return false;
    }
}

void BaseScene::CheckCollisions() {
    for (size_t i = 0; i < objects_.size(); i++) {
        // j は i の次から（「A と B」を調べたら、「B と A」は調べなくてよい。自分自身とも調べない）
        for (size_t j = i + 1; j < objects_.size(); j++) {
            GameObject* a = objects_[i].get();
            GameObject* b = objects_[j].get();

            // 当たり判定がないもの・もう Destroy されたものは飛ばす
            // （1発の弾が、同じフレームで2体の敵を倒さないように）
            if (a->GetColliderShape() == ColliderShape::None || b->GetColliderShape() == ColliderShape::None) {
                continue;
            }
            if (a->IsDead() || b->IsDead()) {
                continue;
            }

            if (IsHit(*a, *b)) {
                // 両方に「当たったよ」と知らせる
                a->OnCollision(b);
                b->OnCollision(a);
            }
        }
    }
}

void BaseScene::UpdateObjects(Input* input) {
    // ① 追加待ちのものを、リストに合流させる
    for (auto& object : pendingObjects_) {
        objects_.push_back(std::move(object));
    }
    pendingObjects_.clear();

    // ② 全員を更新する
    for (auto& object : objects_) {
        object->Update(input);
    }

    // ③ Destroy されたものを消す（消す前に、エディタの登録を外す）
    std::erase_if(objects_, [](const std::unique_ptr<GameObject>& object) {
        if (object->IsDead()) {
            Editor::GetInstance()->Unregister(object.get());
            return true;
        }
        return false;
    });
}

void BaseScene::DrawObjects() {
    DrawObjects3D();
    DrawObjects2D();
}

void BaseScene::DrawObjects3D() {
    Object3dCommon::GetInstance()->CommonDrawSetting();
    for (auto& object : objects_) {
        object->Draw3D();
    }
}

void BaseScene::DrawObjects2D() {
    SpriteCommon::GetInstance()->CommonDrawSetting();
    for (auto& object : objects_) {
        object->Draw2D();
    }
}

void BaseScene::ClearObjects() {
    for (auto& object : objects_) {
        Editor::GetInstance()->Unregister(object.get());
    }
    for (auto& object : pendingObjects_) {
        Editor::GetInstance()->Unregister(object.get());
    }
    objects_.clear();
    pendingObjects_.clear();
}
