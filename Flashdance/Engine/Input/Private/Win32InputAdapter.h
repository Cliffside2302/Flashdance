#pragma once



#include <Input\\Public\\IInputAdapter.h>


// Win32InputAdapter is a Concrete Input adapter
// It is also a Input Sink meaning it expects some INput Events
class Win32InputAdapter : public IInputAdapter, public IInputSink
{

//IInputSink Methods
public:
	virtual void OnInputEvent(const InputEvent& event);

//Queried by InputManager each frame
public:
	~Win32InputAdapter() = default;


	virtual bool IsKeyDown(unsigned char index);
	virtual bool WasKeyPressedThisFrame(unsigned char index);

	virtual float GetMouseDeltaX() const { return 0; };
	virtual float GetMouseDeltaY() const { return 0;};
	virtual bool IsMouseButtonDown(MouseButton button) const { return true; };
};