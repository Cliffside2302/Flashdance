#include "Engine.h"


static unsigned int framesLastSecond = 0;


void Flashdance::Initialize(EngineCreateParams& params)
{
	//Input adapter Module (Convert WM_Messages to keyBuffer)
	this->inputAdapter = std::make_unique<InputAdapter>();

	// Platform Module (Win or Linux)
	this->window = WindowFactory::Create();

	// Renderer Module
	this->renderer = RendererFactory::Create();

	//Input Manager Module (Converts keyBuffers to game Actions)
	this->inputManager = std::make_unique<InputManager>();
	inputManager->Initialize(std::move(inputAdapter)); //InputAdapter gets deleted here cause it was moved to belong to inputManager


	//Player Controller Module
	this->playerController = std::make_unique<PlayerController>();
	playerController->Initialize();


	//Callback pointer to the EngineContext via windowProc
	this->currentContext.pWindow = window.get();
	this->currentContext.inputAdapter = inputManager->GetInputAdapter();
	this->currentContext.inputSink = inputManager->GetInputAdapter();

	params.engineContext = &this->currentContext;

	//Initialize the window with the parameters passed to it
	window->Initialize(params);
	window->Show();

	//Initialize Render
	renderer->Initialize(window.get());

	//Setup internal timers
	engineTimer = std::make_unique<Timer>(); //for physics, etc
	frameTimer = std::make_unique<Timer>(); //for FPS counters
	engineTimer->Start();
	frameTimer->Start();

}

void Flashdance::Update()
{
	std::queue<InputEvent>& inputs = inputManager->GetInputStream();

	InputState currentInputState = inputManager->GetCurrentInputState();


	playerController->Update(currentInputState, 1.0f);

	DirectX::XMMATRIX wvp = playerController->camera.GetViewProjMatrix();

	RenderData data = { .wvpMatrix = wvp };

	//Do render work with gathered data (POD)
	renderer->BeginFrame();
	renderer->Render(data);
	renderer->EndFrame();


	//Print FRAMES PER SECOND and/or GPU TIME
	{
		float time = engineTimer->GetMillisecondsElapsed();
		float frameTime = frameTimer->RestartAndGetMilliseconds();
		float sampleTime = 500;
		++framesLastSecond;
		if ( time < sampleTime )
		{
			return;
		}
		//Set Text to Window
		HWND handle = static_cast<HWND>(window->GetNativeWindowHandle().value);
		std::wstring text = L"Flashdance Main Window";
		text += L" Time of last frame: " + std::to_wstring(frameTime) + L" ms";
		UINT fps = (framesLastSecond * (1000 / sampleTime));
		text += L" | " + std::to_wstring(fps) + L"FPS";
		SetWindowText(handle, text.c_str());

		engineTimer->Restart();
		framesLastSecond = 0;
	}


}


void Flashdance::Shutdown()
{
	renderer->Shutdown();
}


