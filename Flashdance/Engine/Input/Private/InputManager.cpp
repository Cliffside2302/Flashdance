#include "InputManager.h"

void InputManager::Initialize(std::unique_ptr<IInputAdapter> src)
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



void InputManager::ReadActionMap()
{
	this->actionMap['A'] = Action::LEFT;
	this->actionMap['W'] = Action::FORWARD;
	this->actionMap['S'] = Action::BACKWRD;
	this->actionMap['D'] = Action::RIGHT;
	this->actionMap[' '] = Action::JUMP;
}
