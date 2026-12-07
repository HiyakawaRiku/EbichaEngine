#include "BlendMode.h"

D3D12_BLEND_DESC CreateBlendDesc(BlendMode mode) {
	D3D12_BLEND_DESC desc{};
	auto& rt = desc.RenderTarget[0];
	rt.RenderTargetWriteMask = D3D12_COLOR_WRITE_ENABLE_ALL;
	if (mode == BlendMode::kNone) { return desc; } // BlendEnable = FALSE

	rt.BlendEnable = TRUE;
	// アルファ（不透明度）の書き込み方：新しいα + 今のα ×（1 − 新しいα）
	//   ゲーム画面は RenderTexture に描いて、エディタの ImGui::Image で表示している。
	//   ImGui はこのアルファで透かして表示するので、描いたもののαをそのまま書く（DestBlendAlpha = ZERO）と、
	//   画像の透明な部分の α が 0 になり、裏の ImGui の暗い背景が透けて黒く見えてしまう。
	//   この式なら、下が不透明（α=1）のときは 1 のまま残る
	rt.SrcBlendAlpha = D3D12_BLEND_ONE;
	rt.DestBlendAlpha = D3D12_BLEND_INV_SRC_ALPHA;
	rt.BlendOpAlpha = D3D12_BLEND_OP_ADD;

	switch (mode) {
	case BlendMode::kNormal:   rt.SrcBlend = D3D12_BLEND_SRC_ALPHA;     rt.DestBlend = D3D12_BLEND_INV_SRC_ALPHA; rt.BlendOp = D3D12_BLEND_OP_ADD;          break;
	case BlendMode::kAdd:      rt.SrcBlend = D3D12_BLEND_SRC_ALPHA;     rt.DestBlend = D3D12_BLEND_ONE;           rt.BlendOp = D3D12_BLEND_OP_ADD;          break;
	case BlendMode::kSubtract: rt.SrcBlend = D3D12_BLEND_SRC_ALPHA;     rt.DestBlend = D3D12_BLEND_ONE;           rt.BlendOp = D3D12_BLEND_OP_REV_SUBTRACT; break;
	case BlendMode::kMultiply: rt.SrcBlend = D3D12_BLEND_ZERO;          rt.DestBlend = D3D12_BLEND_SRC_COLOR;     rt.BlendOp = D3D12_BLEND_OP_ADD;          break;
	case BlendMode::kScreen:   rt.SrcBlend = D3D12_BLEND_INV_DEST_COLOR; rt.DestBlend = D3D12_BLEND_ONE;          rt.BlendOp = D3D12_BLEND_OP_ADD;          break;
	case BlendMode::kDarken:        rt.SrcBlend = D3D12_BLEND_ONE;       rt.DestBlend = D3D12_BLEND_ONE;           rt.BlendOp = D3D12_BLEND_OP_MIN; break;
	case BlendMode::kLighten:       rt.SrcBlend = D3D12_BLEND_ONE;       rt.DestBlend = D3D12_BLEND_ONE;           rt.BlendOp = D3D12_BLEND_OP_MAX; break;
	case BlendMode::kPremultiplied: rt.SrcBlend = D3D12_BLEND_ONE;       rt.DestBlend = D3D12_BLEND_INV_SRC_ALPHA; rt.BlendOp = D3D12_BLEND_OP_ADD; break;
	case BlendMode::kMultiplyAlpha: rt.SrcBlend = D3D12_BLEND_DEST_COLOR; rt.DestBlend = D3D12_BLEND_INV_SRC_ALPHA; rt.BlendOp = D3D12_BLEND_OP_ADD; break;
	default: break;
	}
	return desc;
}

// 名前の一覧（enumと同じ順番で書く）
static const char* kBlendModeNames[] = {
	"None",
	"Normal",
	"Add",
	"Subtract",
	"Multiply",
	"Screen",
	"Darken",
	"Lighten",
	"Premultiplied",
	"MultiplyAlpha",
};

// 名前の数とモードの数が違ったら、ビルドの時点でエラーにする
static_assert(_countof(kBlendModeNames) == (int)BlendMode::kCount,
	"BlendModeを追加したら kBlendModeNames にも名前を追加してください");

const char* GetBlendModeName(BlendMode mode) {
	return kBlendModeNames[(int)mode];
}
