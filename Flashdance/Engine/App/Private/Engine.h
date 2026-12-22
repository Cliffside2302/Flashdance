#pragma once


#include <App\\Public\\IEngine.h>

#include <PlatformWin32\\Public\\IWindow.h>
#include <PlatformWin32\\Public\\WindowFactory.h>
#include <Renderer\\Public\\IRenderer.h>
#include <Renderer\\Public\\RenderFactory.h>

#include <Input\\Public\\IInputAdapter.h>
#include <Input\\Public\\IInputSink.h>
#include <Input\\Private\\Win32InputAdapter.h>
#include <Input\\Private\\InputManager.h>

#include <Core\\Public\\Timer.h>

#include <App\\Private\\EngineContext.h>

//WIP
#include <GameFramework\\Private\\PlayerController.h>
#include <Renderer\\Private\\RenderData.h>




class Flashdance : public IEngine
{

public:
	virtual void Initialize(CreateParams& params);
	virtual void Update();
	virtual void Shutdown();

private:
EngineContext context = { };

private:
	//Working
	std::unique_ptr<IWindow> window = nullptr;
	std::unique_ptr<IRenderer> renderer = nullptr;
	std::unique_ptr<IInputAdapter> inputAdapter = nullptr;
	std::unique_ptr<InputManager> inputManager = nullptr;
	std::unique_ptr<Timer> engineTimer = nullptr;
	std::unique_ptr<Timer> frameTimer = nullptr;


	//WIP
	std::unique_ptr<PlayerController> playerController = nullptr;

};


