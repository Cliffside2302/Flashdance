#include "InputManager.h"

void InputManager::Initialize(std::unique_ptr<IInputAdapter> src)
{
	this->inputAdapter = std::move(inputAdapter);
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
}

void InputManager::EvaluateInput()
{
	while ( !inputQueue.empty() )
	{
		const InputEvent& next = GetNextInputEvent();

		if ( next.action == FORWARD )
		{
			if ( next.before == false )
			{
				OutputDebugStringW(L"FW\n");
			}
			else
			{
				OutputDebugStringW(L"Holding....\n");
			}
		}
	}

}

std::queue<InputEvent>& InputManager::GetInputStream()
{
	return inputQueue;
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
	this->actionMap['\ '] = Action::JUMP;
}
