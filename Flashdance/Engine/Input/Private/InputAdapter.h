#pragma once



#include <Input\\Public\\IInputAdapter.h>


// InputAdapter is a Concrete Input adapter
// It is also a Input Sink meaning it expects some Input Events


//IInputSink collects inputevents and stores buttonStates inside its members
//IInputAdapter lets the engine (or InputManager) query these states
class InputAdapter : public IInputAdapter, public IInputSink
{

//IInputSink Methods
public:
	virtual void OnInputEvent(const InputEvent& event);

//Queried by InputManager each frame
public:
	~InputAdapter() = default;


	virtual bool IsKeyDown(unsigned char index);
	virtual bool WasKeyPressedThisFrame(unsigned char index);

	virtual float GetMouseDeltaX() const { return 0; };
	virtual float GetMouseDeltaY() const { return 0;};
	virtual bool IsMouseButtonDown(MouseButton button) const { return true; };
};