#include "Engine.h"


static unsigned int framesSinceLast = 0;


void Flashdance::Initialize(EngineCreateParams& params)
{
	// Platform Module (Win or Linux)
	this->window = WindowFactory::Create();

	//Input Manager Module (Converts keyBuffers to game Actions)
	this->inputManager = std::make_unique<InputManager>();
	inputManager->Initialize();

	//Initialize the window with the parameters passed to it
	window->Initialize(params);
	window->Show();
	window->SetInputSink(this->inputManager->GetInputAdapter()); //InputAdapter listens to the window (input)
	window->SetWindowListener(this); //Engine listens to the window (resize, minimize)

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
	physicsWorld->SetSpeedModifier(1.0f); //Default speed multiplier
	physicsWorld->SetTickrate(60.0f); //How oftenper second Physics shoud update

	// Graphics Module
	this->graphics = GraphicsFactory::Create();
	graphics->Initialize(*window);

	//Initialize Scene Manager
	sceneManager = std::make_unique<SceneManager>();
	sceneManager->Initialize();
	sceneManager->CreateObject(); //dummy for the moment

	//Create the default origin/Spawn
	CreateDefaultScene();
}

void Flashdance::Update()
{
	float updateTime = frameTimer->RestartAndGetMilliseconds(); //Time since the last Update
	float tickMultiplier = 0.01f;
	float dt = updateTime * tickMultiplier;

	//Update continuous movements
	InputState& currentInputState = inputManager->GetCurrentInputState(); //Can become obsolete
	playerController->Update(currentInputState, dt);

	EvaluateActionQueue();

	//Do render work with gathered data (POD)
	DirectX::XMMATRIX vpMat = playerController->camera.GetViewProjMatrix();
	RenderData data = { .viewProjMatrix = vpMat, .mesh = &meshes }; //TODO: create a mesh here
	graphics->Render(data);

	UpdateWindowTitle();

	//timestep for physics is the time between physics update instances
	float physicTarget = 1 / physicsWorld->GetTickrate();
	float physicsTime = physicsTimer->GetSecondsElapsed();

	if ( physicsTime > physicTarget )
	{
		physicsWorld->Update(physicsTime); //Time since last update
		physicsTimer->Restart();
	}
}

void Flashdance::Shutdown()
{
	physicsWorld->Shutdown();
	graphics->Shutdown();
}

void Flashdance::OnResize(unsigned int newX, unsigned int newY)
{}

void Flashdance::OnCreate()
{}

void Flashdance::OnMinimized()
{}

void Flashdance::CreateDefaultScene()
{
	//TODO: import vertex data stream here for meshes
	VertexPos floor[] = {
		{ 100.0f,  0.0f, 100.0f },
		{ 100.0f, 0.0f, -100.0f },
		{ -100.0f, 0.0f, 100.0f },
		
		{ -100.0f, 0.0f, 100.0f },
		{ 100.0f, 0.0f, -100.0f },
		{ -100.0f, 0.0f, -100.0f },
	};

	IMesh& meshManager = graphics->Mesh();

	this->meshes.push_back(meshManager.CreateMesh(floor, _countof(floor), sizeof(VertexPos)));

	VertexPos triangle[] = {
		{ -2.0f,  3.0f,  20.5f },
		{ 2.0f, 3.0f,  20.5f },
		{ 0.0f, 5.0f,  20.5f },
	};

	meshes.push_back(meshManager.CreateMesh(triangle, _countof(triangle), sizeof(VertexPos)));

	//Player Controller Module
	this->playerController = std::make_unique<PlayerController>();
	playerController->Initialize();
	physicsWorld->AddRigidBody(playerController->GetPhysicsComponent());
}

void Flashdance::UpdateWindowTitle()
{//Print FRAMES PER SECOND and/or GPU TIME
	//TODO: make this a method and create a CLOCK class (similar to TIMER) that gives me a bool() operator overload if the tickrate is matched
	{
		float time = engineTimer->GetMillisecondsElapsed();
		float sampleTime = 500;
		++framesSinceLast;

		if ( time > sampleTime )
		{
			unsigned int fps = static_cast<unsigned int>(framesSinceLast * (1000 / sampleTime));

			//Set Text to Window
			std::wstring text = L"Flashdance Main Window";
			text += L" Time of last frame: " + std::to_wstring(1 / (framesSinceLast / sampleTime)) + L" ms";
			text += L" | " + std::to_wstring(fps) + L"FPS";
			framesSinceLast = 0;

			window->SetTitle(text);
			engineTimer->Restart();
		}
	}
}

void Flashdance::EvaluateActionQueue()
{	//TODO: maybe make input polling also run only 40 times a second to save resources
	inputManager->UpdateInputState(); //Evaluate InputState
	InputState& currentInputState = inputManager->GetCurrentInputState(); //Can become obsolete
	std::queue<ActionEvent>& actionQueue = currentInputState.actionEvents;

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
}


