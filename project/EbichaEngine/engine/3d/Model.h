#pragma once
#include "ModelCommon.h"
#include "EMath.h"

class Model
{
public:

	struct VertexData {
		Vector4 position;
		Vector2 texcoord;
		Vector3 normal;
	};

	struct Material {
		Vector4 color;
		int32_t enableLighting;
		float padding[3];
		Matrix4x4 uvTransform;
	};


	struct MaterialData {
		std::string textureFilePath;
		uint32_t textureIndex = 0;
	};

	struct ModelData {
		std::vector<VertexData> vertices;
		MaterialData material;
	};


public:
	void Initialize(ModelCommon*modelCommon, const std::string& directorpath, const std::string& filename);
	void Draw();

	// ライティングを使うか（天球のように、ライトの影響を受けたくないものは false にする）
	// ※ マテリアルはモデルごとに1つなので、同じモデルを使うオブジェクト全部に効く
	void SetEnableLighting(bool enable) { materialData->enableLighting = enable ? 1 : 0; }

	// テクスチャの貼り方（UV）の変換。地面でテクスチャを繰り返し貼るときなどに使う
	void SetUVTransform(const Matrix4x4& uvTransform) { materialData->uvTransform = uvTransform; }


	static MaterialData LoadMaterialTemplateFile(const std::string& directoryPath, const std::string& filename);
	static ModelData LoadObjFile(const std::string& directoryPath, const std::string& filename);

private:
	ModelCommon* modelCommon_=nullptr;


	ModelData modelData;
	Microsoft::WRL::ComPtr<ID3D12Resource> vertexResource;
	D3D12_VERTEX_BUFFER_VIEW vertexBufferView{};
	VertexData* vertexData = nullptr;

	Microsoft::WRL::ComPtr<ID3D12Resource> materialResource;
	Material* materialData = nullptr;

};

