#ifndef  UNICODE
#define UNICODE
#endif // ! UNICODE


#define WIN32_LEAN_AND_MEAN
#include <windows.h>

//FINISHED
#include <App\\Public\\IEngine.h>
#include <App\\Public\\EngineFactory.h>


int WINAPI wWinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, PWSTR pCmdLine, int nCmdShow)
{
	//Core App module
	std::unique_ptr<IEngine> engine = EngineFactory::Create();

	// Platform dependent Input params
	EngineCreateParams params;
	params.platform.linux = { };
	params.platform.win32.hInstance = (void*)hInstance;
	params.platform.win32.prevInstance = (void*)hPrevInstance;
	params.platform.win32.pCmdLine = (void*)pCmdLine;
	params.platform.win32.nCmdShow = nCmdShow;



	engine->Initialize(params);

	//Win32 Message Loop
	MSG msg = { };
	while ( msg.message != WM_QUIT )
	{
		while ( PeekMessageW(&msg, NULL, 0, 0, PM_NOREMOVE) != 0 )
		{
			GetMessage(&msg, NULL, 0, 0);
			TranslateMessage(&msg);
			DispatchMessage(&msg);
		}
		engine->Update(); //I think after the window closes and WM_QUIT gets called, the engine still updates ONE LAST TIME. TODO: find this out
	}

	engine->Shutdown();

	return 0;
}

