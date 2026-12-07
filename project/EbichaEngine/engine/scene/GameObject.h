#pragma once
#include "IEditorInspectable.h"
#include "Sphere.h"
#include "AABB.h"

class Input;

// 何者か（当たった相手が誰かを見分けるため）
enum class ObjectTag {
	None,
	Player,
	Enemy,
	Bullet,
};

// 当たり判定の形（None なら当たり判定をしない）
enum class ColliderShape {
	None,
	Sphere,
	AABB,
};

// シーンに置くもの全部の親クラス
//   ・シーン（BaseScene）の AddObject で作ると、Update・Draw・削除をシーンがまとめてやってくれる
//   ・使う関数だけ override すればよい（何もしない関数は、空の中身を用意してある）
//   ・Initialize はクラスごとに引数が違うので、ここには書かない（AddObject が呼ぶ）
class GameObject : public IEditorInspectable {
public:
	virtual ~GameObject() = default;

	// 毎フレームの更新
	virtual void Update(Input* input) {}

	// 描画。3D は Object3dCommon の設定のあと、2D は SpriteCommon の設定のあとに、シーンが呼ぶ
	virtual void Draw3D() {}
	virtual void Draw2D() {}

	// エディタの Inspector に出すものがないクラスのために、空の中身を用意しておく
	void OnInspector() override {}

	// 消したいときは、印を付けるだけ。実際に消すのはシーン（Update が終わったあと）
	void Destroy() { isDead_ = true; }
	bool IsDead() const { return isDead_; }

	// ===== 当たり判定 =====
	// 自分が何者か
	ObjectTag GetTag() const { return tag_; }

	// 当たり判定の形。判定したいクラスだけ override する
	virtual ColliderShape GetColliderShape() const { return ColliderShape::None; }

	// 今の位置での形を返す（GetColliderShape で返した形のほうだけ override する）
	// 位置は毎フレーム変わるので、変数で持たずに、呼ばれたときに作って返す
	virtual Sphere GetSphere() const { return {}; }
	virtual AABB GetAABB() const { return {}; }

	// 当たったときにシーンが呼ぶ（other：当たった相手）
	// 重なっている間は、毎フレーム呼ばれる
	virtual void OnCollision(GameObject* other) {}

protected:
	// 子クラスの Initialize で呼ぶ
	void SetTag(ObjectTag tag) { tag_ = tag; }

private:
	bool isDead_ = false;
	ObjectTag tag_ = ObjectTag::None;
};
