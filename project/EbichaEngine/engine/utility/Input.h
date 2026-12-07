#pragma once
#define DIRECTINPUT_VERSION    0x0800  // DirectInputのバージョン指定
#include <dinput.h>
#include <Xinput.h>   // Xbox コントローラー

#include <wrl.h>

#include "WinApp.h"

class Input
{
public:
	template<class T>using ComPtr = Microsoft::WRL::ComPtr<T>;
public:
	void Initialize(WinApp*winApp);
	void Update();

	// ===== キーボード =====
	bool PushKey(BYTE keyNumber);
	bool TriggerKey(BYTE keyNumber);

	// ===== Xbox コントローラー（1台目） =====
	// つながっているか
	bool IsPadConnected() const { return padConnected_; }

	// ボタンを押しているか / 押した瞬間か
	// button には XINPUT_GAMEPAD_A や XINPUT_GAMEPAD_DPAD_UP（十字キーの上）などを渡す
	bool PushPadButton(WORD button) const;
	bool TriggerPadButton(WORD button) const;

	// 左スティックの傾き（-1.0 〜 1.0）。X は右がプラス、Y は上（奥）がプラス
	// 中心付近の小さな傾き（デッドゾーン）は 0 として扱う
	float GetLeftStickX() const;
	float GetLeftStickY() const;

private:
	WinApp* winApp = nullptr;

	ComPtr<IDirectInput8> directInput = nullptr;
	ComPtr<IDirectInputDevice8> keyboard = nullptr;

	BYTE key[256] = {};
	BYTE preKey[256] = {};

	// Xbox コントローラーの状態（今のフレームと、前のフレーム）
	XINPUT_STATE padState_ = {};
	XINPUT_STATE prePadState_ = {};
	bool padConnected_ = false;
};
