#pragma once


#define WIN32_LEAN_AND_MEAN
#include <windows.h>
//TODO: clean this up with a backend specific

enum MouseButton : unsigned char
{
	MOUSE_LEFT,
	MOUSE_RIGHT,
	MOUSE_MIDDLE,
	MOUSE_4,
	MOUSE_5,

	NUM_MOUSE_BUTTONS,
};



class IInputAdapter
{
	public:
	virtual ~IInputAdapter() = default;

	virtual void ProcessRawInput(const RAWINPUT& input) = 0; //Called every frame

	virtual bool IsKeyDown(unsigned char index) = 0;
	virtual bool WasKeyPressedThisFrame(unsigned char index) = 0;

	float GetMouseDeltaX() const { return mouseDeltaX; };
	float GetMouseDeltaY() const { return mouseDeltaY; };

	bool IsMouseButtonDown(MouseButton button) const { return mouseButtons[button]; };


	protected:
	bool keyStates[256] = { };
	float mouseDeltaX;
	float mouseDeltaY;
	bool mouseButtons[MouseButton::NUM_MOUSE_BUTTONS];

};