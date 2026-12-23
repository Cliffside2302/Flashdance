#pragma once


#include <App\\Public\\IEngine.h>

//Render
#include <PlatformWin32\\Public\\IWindow.h>
#include <PlatformWin32\\Public\\WindowFactory.h>
#include <Renderer\\Public\\IRenderer.h>
#include <Renderer\\Public\\RenderFactory.h>

//Input
#include <Input\\Public\\IInputSink.h>
#include <Input\\Private\\InputAdapter.h> //Changed recently
#include <Input\\Private\\InputManager.h>

//Misc
#include <Core\\Public\\Timer.h>
#include <App\\Private\\EngineContext.h> //For Callback CreateStruct

//WIP
#include <GameFramework\\Private\\PlayerController.h>
#include <Renderer\\Private\\RenderData.h>




class Flashdance : public IEngine
{

public:
	virtual void Initialize(EngineCreateParams& params);
	virtual void Update();
	virtual void Shutdown();

private:
EngineContext currentContext = { };

private:
	//Working
	std::unique_ptr<IWindow> window = nullptr;
	std::unique_ptr<IRenderer> renderer = nullptr;
	std::unique_ptr<InputAdapter> inputAdapter = nullptr; //Now a concrete type
	std::unique_ptr<InputManager> inputManager = nullptr;
	std::unique_ptr<Timer> engineTimer = nullptr;
	std::unique_ptr<Timer> frameTimer = nullptr;


	//WIP
	std::unique_ptr<PlayerController> playerController = nullptr;

};


