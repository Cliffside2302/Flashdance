#pragma once



#include <Input\\Public\\InputEvent.h>
// Receives some Inputs

class IInputSink {
public:
	virtual void OnInputEvent(const InputEvent& event) = 0;
	virtual ~IInputSink() = default;
};