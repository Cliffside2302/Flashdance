#pragma once


// Needed
#include <Input\\Public\\IInputAdapter.h>
#include <memory>
#include <queue>
#include <Input\\Public\\InputEvent.h>


//WIP

//DEBUG
#define WIN32_LEAN_AND_MEAN
#include <windows.h>


struct InputState
{
	float moveX = 0.0f;       // +right, -left
	float moveY = 0.0f;       // +forward, -backward
	float moveZ = 0.0f;
	float lookYawDelta = 0.0f;
	float lookPitchDelta = 0.0f;
	bool jumpPressed = false;
};


class InputManager
{
	public:
	InputManager() = default;
	void Initialize(std::unique_ptr<IInputAdapter> inputAdapter);
	void FillInputBuffer();
	void FlushInputBuffer();
	void EvaluateInput();
	std::queue<InputEvent>& GetInputStream();
	const InputState& GetCurrentInputState() const;

	private:
	void ReadActionMap(); //Defines Keybinds
	InputEvent GetNextInputEvent();

	std::unique_ptr<IInputAdapter> inputAdapter;
	std::queue<InputEvent> inputQueue;
	Action actionMap[256]; //todo: only listen for key input, that is currently bound to an action

	InputState currentInputState;
};