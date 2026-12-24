#include "InputAdapter.h"


//The IInputSink method
//Only fill in the keyStates
void InputAdapter::OnInputEvent(const InputEvent& event)
{
	const unsigned int& key = event.keyCode;

	switch (event.type)
	{
	case InputEventType::KeyDown:
		nextKeyState[key] = true;//Set next keyState (that gets used as current)
		break;
	case InputEventType::KeyUp:
		nextKeyState[key] = false;
		break;
	case InputEventType::MouseButtonDown:
		this->mouseButtons[event.mouseButton] = true;
		break;
	case InputEventType::MouseButtonUp:
		this->mouseButtons[event.mouseButton] = false;
		break;
	case InputEventType::MouseMove:
		//+= for several MouseDeltas per frame
		this->mouseDeltaX += static_cast<float>(event.mouseDeltaX);
		this->mouseDeltaY += static_cast<float>(event.mouseDeltaY);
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

void InputAdapter::EndFrame()
{
	std::copy(std::begin(nextKeyState), std::end(nextKeyState), lastKeyState);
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
	mouseDeltaY = 0.0f;
	return tmp;
}

bool InputAdapter::IsMouseButtonDown(MouseButton button) const
{
	return false;
}

