#include "Win32InputAdapter.h"


void Win32InputAdapter::ProcessRawInput(const RAWINPUT& input)
{

	if ( input.data.keyboard.MakeCode == KEYBOARD_OVERRUN_MAKE_CODE || input.data.keyboard.VKey >= 255 ) return;
	//TODO: Log this: Failed to fetch data

	switch ( input.header.dwType )
	{
	case RIM_TYPEMOUSE:		//Evaluate MOUSE
	{
		const RAWMOUSE& mouse = input.data.mouse;
		this->mouseDeltaX = mouse.lLastX;
		this->mouseDeltaY = mouse.lLastY;

		if ( mouse.usButtonFlags & RI_MOUSE_BUTTON_1_DOWN )
		{
			this->mouseButtons[MOUSE_LEFT] = true;
		}
		if ( mouse.usButtonFlags & RI_MOUSE_BUTTON_1_UP )
		{
			this->mouseButtons[MOUSE_LEFT] = false;

		}
		if ( mouse.usButtonFlags & RI_MOUSE_BUTTON_2_DOWN )
		{
			this->mouseButtons[MOUSE_RIGHT] = true;

		}
		if ( mouse.usButtonFlags & RI_MOUSE_BUTTON_2_UP )
		{
			this->mouseButtons[MOUSE_RIGHT] = false;
		}
		break;
	}
	case RIM_TYPEKEYBOARD:		//Evaluate KEYBOARD
	{
		const RAWKEYBOARD& keyboard = input.data.keyboard;
		if ( keyboard.VKey >= 255 ) return; //TODO: Log this out of bounds

		unsigned char c = static_cast<unsigned char>(keyboard.VKey);

		if ( keyboard.Flags & RI_KEY_BREAK )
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


bool Win32InputAdapter::IsKeyDown(unsigned char index)
{
	return this->keyStates[index];
}

bool Win32InputAdapter::WasKeyPressedThisFrame(unsigned char index)
{
	return false;
}

