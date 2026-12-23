#include "InputAdapter.h"


void InputAdapter::OnInputEvent(const InputEvent& event)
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



bool InputAdapter::IsKeyDown(unsigned char key)
{
	return this->keyStates[key];
}

bool InputAdapter::WasKeyPressed(unsigned char key)
{
	return this->keyStates[key] && !this->prevKeyStates[key];
}

bool InputAdapter::WasKeyReleased(unsigned char key)
{
	return !this->keyStates[key] && this->prevKeyStates[key];
}

