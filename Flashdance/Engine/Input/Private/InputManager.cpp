#include "InputManager.h"

void InputManager::Initialize(std::unique_ptr<IInputAdapter> src)
{
	this->inputAdapter = std::move(src);
	this->ReadActionMap();
	this->FlushInputBuffer();

}

void InputManager::FillInputBuffer()
{

	for ( unsigned int i = 0; i < 256; ++i )
	{
		if ( inputAdapter->GetKeyState(i) )
		{
			inputQueue.push(InputEvent(actionMap[i], inputAdapter->GetHeldKey(i)));
			continue;
		}
	}

}

void InputManager::FlushInputBuffer()
{
	std::queue<InputEvent> empty;
	this->inputQueue.swap(empty);

	this->currentInputState = InputState();
}

void InputManager::EvaluateInput()
{
	while ( !inputQueue.empty() )
	{
		const InputEvent& next = GetNextInputEvent();


		switch ( next.action )
		{
		case FORWARD:
			this->currentInputState.moveZ = 1.0f;
			if ( next.before == false )
			{
				OutputDebugStringW(L"FW\n");
			}
			else
			{
				OutputDebugStringW(L"Holding....\n");
			}
			break;
		case JUMP:
			this->currentInputState.jumpPressed = true;
			break;
		case BACKWRD:
			currentInputState.moveZ = -1.0f;
			break;
		case LEFT:
			currentInputState.moveX = -1.0f;
			break;
		case RIGHT:
			currentInputState.moveX = 1.0f;
			break;
		}
	}
}


std::queue<InputEvent>& InputManager::GetInputStream()
{
	return inputQueue;
}

const InputState& InputManager::GetCurrentInputState() const
{
	return currentInputState;
}


InputEvent InputManager::GetNextInputEvent()
{
	if ( inputQueue.empty() ) return InputEvent(INVALID, false);

	InputEvent event = inputQueue.front();
	inputQueue.pop();
	return event;
}

void InputManager::ReadActionMap()
{
	this->actionMap['A'] = Action::LEFT;
	this->actionMap['W'] = Action::FORWARD;
	this->actionMap['S'] = Action::BACKWRD;
	this->actionMap['D'] = Action::RIGHT;
	this->actionMap[' '] = Action::JUMP;
}
