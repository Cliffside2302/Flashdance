#include "Engine.h"

void Flashdance::Initialize(CreateParams& params)
{
	//Input adapter Module (Convert WM_Messages to keyBuffer)
	this->inputAdapter = std::make_unique<Win32InputAdapter>();

	// Platform Module (Win or Linux)
	this->window = WindowFactory::Create();

	// Renderer Module
	this->renderer = RendererFactory::Create();

	//Input Manager Module (Converts keyBuffers to game Actions)
	this->inputManager = std::make_unique<InputManager>();

	//Player Controller Module
	this->playerController = std::make_unique<PlayerController>();
	playerController->Initialize();

	//Callback pointer to the inputManager via windowProc
	params.pEngine = inputAdapter.get();

	window->Initialize(params);
	window->Show();

	renderer->Initialize(window.get());

	inputManager->Initialize(std::move(inputAdapter));

	engineTimer = std::make_unique<Timer>();
	engineTimer->Start();

}

void Flashdance::Update()
{

	inputManager->FillInputBuffer();
	inputManager->EvaluateInput();

	std::queue<InputEvent>& inputs = inputManager->GetInputStream();

	InputState currentInputState = inputManager->GetCurrentInputState();

	playerController->Update(currentInputState, 1.0f);

	DirectX::XMMATRIX wvp = playerController->camera.GetViewProjMatrix();

	RenderData data = { .wvpMatrix = wvp };

	renderer->BeginFrame();
	renderer->Render(data);
	renderer->EndFrame();

	inputManager->FlushInputBuffer();

	double frameTime = engineTimer->RestartAndGetMilliseconds();

	HWND handle = static_cast<HWND>(window->GetNativeWindowHandle().value);

	std::wstring text = L"Flashdance Main Window";
	text += L" FrameTime: " + std::to_wstring(frameTime) + L" ms";
	text += L" | " + std::to_wstring(1 / frameTime * 1000) + L"FPS";

	SetWindowText(handle, text.c_str());
}


void Flashdance::Shutdown()
{
	inputManager->FlushInputBuffer();
	renderer->Shutdown();
}


