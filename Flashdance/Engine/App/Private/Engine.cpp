#include "Engine.h"


static unsigned int framesLastSecond = 0;


void Flashdance::Initialize(EngineCreateParams& params)
{
	//Input adapter Module (Convert WM_Messages to keyBuffer)
	

	// Platform Module (Win or Linux)
	this->window = WindowFactory::Create();

	// Renderer Module
	this->renderer = RendererFactory::Create();

	//Input Manager Module (Converts keyBuffers to game Actions)
	this->inputManager = std::make_unique<InputManager>();
	inputManager->Initialize(); //InputAdapter gets deleted here cause it was moved to belong to inputManager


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
	inputManager->UpdateInputState(); //Evaluate InputState
	InputState& currentInputState = inputManager->GetCurrentInputState(); //Can become obsolete
	std::queue<ActionEvent>& actionQueue = currentInputState.actionEvents;

	//Update continuous movements
	playerController->Update(currentInputState, 0.1f);

	while ( !actionQueue.empty() )
	{
		ActionEvent& next = actionQueue.front();
		actionQueue.pop();

		if ( next.consumed ) continue; //Already handled SOMEHOW (Should not yet be happening) - actually should only be used inside a buffer type

		//Consume Action
		next.consumed = true;
		switch ( next.type )
		{
		case JUMP:
		{
			this->playerController->camera.AdjustPosition(0, 1.0f, 0); //TODO: Code physics to give player momentum and weight
		}
		case ActionEventType::INTERACT:
		{
			//Do something
		}
		}

	}

<<<<<<< HEAD
	inputManager->ResetDeltas();
=======
	//Reset continuous states
	inputManager->ResetInputStates();
>>>>>>> origin/master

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
		std::wstring text = L"Flashdance Main Window";
		text += L" Time of last frame: " + std::to_wstring(frameTime) + L" ms";
		unsigned int fps = (framesLastSecond * (1000 / sampleTime));
		text += L" | " + std::to_wstring(fps) + L"FPS";
		//window->SetTitle(text);

		engineTimer->Restart();
		framesLastSecond = 0;
	}


}


void Flashdance::Shutdown()
{
	renderer->Shutdown();
}


