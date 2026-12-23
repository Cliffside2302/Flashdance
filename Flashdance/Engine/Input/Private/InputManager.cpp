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

	
	//Loop through whole array of keyStates
	for ( unsigned int i = ActionEventType::JUMP(0); i < 256; ++i )
	{
		if ( actionMap[i] == -1 ) continue; //No Game Action Event is mapped to this key; ignore it

		bool validInputPressed = inputAdapter->WasKeyPressed(i); //Then test, if one of all the mapped keys is pressed
		if ( validInputPressed )
		{
			ActionEvent action;
			action.type = static_cast<ActionEventType>(i);
			this->currentInputState.actionEvents.push(ActionEvent(JUMP)); //Push corresponding game Action of the pressed keyState to queue
		}

	}

}


//
InputState& InputManager::GetCurrentInputState()
{
	return currentInputState;
}

InputAdapter* InputManager::GetInputAdapter() const
{
	return this->inputAdapter.get();
}



void InputManager::ReadActionMap()
{
	//Initialize all unused Keybinds as (-1) for INVALID
	for ( unsigned int i = 0; i < 256; ++i )
	{
		actionMap[i] = INVALID;
	}

	this->actionMap['A'] = ActionEventType::LEFT;
	this->actionMap['W'] = ActionEventType::FORWARD;
	this->actionMap['S'] = ActionEventType::BACKWRD;
	this->actionMap['D'] = ActionEventType::RIGHT;
	this->actionMap[' '] = ActionEventType::JUMP;
}
