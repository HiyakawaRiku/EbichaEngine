#include "Input.h"
#include <cassert>
#include <cstdlib>

#pragma comment(lib, "dinput8.lib")
#pragma comment(lib, "dxguid.lib")
#pragma comment(lib, "xinput.lib")

namespace {
	// スティックの値（-32768 〜 32767）を、-1.0 〜 1.0 にする
	// デッドゾーンより小さい傾きは 0 にする（触れていないのに、少しだけ動いてしまうのを防ぐ）
	float NormalizeStick(SHORT value, SHORT deadZone) {
		if (std::abs(value) < deadZone) {
			return 0.0f;
		}
		float result = static_cast<float>(value) / 32767.0f;
		if (result > 1.0f) { result = 1.0f; }
		if (result < -1.0f) { result = -1.0f; }
		return result;
	}
}

using namespace Microsoft::WRL;

void Input::Initialize(WinApp* winApp)
{
	this->winApp = winApp;

	// DirectInputの初期化
	HRESULT hr = DirectInput8Create(
		winApp->GetHInstance(), DIRECTINPUT_VERSION, IID_IDirectInput8,
		(void**)&directInput, nullptr);
	assert(SUCCEEDED(hr));

	// キーボードデバイスの生成
	hr = directInput->CreateDevice(GUID_SysKeyboard, &keyboard, NULL);
	assert(SUCCEEDED(hr));

	// 入力データ形式のセット
	hr = keyboard->SetDataFormat(&c_dfDIKeyboard); // 標準形式
	assert(SUCCEEDED(hr));

	// 排他制御レベルのセット
	hr = keyboard->SetCooperativeLevel(
		winApp->GetHwnd(), DISCL_FOREGROUND | DISCL_NONEXCLUSIVE | DISCL_NOWINKEY);
	assert(SUCCEEDED(hr));


}

void Input::Update()
{
	//前回のキー入力を保存
	memcpy(preKey, key, sizeof(key));

	//キーボード情報の取得開始
	keyboard->Acquire();

	//全キーの入力状態を取得する
	keyboard->GetDeviceState(sizeof(key), key);

	// Xbox コントローラー（1台目）の状態を取得する
	prePadState_ = padState_;
	padConnected_ = (XInputGetState(0, &padState_) == ERROR_SUCCESS);
	if (!padConnected_) {
		padState_ = {};   // つながっていないときは、何も押していない状態にする
	}
}

bool Input::PushPadButton(WORD button) const
{
	return (padState_.Gamepad.wButtons & button) != 0;
}

bool Input::TriggerPadButton(WORD button) const
{
	bool now = (padState_.Gamepad.wButtons & button) != 0;
	bool before = (prePadState_.Gamepad.wButtons & button) != 0;
	return now && !before;
}

float Input::GetLeftStickX() const
{
	return NormalizeStick(padState_.Gamepad.sThumbLX, XINPUT_GAMEPAD_LEFT_THUMB_DEADZONE);
}

float Input::GetLeftStickY() const
{
	return NormalizeStick(padState_.Gamepad.sThumbLY, XINPUT_GAMEPAD_LEFT_THUMB_DEADZONE);
}

bool Input::PushKey(BYTE keyNumber)
{
	if (key[keyNumber]) {
		return true;
	}

	return false;
}

bool Input::TriggerKey(BYTE keyNumber)
{

	if (key[keyNumber] && !preKey[keyNumber]) {
		return true;
	}
	return false;
}
