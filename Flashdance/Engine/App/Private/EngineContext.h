#pragma once


#include <PlatformWin32\\Public\\IWindow.h>
#include <Input\\Public\\IInputSink.h>
#include <Input\\Public\\IInputAdapter.h>


struct EngineContext {
	IWindow* pWindow;
	IInputSink* inputSink;
	IInputAdapter* inputAdapter;
} context;
