#include <PlatformWin32\\Private\\Win32Window.h>



#include <Input\\Private\\Win32InputAdapter.h>

LRESULT CALLBACK MainWindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
	
	IInputAdapter* inputManager = (IInputAdapter*)GetWindowLongPtr(hwnd, GWLP_USERDATA);

	switch ( uMsg )
	{
	case WM_CREATE:
	{
		CREATESTRUCT params = *(LPCREATESTRUCT(lParam));
		void* createPtr = params.lpCreateParams;
		SetWindowLongPtrW(hwnd, GWLP_USERDATA, (LONG_PTR)createPtr);
		return 0;
	}
	case WM_INPUT:
	{
		if ( GET_RAWINPUT_CODE_WPARAM(wParam) == RIM_INPUTSINK ) break;

		UINT requiredSize = 0;
		GetRawInputData((HRAWINPUT)lParam, RID_INPUT, 0, &requiredSize, sizeof(RAWINPUTHEADER));
		std::vector<BYTE> buffer = std::vector<BYTE>(requiredSize);
		GetRawInputData((HRAWINPUT)lParam, RID_INPUT, buffer.data(), &requiredSize, sizeof(RAWINPUTHEADER));

		if ( requiredSize > buffer.size() ) { OutputDebugStringW(L"Error: ridBuffer too small\n"); }

		RAWINPUT* rawInput = reinterpret_cast<RAWINPUT*>(buffer.data());
		
		if ( rawInput->data.keyboard.MakeCode == KEYBOARD_OVERRUN_MAKE_CODE || rawInput->data.keyboard.VKey >= UCHAR_MAX ) return 0;
		if ( rawInput->data.keyboard.Reserved != 0 ) return 0; //Failed to fetch data


		if ( rawInput->header.dwType == RIM_TYPEMOUSE )
		{
			//Evaluate MOUSE
			const RAWMOUSE& mouse = rawInput->data.mouse;
			if ( mouse.usButtonFlags == RI_MOUSE_BUTTON_1_DOWN)
			{
				inputManager->OnLeftMouseDown();
			}
			if ( mouse.usButtonFlags == RI_MOUSE_BUTTON_1_UP)
			{
				inputManager->OnLeftMouseUp();
			}
			if ( mouse.usButtonFlags == RI_MOUSE_BUTTON_2_DOWN)
			{
				inputManager->OnRightMouseDown();
			}
			if ( mouse.usButtonFlags == RI_MOUSE_BUTTON_2_UP)
			{
				inputManager->OnRightMouseUp();
			}

			inputManager->OnMouseMove(mouse.lLastX, mouse.lLastY);
		}
		else if ( rawInput->header.dwType == RIM_TYPEKEYBOARD )
		{

			//Evaluate KEYBOARD
			const RAWKEYBOARD& keyboard = rawInput->data.keyboard;
			char c = static_cast<char>(keyboard.VKey);
			if ( c > 255 ) break; //out of bounds

			if ( keyboard.Flags == RI_KEY_MAKE )
			{
				inputManager->OnKeyDown(c);
			}
			else if ( keyboard.Flags & RI_KEY_BREAK )
			{
				inputManager->OnKeyUp(c);
			}
		}
		else {
			const RAWHID& hid = rawInput->data.hid;
			const HANDLE& handle = rawInput->header.hDevice;
			GetRawInputDeviceInfoW(handle, RIDI_DEVICENAME, 0, &requiredSize);
			std::vector<DWORD> buffer = std::vector<DWORD>(requiredSize);
			GetRawInputDeviceInfoW(handle, RIDI_DEVICENAME, &buffer, &requiredSize);
		}


	return 0;
	}
	case WM_DESTROY:
		//Cleanup Window and Release renderer resources
		PostQuitMessage(0);
		return 0;

	case WM_QUIT: 
		// Not received by a window just by the getMEssage functions
		// GetMEssage Returns 0 now
		return 0;
	}

	return DefWindowProc(hwnd, uMsg, wParam, lParam);
}

void Win32Window::Initialize(const CreateParams& params)
{
	HINSTANCE hInstance = static_cast<HINSTANCE>(params.platform.win32.hInstance);

	// Register Window Class
	const wchar_t CLASS_NAME[] = L"Window Class";

	WNDCLASS wc = { };

	wc.lpfnWndProc = MainWindowProc;
	wc.hInstance = hInstance;
	wc.lpszClassName = CLASS_NAME;

	RegisterClass(&wc);

	DWORD windowStyle = WS_OVERLAPPEDWINDOW;

	int x = 1920;
	int y = 1080;
	RECT rect { .left = 0, .top = 0, .right = x, .bottom = y };
	AdjustWindowRect(&rect, windowStyle, false);

	this->handle = CreateWindowExW(
		0,
		CLASS_NAME,
		L"Flashdance Main Widow",
		windowStyle,
		CW_USEDEFAULT, CW_USEDEFAULT, rect.right - rect.left, rect.bottom-rect.top,
		NULL,
		NULL,
		hInstance,
		params.pEngine);


		if ( handle == NULL )
		{
			Logger::LogError(L"Could not create window", MsgSource::SYSTEM_RENDERER);
		}

		EnableRawInput();

}

void Win32Window::Show()
{
	ShowWindow(this->handle, SW_SHOW);
}

NativeWindowHandle Win32Window::GetNativeWindowHandle() const
{
	return NativeWindowHandle((void*)handle);
}

void Win32Window::EnableRawInput()
{
	RAWINPUTDEVICE rid[3];

	rid[0].usUsagePage = 0x01;
	rid[0].usUsage = 0x06; //Keyboard
	rid[0].dwFlags = 0;
	rid[0].hwndTarget = NULL; //NULL = follow keyboard focus

	rid[1].usUsagePage = 0x01;
	rid[1].usUsage = 0x02; //Mouse
	rid[1].dwFlags = 0;
	rid[1].hwndTarget = NULL;

	rid[2].usUsagePage = 0x01;
	rid[2].usUsage = 0x05; //Game Controller
	rid[2].dwFlags = 0;
	rid[2].hwndTarget = NULL;

	if ( !RegisterRawInputDevices(rid, 3, sizeof(RAWINPUTDEVICE)) )
	{
		Logger::LogError(L"Could not find any raw input devices", SYSTEM_CORE);
	}

}

void Win32Window::DisableRawInput()
{

}

void HandleRawKeyboard()
{}

void HandleRawMouse()
{}

void HandleRawHID()
{


}
