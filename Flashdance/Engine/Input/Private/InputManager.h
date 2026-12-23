#pragma once


//Library
#include <memory>
#include <queue>

//Needed
#include <Input\\Public\\InputEvent.h>

//Need the concrete type here
#include <Input\\Private\\InputAdapter.h>


struct InputState
{
	//Continuous over the frames (move, look, ...)
	float moveX = 0.0f;
	float moveY = 0.0f;
	float moveZ = 0.0f;
	float lookYawDelta = 0.0f;
	float lookPitchDelta = 0.0f;

	//TODO: Use contiuous controls as members and other StateEvents (jumping, shooting, ...) as events in a queue
	std::queue<InputEvent> events = { }; //Cleared each frame
};



//Queries inputAdapter for buttonStates and translates it into GameActions
class InputManager
{
	public:
	InputManager() = default;
	void Initialize(std::unique_ptr<InputAdapter> inputAdapter);

	void FillInputEventQueue(); //Queries inputAdapter and fills InputState

	const InputState& GetCurrentInputState() const;
	InputAdapter* GetInputAdapter() const;

	private:
	void ReadActionMap(); //Defines Keybinds

	std::unique_ptr<InputAdapter> inputAdapter; //Independent of OS - concrete Type
	Action actionMap[256] = { }; //todo: only listen for key input, that is currently bound to an action

	InputState currentInputState;
};