#include "Engine.h"

void Flashdance::Initialize(CreateParams& params)
{
	//Input adapter Module (Convert WM_Messages to keyBuffer)
	this->input = std::make_unique<Win32InputAdapter>();

	// Platform Module (Win or Linux)
	this->window = WindowFactory::Create();

	// Renderer Module
	this->renderer = RendererFactory::Create();

	//Input Manager Module (Converts keyBuffers to game Actions)
	this->inputManager = std::make_unique<InputManager>();

	//Callback pointer to the inputManager via windowProc
	params.pEngine = input.get();

	window->Initialize(params);
	window->Show();

	renderer->Initialize(window.get());

	inputManager->Initialize(std::move(input));

}

void Flashdance::Update()
{

	inputManager->FillInputBuffer();
	inputManager->EvaluateInput();

	std::queue<InputEvent>& inputs = inputManager->GetInputStream();



	renderer->BeginFrame();
	renderer->Render();
	renderer->EndFrame();

	inputManager->FlushInputBuffer();
}


void Flashdance::Shutdown()
{
	renderer->Shutdown();
}


