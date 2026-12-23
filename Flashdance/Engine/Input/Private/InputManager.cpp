#include "InputManager.h"

void InputManager::Initialize(std::unique_ptr<InputAdapter> src)
{
	this->inputAdapter = std::move(src);
	this->ReadActionMap();
}



std::queue<InputEvent>& InputManager::GetInputStream()
{
	return inputQueue;
}

const InputState& InputManager::GetCurrentInputState() const
{
	return currentInputState;
}

InputAdapter* InputManager::GetInputAdapter() const
{
	return this->inputAdapter.get();
}



void InputManager::ReadActionMap()
{
	this->actionMap['A'] = Action::LEFT;
	this->actionMap['W'] = Action::FORWARD;
	this->actionMap['S'] = Action::BACKWRD;
	this->actionMap['D'] = Action::RIGHT;
	this->actionMap[' '] = Action::JUMP;
}
