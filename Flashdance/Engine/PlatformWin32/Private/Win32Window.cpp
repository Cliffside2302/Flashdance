#include <PlatformWin32\\Private\\Win32Window.h>



#include <Input\\Private\\InputAdapter.h>
#include <Input\\Public\\InputEvent.h>

//For passing Engine Context
#include <App\\Private\\EngineContext.h>


LRESULT CALLBACK MainWindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {

	EngineContext* context = (EngineContext*)GetWindowLongPtr(hwnd, GWLP_USERDATA);

	switch (uMsg)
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
		if (GET_RAWINPUT_CODE_WPARAM(wParam) == RIM_INPUTSINK) break;

		RAWINPUT rawInput = {};
		UINT size = sizeof(RAWINPUT);

		const UINT result = GetRawInputData((HRAWINPUT)lParam, RID_INPUT, &rawInput, &size, sizeof(RAWINPUTHEADER));
		if (result == static_cast<UINT>(-1))break;

		if (rawInput.data.keyboard.MakeCode == KEYBOARD_OVERRUN_MAKE_CODE || rawInput.data.keyboard.VKey >= 255) return 0;
		//TODO: Log this: Failed to fetch data

		InputEvent e = {};

		//Evaluate inputSink readable Type
		switch (rawInput.header.dwType)
		{
		case RIM_TYPEMOUSE:		//Evaluate MOUSE
		{
			const RAWMOUSE& mouse = rawInput.data.mouse;
			e.mouseDeltaX = mouse.lLastX;
			e.mouseDeltaY = mouse.lLastY;
			e.type = InputEventType::MouseMove;

			if (mouse.usButtonFlags & RI_MOUSE_BUTTON_1_DOWN)
			{
				e.mouseButton = MouseButton::MOUSE_LEFT;
				e.type = InputEventType::MouseButtonDown;
			}
			if (mouse.usButtonFlags & RI_MOUSE_BUTTON_1_UP)
			{
				e.mouseButton = MouseButton::MOUSE_LEFT;
				e.type = InputEventType::MouseButtonUp;

			}
			if (mouse.usButtonFlags & RI_MOUSE_BUTTON_2_DOWN)
			{
				e.mouseButton = MouseButton::MOUSE_RIGHT;
				e.type = InputEventType::MouseButtonDown;
			}
			if (mouse.usButtonFlags & RI_MOUSE_BUTTON_2_UP)
			{
				e.mouseButton = MouseButton::MOUSE_RIGHT;
				e.type = InputEventType::MouseButtonUp;
			}
			break;
		}
		case RIM_TYPEKEYBOARD:		//Evaluate KEYBOARD
		{
			const RAWKEYBOARD& keyboard = rawInput.data.keyboard;
			if (keyboard.VKey >= 255) return 0; //TODO: Log this out of bounds

			e.keyCode = static_cast<unsigned char>(keyboard.VKey);

			if (keyboard.Flags & RI_KEY_BREAK)
			{
				e.type = InputEventType::KeyUp;
			}
			else
			{
				e.type = InputEventType::KeyDown;

			}
			break;
		}
		default:
		{
			//Evaluate OTHER HID
			const RAWHID& hid = rawInput.data.hid;
			const HANDLE& handle = rawInput.header.hDevice;
			break;
		}
		//Push event to Window InputSink
		}

		context->inputSink->OnInputEvent(e);
		return 0;
	}
	case WM_SIZE:
	{
		switch (wParam)
		{
		case SIZE_RESTORED:
		{
			// Resize Window
			UINT width = LOWORD(lParam);
			UINT height = HIWORD(lParam);
			context->pWindow->OnResize(100, 100);
			return 0;
		}
		case SIZE_MINIMIZED:
		{
			context->pWindow->OnMinimized();
			return 0;
		}
		case SIZE_MAXIMIZED:
		{
			context->pWindow->OnMaximized();
			return 0;
		}
		default:
			return DefWindowProc(hwnd, uMsg, wParam, lParam);
		}
	}

	case WM_MOVING:
	case WM_SIZING:
	case WM_ENTERSIZEMOVE:
		// Pause renderer
		break;
	case WM_MOVE:
	case WM_EXITSIZEMOVE:
		// Resume renderer
		break;
	case WM_DESTROY:
	{
		//Cleanup Window and Release renderer resources
		PostQuitMessage(0);
		return 0;
	}
	}

	return DefWindowProc(hwnd, uMsg, wParam, lParam);
}

void Win32Window::Initialize(const EngineCreateParams& params)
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
		params.engineContext);


		if ( handle == NULL )
		{
			Logger::LogError(L"Could not create window", MsgSource::SYSTEM_RENDERER);
		}

		EnableRawInput();

		this->inputSink = (IInputSink*)params.inputSink;
}

void Win32Window::Show()
{
	ShowWindow(this->handle, SW_SHOW);
}

NativeWindowHandle Win32Window::GetNativeWindowHandle() const
{
	return NativeWindowHandle((void*)handle);
}

void Win32Window::OnResize(int newHeight, int newWidth)
{
	

}


void Win32Window::SetTitle(const std::wstring& txt)
{
	SetWindowText(this->handle, txt.c_str());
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


