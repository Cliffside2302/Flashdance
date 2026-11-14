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