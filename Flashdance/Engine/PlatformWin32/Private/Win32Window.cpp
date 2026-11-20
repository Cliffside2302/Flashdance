#include <PlatformWin32\\Private\\Win32Window.h>



#include <Input\\Private\\Win32InputAdapter.h>

LRESULT CALLBACK MainWindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
	
	//TODO: maybe pass the whole IWindow* into here
	IWindow* window = (IWindow*)GetWindowLongPtr(hwnd, GWLP_USERDATA);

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

		RAWINPUT rawInput = { };
		UINT size = sizeof(RAWINPUT);

		const UINT result = GetRawInputData((HRAWINPUT)lParam, RID_INPUT, &rawInput, &size, sizeof(RAWINPUTHEADER));
		if ( result == static_cast<UINT>(-1) )break;

		window->HandleRawInput(wParam, lParam);

		return 0;
	}
	case WM_DESTROY:
		//Cleanup Window and Release renderer resources
		PostQuitMessage(0);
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

void Win32Window::HandleRawInput(WPARAM wParam, LPARAM lParam)
{
	if (input.data.keyboard.MakeCode == KEYBOARD_OVERRUN_MAKE_CODE || input.data.keyboard.VKey >= 255) return;
	//TODO: Log this: Failed to fetch data

	switch (input.header.dwType)
	{
	case RIM_TYPEMOUSE:		//Evaluate MOUSE
	{
		const RAWMOUSE& mouse = input.data.mouse;
		this->mouseDeltaX = mouse.lLastX;
		this->mouseDeltaY = mouse.lLastY;

		if (mouse.usButtonFlags & RI_MOUSE_BUTTON_1_DOWN)
		{
			this->mouseButtons[MOUSE_LEFT] = true;
		}
		if (mouse.usButtonFlags & RI_MOUSE_BUTTON_1_UP)
		{
			this->mouseButtons[MOUSE_LEFT] = false;

		}
		if (mouse.usButtonFlags & RI_MOUSE_BUTTON_2_DOWN)
		{
			this->mouseButtons[MOUSE_RIGHT] = true;

		}
		if (mouse.usButtonFlags & RI_MOUSE_BUTTON_2_UP)
		{
			this->mouseButtons[MOUSE_RIGHT] = false;
		}
		break;
	}
	case RIM_TYPEKEYBOARD:		//Evaluate KEYBOARD
	{
		const RAWKEYBOARD& keyboard = input.data.keyboard;
		if (keyboard.VKey >= 255) return; //TODO: Log this out of bounds

		unsigned char c = static_cast<unsigned char>(keyboard.VKey);

		if (keyboard.Flags & RI_KEY_BREAK)
		{
			this->keyStates[c] = false;
		}
		else
		{
			this->keyStates[c] = true;
		}

		break;
	}
	default:
	{
		//Evaluate OTHER HID
		const RAWHID& hid = input.data.hid;
		const HANDLE& handle = input.header.hDevice;
		break;
	}

	};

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


