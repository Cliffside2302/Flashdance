#pragma once

#include <Input\\Public\\GameAction.h>

struct InputEvent
{
	InputEvent() : action(INVALID), before(false) {};
	InputEvent(Action srcAction, bool srcBefore) : action(srcAction), before(srcBefore) {};

	Action action = INVALID;
	bool before = false;
	float timestamp = 0.0f;
};
