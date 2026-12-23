#include "InputManager.h"

void InputManager::Initialize(std::unique_ptr<InputAdapter> src)
{
	this->inputAdapter = std::move(src);
	this->ReadActionMap();
}

void InputManager::FillInputEventQueue()
{
	currentInputState.lookYawDelta = inputAdapter->GetMouseDeltaX();
	currentInputState.lookPitchDelta = inputAdapter->GetMouseDeltaY();

	currentInputState.moveZ = inputAdapter->IsKeyDown('W') - inputAdapter->IsKeyDown('S');
	currentInputState.moveX = inputAdapter->IsKeyDown('D') - inputAdapter->IsKeyDown('A');
	currentInputState.moveY = inputAdapter->IsKeyDown(' ') - inputAdapter->IsKeyDown('C');

	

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
