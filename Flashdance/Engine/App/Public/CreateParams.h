#pragma once


struct Win32Params
{
	void* hInstance;
	void* prevInstance;
	void* pCmdLine;
	int nCmdShow;
};

struct LinuxParams
{

};

struct EngineCreateParams
{
	void* engineContext;
	void* inputSink;

	union
	{
		Win32Params win32;
		LinuxParams linux;
	} platform;

};

struct NativeWindowHandle
{
	void* value = nullptr;
};