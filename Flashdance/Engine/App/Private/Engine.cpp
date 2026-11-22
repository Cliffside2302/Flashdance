#include "Engine.h"


static unsigned int framesLastSecond = 0;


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
	inputManager->Initialize(std::move(inputAdapter));


	//Player Controller Module
	this->playerController = std::make_unique<PlayerController>();
	playerController->Initialize();


	//Callback pointer to the EngineContext via windowProc
	EngineContext context = {};
	context.pWindow = window.get();
	context.inputAdapter = inputAdapter.get();
	context.inputSink = (IInputSink*)inputAdapter.get();

	params.pUserData = &context;

	window->Initialize(params);
	window->Show();

	renderer->Initialize(window.get());


	engineTimer = std::make_unique<Timer>();
	engineTimer->Start();
	frameTimer = std::make_unique<Timer>();
	frameTimer->Start();

}

void Flashdance::Update()
{

	std::queue<InputEvent>& inputs = inputManager->GetInputStream();

	InputState currentInputState = inputManager->GetCurrentInputState();

	playerController->Update(currentInputState, 1.0f);

	DirectX::XMMATRIX wvp = playerController->camera.GetViewProjMatrix();

	RenderData data = { .wvpMatrix = wvp };

	renderer->BeginFrame();
	renderer->Render(data);
	renderer->EndFrame();


	float time = engineTimer->GetMillisecondsElapsed();
	float frameTime = frameTimer->RestartAndGetMilliseconds();
	float sampleTime = 500;
	++framesLastSecond;
	if ( time < sampleTime )
	{
		return;
	}


	HWND handle = static_cast<HWND>(window->GetNativeWindowHandle().value);


	std::wstring text = L"Flashdance Main Window";
	text += L" Time of last frame: " + std::to_wstring(frameTime) + L" ms";
	UINT fps = (framesLastSecond * (1000 / sampleTime));
	text += L" | " + std::to_wstring(fps) + L"FPS";

	SetWindowText(handle, text.c_str());

	engineTimer->Restart();
	framesLastSecond = 0;
}


void Flashdance::Shutdown()
{
	renderer->Shutdown();
}


