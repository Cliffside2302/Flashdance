#ifndef  UNICODE
#define UNICODE
#endif // ! UNICODE


#include <Renderer\\Public\\Renderer.h>
#include <PlatformWin32\\Public\\Window.h>
 

int WINAPI wWinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, PWSTR pCmdLine, int nCmdShow)
{

	// Platform Module Code
	MainWindow window;
	HWND hwnd = window.Initialize(hInstance,  hPrevInstance,  pCmdLine,  nCmdShow);


	// Renderer Module Code
	Renderer renderer;
	renderer.Initialize(hwnd);


	MSG msg = { };
	while ( GetMessage(&msg, NULL, 0, 0) > 0 )
	{
		TranslateMessage(&msg);
		DispatchMessageW(&msg);
		renderer.Update();
	}

	return 0;
}

