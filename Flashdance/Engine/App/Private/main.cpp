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
	CreateParams params;
	params.platform.linux = { };
	params.platform.win32.hInstance = (void*)hInstance;
	params.platform.win32.prevInstance = (void*)hPrevInstance;
	params.platform.win32.pCmdLine = (void*)pCmdLine;
	params.platform.win32.nCmdShow = nCmdShow;



	engine->Initialize(params);

	//Win32 Message Loop
	MSG msg = { };
	while ( true )
	{
		if ( PeekMessageW(&msg, NULL, 0, 0, PM_NOREMOVE) != 0 )
		{
			if ( msg.message == WM_QUIT )
			{
				break;
			}

			GetMessage(&msg, NULL, 0, 0);
			TranslateMessage(&msg);
			DispatchMessage(&msg);
		}
		engine->Update();
	}

	engine->Shutdown();

	return 0;
}

