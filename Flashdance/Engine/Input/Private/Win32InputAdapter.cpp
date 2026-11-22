#include "Win32InputAdapter.h"


void Win32InputAdapter::OnInputEvent(const InputEvent& event)
{
	switch (event.type)
	{
	case InputEventType::KeyDown:
		this->keyStates[event.keyCode] = true;
		break;
	case InputEventType::KeyUp:
		this->keyStates[event.keyCode] = false;
		break;
	case InputEventType::MouseButtonDown:
		this->mouseButtons[event.mouseButton] = true;
		break;
	case InputEventType::MouseButtonUp:
		this->mouseButtons[event.mouseButton] = false;
		break;
	case InputEventType::MouseMove:
		this->mouseDeltaX = event.mouseDeltaX;
		this->mouseDeltaY = event.mouseDeltaY;
		break;
	}

}



bool Win32InputAdapter::IsKeyDown(unsigned char index)
{
	return this->keyStates[index];
}

bool Win32InputAdapter::WasKeyPressedThisFrame(unsigned char index)
{
	return false;
}

