#include <PlatformWin32\\Public\\Window.h>



HWND MainWindow::Initialize(HINSTANCE hInstance, HINSTANCE hPrevInstance, PWSTR pCmdLine, int nCmdShow)
{
	// Register Window Class
	const wchar_t CLASS_NAME[] = L"Window Class";

	WNDCLASS wc = { };

	wc.lpfnWndProc = WindowPrc;
	wc.hInstance = hInstance;
	wc.lpszClassName = CLASS_NAME;

	RegisterClass(&wc);

	HWND hwnd = CreateWindowEx(
		0,
		CLASS_NAME,
		L"Main Widow",
		WS_OVERLAPPEDWINDOW,
		CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT,
		NULL,
		NULL,
		hInstance,
		NULL);

	if ( hwnd == NULL )
	{
		return 0;
	}

	ShowWindow(hwnd, nCmdShow);

	return hwnd;
}



LRESULT CALLBACK WindowPrc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
	switch ( uMsg )
	{
	case WM_DESTROY:
		PostQuitMessage(0);
		return 0;

	}

	return DefWindowProc(hwnd, uMsg, wParam, lParam);
}