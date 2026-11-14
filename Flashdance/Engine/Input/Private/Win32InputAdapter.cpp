#include "Win32InputAdapter.h"


void Win32InputAdapter::OnKeyDown(char keyCode)
{
	if ( this->keyStates[keyCode] )
	{
		this->heldKeys[keyCode] = true;
	}
	this->keyStates[keyCode] = true;
}

void Win32InputAdapter::OnKeyUp(char keyCode)
{
	this->keyStates[keyCode] = false;
	this->heldKeys[keyCode] = false;

}

void Win32InputAdapter::OnLeftMouseUp()
{}

void Win32InputAdapter::OnLeftMouseDown()
{
	OutputDebugStringW(L"HELLO\n");
}

void Win32InputAdapter::OnRightMouseUp()
{}

void Win32InputAdapter::OnRightMouseDown()
{}


void Win32InputAdapter::OnMouseMove(float x, float y)
{
	

}

void Win32InputAdapter::ResetState()
{
	memset(keyStates, 0x00, sizeof(keyStates));
}

bool Win32InputAdapter::GetKeyState(unsigned char index)
{
	return this->keyStates[index];
}

bool Win32InputAdapter::GetHeldKey(unsigned char index)
{
	return this->heldKeys[index];
}
