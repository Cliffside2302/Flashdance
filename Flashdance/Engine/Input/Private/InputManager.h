#pragma once


// Needed
#include <memory>
#include <queue>
#include <Input\\Public\\InputEvent.h>

//Need the concrete type here
#include <Input\\Private\\InputAdapter.h>

struct InputState
{
	float moveX = 0.0f;       // +right, -left
	float moveY = 0.0f;       // +forward, -backward
	float moveZ = 0.0f;
	float lookYawDelta = 0.0f;
	float lookPitchDelta = 0.0f;

	//TODO: Use contiuous controls as members and other StateEvents (jumping, shooting, ...) as events in a queue
	bool jumpPressed = false;
};



//Queries inputAdapter for buttonStates and translates it into GameActions
class InputManager
{
	public:
	InputManager() = default;
	void Initialize(std::unique_ptr<InputAdapter> inputAdapter);
	std::queue<InputEvent>& GetInputStream();

	const InputState& GetCurrentInputState() const;

	InputAdapter* GetInputAdapter() const;

	private:
	void ReadActionMap(); //Defines Keybinds

	//Todo: Make inputadapter a concrete type
	//This should be a concrete type anyway, since it is independent of OS
	//Due to the respectigve window proc calling methods of InputAdapter 
	std::unique_ptr<InputAdapter> inputAdapter;
	std::queue<InputEvent> inputQueue;
	Action actionMap[256] = { }; //todo: only listen for key input, that is currently bound to an action

	InputState currentInputState;
};