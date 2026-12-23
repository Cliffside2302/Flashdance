#include "InputAdapter.h"


//The IInputSink method
//Only fill in the keyStates
void InputAdapter::OnInputEvent(const InputEvent& event)
{
	const unsigned int& key = event.keyCode;
	this->lastKeyState[key] = this->nextKeyState[key]; //Update for the frame that comes now

	switch (event.type)
	{
	case InputEventType::KeyDown:
		this->nextKeyState[key] = true; //Set next keyState (that gets used as current)
		break;
	case InputEventType::KeyUp:
		this->nextKeyState[key] = false;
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
	return nextKeyState[key];
}

bool InputAdapter::WasKeyPressed(unsigned char key)
{
	return !lastKeyState[key] && nextKeyState[key];
}

bool InputAdapter::WasKeyReleased(unsigned char key)
{
	return lastKeyState[key] && !nextKeyState[key];
}

