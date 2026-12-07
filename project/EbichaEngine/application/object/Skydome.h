#pragma once
#include <memory>
#include "EMath.h"
#include "Object3d.h"
#include "GameObject.h"

// 天球：内側に空のテクスチャを貼った大きな球で、シーン全体を包む
//   ・カメラと一緒に動かす（どこまで動いても、空の端に近づかないように）
//   ・ライティングは使わない（空が影で暗くならないように）
//   ※ カメラの Far（描画される一番遠い距離）が 100 なので、半径はそれより小さくする
class Skydome : public GameObject {
public:
	void Initialize(float radius = 90.0f);

	// center：天球の中心にする位置（ふつうはカメラの位置）
	// 天球の中心は、デフォルトカメラの位置に合わせる（カメラがなければ原点）
	void Update(Input* input) override;
	void Draw3D() override;

	void OnInspector() override;

private:
	std::unique_ptr<Object3d> object3d_;
	float radius_ = 90.0f;
};
