#pragma once


#include <App\\Public\\IEngine.h>

#include <PlatformWin32\\Public\\IWindow.h>
#include <PlatformWin32\\Public\\WindowFactory.h>
#include <Renderer\\Public\\IRenderer.h>
#include <Renderer\\Public\\RenderFactory.h>



//WIP
#include <Input\\Public\\IInputAdapter.h>
#include <Input\\Private\\Win32InputAdapter.h>
#include <Input\\Private\\InputManager.h>
#include <Game\\Private\\PlayerController.h>


class Flashdance : public IEngine
{

	public:
	virtual void Initialize(CreateParams& params);
	virtual void Update();
	virtual void Shutdown();


	private:
	void InitializeUniqueCores();
	void InitializeInput();
	void InitializeRenderer();
	void InitializeRID();
	void InitializePlatform();

	std::unique_ptr<IInputAdapter> input = nullptr;
	std::unique_ptr<	IWindow> window = nullptr;
	std::unique_ptr<IRenderer> renderer = nullptr;
	std::unique_ptr<InputManager> inputManager = nullptr;
};