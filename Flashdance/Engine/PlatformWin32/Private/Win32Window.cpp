#include <PlatformWin32\\Private\\Win32Window.h>


LRESULT CALLBACK WindowPrc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
	switch ( uMsg )
	{
	case WM_DESTROY:
		//Cleanup Window and Release renderer resources
		PostQuitMessage(0);
		return 0;

	case WM_QUIT: // Not received by a window just by the getMEssage functions
		// GetMEssage Returns 0 now
		return 0;
	}

	return DefWindowProc(hwnd, uMsg, wParam, lParam);
}

void Win32Window::Initialize(const CreateParams& params)
{
	HINSTANCE hInstance = static_cast<HINSTANCE>(params.win32.hInstance);


	// Register Window Class
	const wchar_t CLASS_NAME[] = L"Window Class";

	WNDCLASS wc = { };

	wc.lpfnWndProc = WindowPrc;
	wc.hInstance = hInstance;
	wc.lpszClassName = CLASS_NAME;

	RegisterClass(&wc);

	this->handle = CreateWindowEx(
		0,
		CLASS_NAME,
		L"Main Widow",
		WS_OVERLAPPEDWINDOW,
		CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT,
		NULL,
		NULL,
		hInstance,
		NULL);

	if ( handle == NULL )
	{
	}

}

void Win32Window::Show()
{
	ShowWindow(this->handle, SW_SHOW);

}

NativeWindowHandle Win32Window::GetNativeWindowHandle() const
{
	return NativeWindowHandle((void*)handle);
}
