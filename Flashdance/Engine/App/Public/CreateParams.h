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