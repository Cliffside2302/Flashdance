#pragma once

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <Input\\Public\\IInputAdapter.h>



class Win32InputAdapter : public IInputAdapter
{
	public:
	~Win32InputAdapter() = default;

	virtual void OnKeyDown(char keyCode);
	virtual void OnKeyUp(char keyCode);
	virtual void OnLeftMouseUp();
	virtual void OnLeftMouseDown();
	virtual void OnRightMouseUp();
	virtual void OnRightMouseDown();
	virtual void OnMouseMove(float x, float y);

	virtual bool GetKeyState(unsigned char index);
	virtual bool GetHeldKey(unsigned char index);

	private:
	void ResetState();

};