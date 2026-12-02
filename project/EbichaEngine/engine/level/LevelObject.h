#pragma once
#include <memory>
#include <string>
#include "LevelData.h"
#include "IEditorInspectable.h"
#include "Object3d.h"

// レベルに置かれたオブジェクト1つ分
//   MESH  ：file_name のモデルを表示する
//   EMPTY ：見た目を持たない「空のオブジェクト」。何も描かず、位置などの情報だけを持つ
// 位置・回転・大きさは、中の Object3d が持っている（エンジンの座標）
class LevelObject : public IEditorInspectable {
public:
	// JSON（Blender の座標）のデータから作る
	void Initialize(const LevelObjectData& data);

	// 今の状態を、JSON（Blender の座標）のデータにする
	LevelObjectData ToData() const;

	void Update();
	void Draw();

	void OnInspector() override;

	const std::string& GetName() const { return name_; }
	const std::string& GetType() const { return type_; }

	// 今の位置（エンジンの座標）。PlayerSpawn などの目印の位置を取り出すときに使う
	const Vector3& GetTranslate() const { return object3d_->GetTranslate(); }

private:
	std::string type_;
	std::string name_;
	std::string fileName_;

	std::unique_ptr<Object3d> object3d_;

	// モデルを読み込んだか（false のものは Draw で何も描かない）
	bool hasModel_ = false;
};
