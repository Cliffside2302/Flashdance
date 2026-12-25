#include "Engine.h"


static unsigned int framesSinceLast = 0;


void Flashdance::Initialize(EngineCreateParams& params)
{
	//Input adapter Module (Convert WM_Messages to keyBuffer)

	// Platform Module (Win or Linux)
	this->window = WindowFactory::Create();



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



	//Setup internal timers
	engineTimer = std::make_unique<Timer>(); //for physics, etc
	frameTimer = std::make_unique<Timer>(); //for FPS counters
	physicsTimer = std::make_unique<Timer>(); //For Physics
	engineTimer->Start();
	frameTimer->Start();
	physicsTimer->Start();

	//Initialize Physics World
	physicsWorld = std::make_unique<PhysicsWorld>();
	physicsWorld->Initialize();

	physicsWorld->SetSpeedModifier(1.0f);
	physicsWorld->SetTickrate(60.0f);

	//Initialize Scene Manager
	sceneManager = std::make_unique<SceneManager>();
	sceneManager->Initialize();

	sceneManager->CreateObject();

	//Create the default origin/Spawn
	CreateDefaultScene();

	//Initialize graphics
	meshManager = std::make_unique<D3D12MeshManager>();
	resourceManager = std::make_unique<D3D12ResourceManager>();
	deviceManager = std::make_unique<D3D12DeviceManager>();
	
	deviceManager->Initialize();
	deviceManager->CreateDevice();
	meshManager->Initialize(deviceManager->GetDevice());
	resourceManager->Initialize(deviceManager->GetDevice());

	// Renderer Module
	this->renderer = RendererFactory::Create();
	//Initialize Render
	renderer->Initialize(deviceManager->GetDevice(), window.get());
}

void Flashdance::Update()
{
	float frameTime = frameTimer->RestartAndGetMilliseconds(); //Time since the last time, this method was called (dt)
	float tickMultiplier = 0.01f;
	float dt = frameTime * tickMultiplier; //timestep for renderer is the time between frames

	//TODO: maybe make input polling also run only 40 times a second to save resources
	inputManager->UpdateInputState(); //Evaluate InputState
	InputState& currentInputState = inputManager->GetCurrentInputState(); //Can become obsolete
	std::queue<ActionEvent>& actionQueue = currentInputState.actionEvents;

	//Update continuous movements
	playerController->Update(currentInputState, dt);

	while ( !actionQueue.empty() )
	{
		ActionEvent next = actionQueue.front(); //Do not use reference cause the queu.pop() would leave it dangling
		actionQueue.pop();

		if ( next.consumed ) continue; //Already handled SOMEHOW (Should not yet be happening) - actually should only be used inside a buffer type

		//Consume Action
		next.consumed = true;
		switch ( next.type )
		{
		case JUMP:
		{
			this->playerController->physicsComponent.SetVelocity(0.0f, 5.0f, 0.0f);
			break;
		}
		case INTERACT:
		{

		}
		default: break;
		}

	}


	//Do render work with gathered data (POD)
	DirectX::XMMATRIX wvp = playerController->camera.GetViewProjMatrix();
	RenderData data = { .wvpMatrix = wvp };

	renderer->BeginFrame();
	renderer->Render(data);
	renderer->EndFrame();


	//Print FRAMES PER SECOND and/or GPU TIME
	//TODO: make this a method and create a CLOCK class (similar to TIMER) that gives me a bool() operator overload if the tickrate is matched
	{
		float time = engineTimer->GetMillisecondsElapsed();
		float sampleTime = 500;
		++framesSinceLast;

		if ( time > sampleTime )
		{
			//Set Text to Window
			std::wstring text = L"Flashdance Main Window";
			text += L" Time of last frame: " + std::to_wstring(frameTime) + L" ms";
			unsigned int fps = static_cast<unsigned int>(framesSinceLast * (1000 / sampleTime));
			text += L" | " + std::to_wstring(fps) + L"FPS";
			framesSinceLast = 0;

			window->SetTitle(text);
			engineTimer->Restart();
		}
	}

	//timestep for physics is the time between physics update instances
	float physicTarget = 1 / physicsWorld->GetTickrate();
	float physicsTime = physicsTimer->GetSecondsElapsed();

	if ( physicsTime > physicTarget )
	{
		physicsWorld->Update(physicsTime); //Time since last update
		physicsTimer->Restart();
	}

	ObjectHandle h = sceneManager->CreateObject();
	SceneObject* p = this->sceneManager->LookupHandle(h);
	sceneManager->DestroyObject(h);
	p = this->sceneManager->LookupHandle(h);
	sceneManager->EndFrame();
	p = this->sceneManager->LookupHandle(h);

}


void Flashdance::Shutdown()
{
	renderer->Shutdown();
}

void Flashdance::CreateDefaultScene()
{
	physicsWorld->AddRigidBody(playerController->GetPhysicsComponent());
}


