#ifndef  UNICODE
#define UNICODE
#endif // ! UNICODE


#define WIN32_LEAN_AND_MEAN
#include <windows.h>

//FINISHED
#include <Renderer\\Public\\IRenderer.h>
#include <Renderer\\Public\\RenderFactory.h>
#include <PlatformWin32\\Public\\IWindow.h>
#include <PlatformWin32\\Public\\WindowFactory.h>

//WIP
#include <Input\\Public\\IInputAdapter.h>
#include <Input\\Private\\Win32InputAdapter.h>
#include <Input\\Private\\InputManager.h>
#include <Game\\Private\\PlayerController.h>



int WINAPI wWinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, PWSTR pCmdLine, int nCmdShow)
{
	//Input adapter Module
	std::unique_ptr<IInputAdapter> input = std::make_unique<Win32InputAdapter>();


	CreateParams params;
	params.platform.win32.hInstance = (void*)hInstance;
	params.platform.win32.prevInstance = (void*)hPrevInstance;
	params.platform.win32.pCmdLine = (void*)pCmdLine;
	params.platform.win32.nCmdShow = nCmdShow;
	params.pEngine = input.get();

	// Platform Module Code
	std::unique_ptr<	IWindow> window = WindowFactory::Create();
	window->Initialize(params);
	window->Show();

	// Renderer Module Code
	std::unique_ptr<IRenderer> renderer = RendererFactory::Create();
	renderer->Initialize(window.get());


	//Input Manager Module
	std::unique_ptr<InputManager> inputManager = std::make_unique<InputManager>();
	inputManager->Initialize(std::move(input));

	PlayerController player;


	MSG msg = { };
	while ( GetMessage(&msg, NULL, 0, 0) > 0 )
	{
		TranslateMessage(&msg);
		DispatchMessage(&msg);

		inputManager->FillInputBuffer();
		inputManager->EvaluateInput();

		std::queue<InputEvent>& inputs = inputManager->GetInputStream();



		renderer->BeginFrame();
		renderer->EndFrame();

		inputManager->FlushInputBuffer();
	}


	return 0;
}

