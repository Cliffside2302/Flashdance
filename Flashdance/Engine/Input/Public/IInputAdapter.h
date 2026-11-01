#pragma once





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

	virtual void OnMouseMove() = 0;

	virtual bool GetKeyState(unsigned char index) = 0;
	virtual bool GetHeldKey(unsigned char index) = 0;


	protected:

	bool keyStates[256];
	bool heldKeys[256];
};