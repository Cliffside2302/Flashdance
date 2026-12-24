#include "InputAdapter.h"


//The IInputSink method
//Only fill in the keyStates
void InputAdapter::OnInputEvent(const InputEvent& event)
{
	const unsigned int& key = event.keyCode;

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
<<<<<<< HEAD
		//+= for several MouseDeltas per frame
		this->mouseDeltaX += static_cast<float>(event.mouseDeltaX);
		this->mouseDeltaY += static_cast<float>(event.mouseDeltaY);
=======
		this->mouseDeltaX = static_cast<float>(event.mouseDeltaX);
		this->mouseDeltaY = static_cast<float>(event.mouseDeltaY);
>>>>>>> origin/master
		break;
	}
	this->lastKeyState[key] = this->nextKeyState[key]; //Update for the frame that comes now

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



float InputAdapter::GetMouseDeltaX()
{
	float tmp = mouseDeltaX;
	mouseDeltaX = 0.0f;
	return tmp;
}

float InputAdapter::GetMouseDeltaY()
{
	float tmp = mouseDeltaY;
	mouseDeltaX = 0.0f;
	return tmp;
}

bool InputAdapter::IsMouseButtonDown(MouseButton button) const
{
	return false;
}

