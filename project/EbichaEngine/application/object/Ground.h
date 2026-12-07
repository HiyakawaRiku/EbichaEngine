#pragma once
#include <memory>
#include "Object3d.h"
#include "GameObject.h"

// 地面：ground.obj（y = 0 の 1×1 の板）を大きく広げ、石レンガのテクスチャ（ground.png）を敷き詰める
class Ground : public GameObject {
public:
	// size：地面の一辺の長さ
	// tileSize：テクスチャ1枚を貼る大きさ（一辺）。ground.png は1枚にレンガが横4つ・縦8段なので、
	//           10 にすると、レンガ1個は 幅 2.5 × 奥行き 1.25 になる
	void Initialize(float size = 100.0f, float tileSize = 10.0f);
	void Update(Input* input) override;
	void Draw3D() override;

	void OnInspector() override;

private:
	std::unique_ptr<Object3d> object3d_;
};
