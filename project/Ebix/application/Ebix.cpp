#include "Ebix.h"
#include "TitleScene.h"
#include "GamePlayScene.h"
#include "Logger.h"
#include <format>

using namespace Logger;

void Ebix::InitializeLog() {
	std::chrono::system_clock::time_point now = std::chrono::system_clock::now();
	std::chrono::time_point<std::chrono::system_clock, std::chrono::seconds> nowSeconds =
		std::chrono::time_point_cast<std::chrono::seconds>(now);

	std::chrono::zoned_time localTime{ std::chrono::current_zone(), nowSeconds };

	std::string dateString = std::format("{:%Y%m%d_%H%M%S}", localTime);
	std::string logFilePath = std::string("logs/") + dateString + ".log";
	logStream_.open(logFilePath);
}

void Ebix::Initialize() {
	InitializeLog();

	winApp_ = std::make_unique<WinApp>();
	winApp_->Initialize();

	dxCommon_ = std::make_unique<DirectXCommon>();
	dxCommon_->Initialize(winApp_.get());

	input_ = std::make_unique<Input>();
	input_->Initialize(winApp_.get());

	srvManager_ = std::make_unique<SrvManager>();
	srvManager_->Initialize(dxCommon_.get());

	imGuiManager_ = std::make_unique<ImGuiManager>();
	imGuiManager_->Initialize(winApp_.get(), dxCommon_.get(), srvManager_.get());

	// 各種シングルトンの初期化
	SpriteCommon::GetInstance()->Initialize(dxCommon_.get());
	Object3dCommon::GetInstance()->Initialize(dxCommon_.get());
	ModelCommon::GetInstance()->Initialize(dxCommon_.get());
	TextureManager::GetInstance()->Initialize(dxCommon_.get(), srvManager_.get());
	ModelManager::GetInstance()->Initialize(dxCommon_.get());
	ParticleManager::GetInstance()->Initialize(dxCommon_.get(), srvManager_.get());
	Sound::GetInstance()->Initialize();

	// GamePlayScene の初期化
	SceneManager::GetInstance()->Initialize();
	SceneManager::GetInstance()->ChangeScene(std::make_unique<TitleScene>());
}

void Ebix::Run() {
	while (true) {
		if (winApp_->ProcessMessage()) {
			break;
		}

		Update();
		Draw();
	}
}

void Ebix::Update() {
	input_->Update();

	imGuiManager_->BeginFrame();
	SceneManager::GetInstance()->Update(input_.get());
	imGuiManager_->EndFrame();
}

void Ebix::Draw() {
	srvManager_->PreDraw();
	dxCommon_->PreDraw();

	SceneManager::GetInstance()->Draw();

	imGuiManager_->Draw();

	dxCommon_->PostDraw();
}

void Ebix::Finalize() {

	SceneManager::GetInstance()->Finalize();

	Sound::GetInstance()->Finalize();

	imGuiManager_->Finalize();

	ParticleManager::GetInstance()->Finalize();
	ModelManager::GetInstance()->Finalize();
	TextureManager::GetInstance()->Finalize();

	Object3dCommon::GetInstance()->Finalize();
	SpriteCommon::GetInstance()->Finalize();
	srvManager_->Finalize();

	dxCommon_->Finalize();
	winApp_->Finalize();
}