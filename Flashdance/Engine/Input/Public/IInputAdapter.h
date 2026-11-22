#pragma once


#define WIN32_LEAN_AND_MEAN
#include <windows.h>
//TODO: clean this up with a backend specific


//Input adapter converts the RAW Platform Inputs into INPUT events
#include <Input\\Public\\IInputSink.h>

#include <App\\Private\\EngineContext.h>


class IInputAdapter
{
	public:
	virtual ~IInputAdapter() = default;

	virtual bool IsKeyDown(unsigned char index) = 0;
	virtual bool WasKeyPressedThisFrame(unsigned char index) = 0;

	virtual float GetMouseDeltaX() const = 0;
	virtual float GetMouseDeltaY() const = 0;
	virtual bool IsMouseButtonDown(MouseButton button) const = 0;


	protected:
	bool keyStates[256] = { };
	float mouseDeltaX;
	float mouseDeltaY;
	bool mouseButtons[MouseButton::NUM_MOUSE_BUTTONS];

};