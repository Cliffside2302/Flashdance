#pragma once



#include <Input\\Public\\IInputAdapter.h>



class Win32InputAdapter : public IInputAdapter
{
	public:
	~Win32InputAdapter() = default;

	virtual void ProcessRawInput(const RAWINPUT& input);

	virtual bool IsKeyDown(unsigned char index);
	virtual bool WasKeyPressedThisFrame(unsigned char index);


};