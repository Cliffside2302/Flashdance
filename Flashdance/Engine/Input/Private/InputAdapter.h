#pragma once

#include <Input\\Public\\IInputSink.h>

#include <memory>

// InputAdapter is a Concrete Input adapter
// It is also a Input Sink meaning it expects some Input Events


//IInputSink collects inputevents and stores buttonStates inside its members
//IInputAdapter lets the engine (or InputManager) query these states
class InputAdapter : public IInputSink
{

//Override IInputSink Methods
public:
	virtual void OnInputEvent(const InputEvent& event);

//Queried by InputManager each frame
public:
	~InputAdapter() = default;


	bool IsKeyDown(unsigned char key);
	bool WasKeyPressed(unsigned char key);
	bool WasKeyReleased(unsigned char key);
	void EndFrame();

	float GetMouseDeltaX(); //Returns and RESETS mouse X
	float GetMouseDeltaY();//Returns and RESETS mouse Y
	bool IsMouseButtonDown(MouseButton button) const;

	protected:
	bool lastKeyState[256] = { };
	bool nextKeyState[256] = { };
	//TOOD: Figure out frame separation: Use keyStates and nextKeyState for example and switch the later frame (like move a tmp variable)

	float mouseDeltaX = 0.0f;
	float mouseDeltaY = 0.0f;
	bool mouseButtons[MouseButton::NUM_MOUSE_BUTTONS];
};