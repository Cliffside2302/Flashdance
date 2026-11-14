#pragma once


struct InputState
{
	float moveX = 0.0f;       // +right, -left
	float moveY = 0.0f;       // +forward, -backward
	float moveZ = 0.0f;
	float lookYawDelta = 0.0f;
	float lookPitchDelta = 0.0f;
	bool jumpPressed = false;
};


class IInputAdapter
{
	public:
	virtual ~IInputAdapter() = default;

	virtual void OnKeyDown(char keyCode) = 0;
	virtual void OnKeyUp(char keyCode) = 0;
	virtual void OnLeftMouseUp() = 0;
	virtual void OnLeftMouseDown() = 0;
	virtual void OnRightMouseUp() = 0;
	virtual void OnRightMouseDown() = 0;

	virtual void OnMouseMove(float x, float y) = 0;

	virtual bool GetKeyState(unsigned char index) = 0;
	virtual bool GetHeldKey(unsigned char index) = 0;


	protected:

	bool keyStates[256];
	bool heldKeys[256];
};