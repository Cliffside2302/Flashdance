#pragma once


//Library
#include <memory>
#include <queue>

//Needed
#include <Input\\Public\\InputEvent.h>
#include <Input\\Public\\GameAction.h>

//Need the concrete type here
#include <Input\\Private\\InputAdapter.h>



struct InputState
{
	//Continuous over the frames (move, look, ...)
	//ONLY stores if MOVEMENT/look/sprint are Held - NOT keys
	float moveX = 0.0f;
	float moveY = 0.0f;
	float moveZ = 0.0f;
	float lookYawDelta = 0.0f;
	float lookPitchDelta = 0.0f;
	bool sprintHeld = false;
	bool crouchHeld = false;
	bool aimHeld = false;

	//Use contiuous controls as members and other StateEvents (jumping, shooting, ...) as events in a queue
	std::queue<ActionEvent> actionEvents = { }; //Cleared each frame
};



//Queries inputAdapter for buttonStates and translates it into GameActions
class InputManager
{
	public:
	InputManager() = default;
	void Initialize();

	void UpdateInputState(); //Queries inputAdapter and fills InputState

	InputState& GetCurrentInputState();
	InputAdapter* GetInputAdapter() const;

	private:
	void ReadActionMap(); //Defines Keybinds

	std::unique_ptr<InputAdapter> inputAdapter; //Independent of OS - concrete Type
	ActionEventType actionMap[256] = { };

	InputState currentInputState;
};