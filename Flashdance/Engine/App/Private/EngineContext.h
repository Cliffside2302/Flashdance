#pragma once


#include <Window\\Public\\IWindow.h>
#include <Input\\Public\\IInputSink.h>


struct EngineContext {
	IWindow* pWindow;
	IInputSink* inputSink;
	InputAdapter* inputAdapter;
};
