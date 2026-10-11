#ifndef  UNICODE
#define UNICODE
#endif // ! UNICODE


#define WIN32_LEAN_AND_MEAN
#include <windows.h>


#include <Renderer\\Public\\IRenderer.h>
#include <Renderer\\Public\\RenderFactory.h>
#include <PlatformWin32\\Public\\IWindow.h>
#include <PlatformWin32\\Public\\WindowFactory.h>
 

int WINAPI wWinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, PWSTR pCmdLine, int nCmdShow)
{

	CreateParams params;
	params.win32.hInstance = (void*)hInstance;
	params.win32.prevInstance = (void*)hPrevInstance;
	params.win32.pCmdLine = (void*)pCmdLine;
	params.win32.nCmdShow = nCmdShow;


	// Platform Module Code
	std::unique_ptr<	IWindow> window = WindowFactory::Create();
	window->Initialize(params);
	window->Show();

	HWND handle = static_cast<HWND>(window->GetNativeWindowHandle().value);

	// Renderer Module Code
	std::unique_ptr<IRenderer> renderer = RendererFactory::Create();
	renderer->Initialize(window.get());


	MSG msg = { };
	while ( GetMessage(&msg, NULL, 0, 0) > 0 )
	{
		TranslateMessage(&msg);
		DispatchMessageW(&msg);

		renderer->BeginFrame();
		renderer->EndFrame();
	}


	return 0;
}

