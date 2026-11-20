#include "Win32InputAdapter.h"


void Win32InputAdapter::ProcessRawInput(const RAWINPUT& input)
{

	
}


bool Win32InputAdapter::IsKeyDown(unsigned char index)
{
	return this->keyStates[index];
}

bool Win32InputAdapter::WasKeyPressedThisFrame(unsigned char index)
{
	return false;
}

